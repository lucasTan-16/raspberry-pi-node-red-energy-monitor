# Raspberry Pi GPIO energy pulse driver

`energy_pulse.c` is an out-of-tree Linux platform driver. The device-tree
overlay binds GPIO17 to the driver; each rising edge increments a 64-bit counter.

Interfaces:

- `/dev/energy-pulse`: ASCII snapshot through `read(2)`
- `poll(2)`: wakes readers when the counter changes
- `ENERGY_PULSE_IOC_GET`: reads the 64-bit counter
- `ENERGY_PULSE_IOC_RESET`: privileged counter reset
- `/sys/class/misc/energy-pulse/pulses`: sysfs snapshot

Native Raspberry Pi build:

```sh
sudo apt install raspberrypi-kernel-headers device-tree-compiler
make
sudo install -D -m 0644 energy_pulse.ko \
  /lib/modules/$(uname -r)/extra/energy_pulse.ko
sudo depmod -a
sudo install -m 0644 energy-pulse.dtbo /boot/firmware/overlays/
```

Add `dtoverlay=energy-pulse` to `/boot/firmware/config.txt`, reboot, then test:

```sh
sudo modprobe energy_pulse
cat /sys/class/misc/energy-pulse/pulses
./read-energy-pulse
```

For an ARM64 cross build, first prepare the Raspberry Pi kernel tree with the
same configuration/version as the target kernel, then run:

```sh
make cross \
  KERNEL_SRC=/opt/linux-rpi \
  CROSS_COMPILE=aarch64-linux-gnu- \
  SYSROOT=/opt/rpi-sysroot
```

The pulse input must be 3.3 V safe. Use isolation or level shifting for meters
that expose an S0/open-collector or higher-voltage output.
