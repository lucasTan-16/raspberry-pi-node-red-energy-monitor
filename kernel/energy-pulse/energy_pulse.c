// SPDX-License-Identifier: GPL-2.0-only
/*
 * Device-tree backed GPIO pulse counter for Raspberry Pi energy meters.
 * Each rising edge increments an atomic 64-bit counter exposed through
 * /dev/energy-pulse and /sys/class/misc/energy-pulse/pulses.
 */

#include <linux/atomic.h>
#include <linux/capability.h>
#include <linux/device.h>
#include <linux/fs.h>
#include <linux/gpio/consumer.h>
#include <linux/interrupt.h>
#include <linux/ioctl.h>
#include <linux/kernel.h>
#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/platform_device.h>
#include <linux/poll.h>
#include <linux/property.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/version.h>
#include <linux/wait.h>

#include "energy_pulse_ioctl.h"

struct energy_pulse_device {
    struct device *device;
    struct gpio_desc *pulse_gpio;
    struct miscdevice miscdev;
    wait_queue_head_t wait_queue;
    atomic64_t pulses;
    int irq;
};

struct energy_pulse_file {
    struct energy_pulse_device *pulse_device;
    u64 seen_pulses;
};

static irqreturn_t energy_pulse_irq(int irq, void *data)
{
    struct energy_pulse_device *pulse = data;

    (void)irq;
    atomic64_inc(&pulse->pulses);
    wake_up_interruptible(&pulse->wait_queue);
    return IRQ_HANDLED;
}

static int energy_pulse_open(struct inode *inode, struct file *file)
{
    struct miscdevice *miscdev = file->private_data;
    struct energy_pulse_device *pulse;
    struct energy_pulse_file *context;

    pulse = container_of(miscdev, struct energy_pulse_device, miscdev);
    context = kzalloc(sizeof(*context), GFP_KERNEL);
    if (!context)
        return -ENOMEM;

    context->pulse_device = pulse;
    context->seen_pulses = atomic64_read(&pulse->pulses);
    file->private_data = context;
    return nonseekable_open(inode, file);
}

static int energy_pulse_release(struct inode *inode, struct file *file)
{
    (void)inode;
    kfree(file->private_data);
    return 0;
}

static ssize_t energy_pulse_read(struct file *file, char __user *buffer,
                                 size_t length, loff_t *offset)
{
    struct energy_pulse_file *context = file->private_data;
    char snapshot[32];
    u64 pulses;
    int snapshot_length;
    size_t copy_length;

    (void)offset;
    pulses = atomic64_read(&context->pulse_device->pulses);
    snapshot_length = scnprintf(snapshot, sizeof(snapshot), "%llu\n", pulses);
    copy_length = min_t(size_t, length, snapshot_length);
    if (copy_to_user(buffer, snapshot, copy_length))
        return -EFAULT;
    context->seen_pulses = pulses;
    return copy_length;
}

static __poll_t energy_pulse_poll(struct file *file, poll_table *wait)
{
    struct energy_pulse_file *context = file->private_data;
    struct energy_pulse_device *pulse = context->pulse_device;

    poll_wait(file, &pulse->wait_queue, wait);
    if (atomic64_read(&pulse->pulses) != context->seen_pulses)
        return EPOLLIN | EPOLLRDNORM;
    return 0;
}

static long energy_pulse_ioctl(struct file *file, unsigned int command,
                               unsigned long argument)
{
    struct energy_pulse_file *context = file->private_data;
    struct energy_pulse_device *pulse = context->pulse_device;
    u64 value;

    switch (command) {
    case ENERGY_PULSE_IOC_RESET:
        if (!capable(CAP_SYS_ADMIN))
            return -EPERM;
        atomic64_set(&pulse->pulses, 0);
        context->seen_pulses = 0;
        wake_up_interruptible(&pulse->wait_queue);
        return 0;
    case ENERGY_PULSE_IOC_GET:
        value = atomic64_read(&pulse->pulses);
        if (copy_to_user((void __user *)argument, &value, sizeof(value)))
            return -EFAULT;
        context->seen_pulses = value;
        return 0;
    default:
        return -ENOTTY;
    }
}

static const struct file_operations energy_pulse_fops = {
    .owner = THIS_MODULE,
    .open = energy_pulse_open,
    .release = energy_pulse_release,
    .read = energy_pulse_read,
    .poll = energy_pulse_poll,
    .unlocked_ioctl = energy_pulse_ioctl,
    .llseek = no_llseek,
};

static ssize_t pulses_show(struct device *device,
                           struct device_attribute *attribute, char *buffer)
{
    struct energy_pulse_device *pulse = dev_get_drvdata(device);

    (void)attribute;
    return sysfs_emit(buffer, "%lld\n", atomic64_read(&pulse->pulses));
}
static DEVICE_ATTR_RO(pulses);

static int energy_pulse_probe(struct platform_device *platform_device)
{
    struct device *device = &platform_device->dev;
    struct energy_pulse_device *pulse;
    u32 debounce_us = 1000;
    int result;

    pulse = devm_kzalloc(device, sizeof(*pulse), GFP_KERNEL);
    if (!pulse)
        return -ENOMEM;

    pulse->device = device;
    atomic64_set(&pulse->pulses, 0);
    init_waitqueue_head(&pulse->wait_queue);

    pulse->pulse_gpio = devm_gpiod_get(device, "pulse", GPIOD_IN);
    if (IS_ERR(pulse->pulse_gpio))
        return dev_err_probe(device, PTR_ERR(pulse->pulse_gpio),
                             "failed to acquire pulse GPIO\n");

    device_property_read_u32(device, "debounce-us", &debounce_us);
    result = gpiod_set_debounce(pulse->pulse_gpio, debounce_us);
    if (result && result != -ENOTSUPP)
        dev_warn(device, "GPIO debounce setup failed: %d\n", result);

    pulse->irq = gpiod_to_irq(pulse->pulse_gpio);
    if (pulse->irq < 0)
        return dev_err_probe(device, pulse->irq,
                             "failed to map pulse GPIO to IRQ\n");

    result = devm_request_irq(device, pulse->irq, energy_pulse_irq,
                              IRQF_TRIGGER_RISING, dev_name(device), pulse);
    if (result)
        return dev_err_probe(device, result, "failed to request pulse IRQ\n");

    pulse->miscdev.minor = MISC_DYNAMIC_MINOR;
    pulse->miscdev.name = "energy-pulse";
    pulse->miscdev.fops = &energy_pulse_fops;
    pulse->miscdev.parent = device;
    result = misc_register(&pulse->miscdev);
    if (result)
        return dev_err_probe(device, result,
                             "failed to register character device\n");

    platform_set_drvdata(platform_device, pulse);
    dev_set_drvdata(pulse->miscdev.this_device, pulse);
    result = device_create_file(pulse->miscdev.this_device, &dev_attr_pulses);
    if (result) {
        misc_deregister(&pulse->miscdev);
        return dev_err_probe(device, result,
                             "failed to create pulses sysfs attribute\n");
    }

    dev_info(device, "GPIO pulse counter registered as /dev/%s on IRQ %d\n",
             pulse->miscdev.name, pulse->irq);
    return 0;
}

static void energy_pulse_remove_common(struct platform_device *platform_device)
{
    struct energy_pulse_device *pulse = platform_get_drvdata(platform_device);

    device_remove_file(pulse->miscdev.this_device, &dev_attr_pulses);
    misc_deregister(&pulse->miscdev);
}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
static void energy_pulse_remove(struct platform_device *platform_device)
{
    energy_pulse_remove_common(platform_device);
}
#else
static int energy_pulse_remove(struct platform_device *platform_device)
{
    energy_pulse_remove_common(platform_device);
    return 0;
}
#endif

static const struct of_device_id energy_pulse_of_match[] = {
    { .compatible = "openai,energy-pulse-counter" },
    { }
};
MODULE_DEVICE_TABLE(of, energy_pulse_of_match);

static struct platform_driver energy_pulse_driver = {
    .probe = energy_pulse_probe,
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 14, 0)
    .remove = energy_pulse_remove,
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0)
    .remove_new = energy_pulse_remove,
#else
    .remove = energy_pulse_remove,
#endif
    .driver = {
        .name = "energy-pulse",
        .of_match_table = energy_pulse_of_match,
    },
};
module_platform_driver(energy_pulse_driver);

MODULE_AUTHOR("Energy Monitor Project");
MODULE_DESCRIPTION("Raspberry Pi GPIO energy pulse counter");
MODULE_LICENSE("GPL");
