# U-Boot boot script for Raspberry Pi 4/5 ARM64 energy monitor images.
# Override rootpart and fdtfile in the U-Boot environment when required.

if test -z "${rootpart}"; then
    setenv rootpart /dev/mmcblk0p2
fi

if test -z "${fdtfile}"; then
    setenv fdtfile bcm2711-rpi-4-b.dtb
fi

if test -z "${kernel_addr_r}"; then
    setenv kernel_addr_r 0x00200000
fi
if test -z "${fdt_addr_r}"; then
    setenv fdt_addr_r 0x02600000
fi
if test -z "${fdtoverlay_addr_r}"; then
    setenv fdtoverlay_addr_r 0x03000000
fi
if test -z "${ramdisk_addr_r}"; then
    setenv ramdisk_addr_r 0x04000000
fi

setenv bootargs "console=serial0,115200 console=tty1 root=${rootpart} rootwait rw fsck.repair=yes systemd.show_status=auto"

echo "Loading ARM64 Linux kernel..."
if fatload mmc 0:1 ${kernel_addr_r} Image; then
    echo "Loading ${fdtfile}..."
else
    echo "ERROR: Image not found on mmc 0:1"
    reset
fi

if fatload mmc 0:1 ${fdt_addr_r} ${fdtfile}; then
    fdt addr ${fdt_addr_r}
    fdt resize 16384
else
    echo "ERROR: ${fdtfile} not found"
    reset
fi

echo "Applying energy pulse driver overlay..."
if fatload mmc 0:1 ${fdtoverlay_addr_r} overlays/energy-pulse.dtbo; then
    if fdt apply ${fdtoverlay_addr_r}; then
        echo "energy-pulse.dtbo applied"
    else
        echo "ERROR: failed to apply energy-pulse.dtbo"
        reset
    fi
else
    echo "ERROR: overlays/energy-pulse.dtbo not found"
    reset
fi

if fatload mmc 0:1 ${ramdisk_addr_r} initramfs.img; then
    echo "Booting with initramfs.img..."
    booti ${kernel_addr_r} ${ramdisk_addr_r}:${filesize} ${fdt_addr_r}
else
    echo "Booting without initramfs..."
    booti ${kernel_addr_r} - ${fdt_addr_r}
fi
