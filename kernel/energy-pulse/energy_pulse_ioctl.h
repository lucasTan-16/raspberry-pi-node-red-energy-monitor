/* SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note */
#ifndef ENERGY_PULSE_IOCTL_H
#define ENERGY_PULSE_IOCTL_H

#include <linux/ioctl.h>
#include <linux/types.h>

#define ENERGY_PULSE_IOC_MAGIC 'E'
#define ENERGY_PULSE_IOC_RESET _IO(ENERGY_PULSE_IOC_MAGIC, 0)
#define ENERGY_PULSE_IOC_GET _IOR(ENERGY_PULSE_IOC_MAGIC, 1, __u64)

#endif
