obj-m += energy_pulse.o

KDIR ?= /lib/modules/$(shell uname -r)/build
KERNEL_SRC ?=
CROSS_COMPILE ?= aarch64-linux-gnu-
ARCH ?= arm64
CC ?= gcc
DTC ?= dtc

.PHONY: all native cross dtbo reader clean

all: native dtbo reader

native:
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

cross:
	@test -n "$(KERNEL_SRC)" || (echo "KERNEL_SRC must point to the configured Raspberry Pi kernel tree"; exit 2)
	@test -n "$(SYSROOT)" || (echo "SYSROOT must point to the Raspberry Pi root filesystem"; exit 2)
	$(MAKE) -C $(KERNEL_SRC) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules
	$(MAKE) dtbo DTC=$(DTC)
	$(CROSS_COMPILE)gcc --sysroot=$(SYSROOT) -O2 -Wall -Wextra -I. read_energy_pulse.c -o read-energy-pulse

dtbo: energy-pulse.dtbo

energy-pulse.dtbo: energy-pulse-overlay.dts
	$(DTC) -@ -I dts -O dtb -o $@ $<

reader: read-energy-pulse

read-energy-pulse: read_energy_pulse.c energy_pulse_ioctl.h
	$(CC) -O2 -Wall -Wextra -I. $< -o $@

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) clean || true
	rm -f energy-pulse.dtbo read-energy-pulse
