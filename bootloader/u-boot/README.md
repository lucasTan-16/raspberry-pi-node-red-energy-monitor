# Raspberry Pi U-Boot integration

This directory contains executable U-Boot script source, not a replacement for
the Raspberry Pi first-stage firmware. The firmware loads `u-boot.bin`; `boot.scr`
then loads the ARM64 kernel, base DTB, optional initramfs, and the energy pulse
driver overlay before calling `booti`.

Build the script:

```sh
sudo apt install u-boot-tools
make
```

Copy `u-boot.bin`, `boot.scr`, `Image`, the board DTB and
`overlays/energy-pulse.dtbo` to the FAT boot partition. Merge the settings from
`config.txt.example` into the board's `config.txt`.

Before changing a bootable card, keep a backup and confirm these values from the
U-Boot console:

- `mmc 0:1` is the FAT boot partition.
- `rootpart` identifies the Linux root filesystem (prefer `PARTUUID=...` in a
  production image).
- `fdtfile` matches the board (`bcm2711-rpi-4-b.dtb` is only the default here).
- the kernel, U-Boot and target root filesystem are all ARM64-compatible.

Use a 3.3 V USB-TTL serial adapter during first boot so a bad DTB, root partition
or kernel filename can be diagnosed and corrected from the U-Boot prompt.
