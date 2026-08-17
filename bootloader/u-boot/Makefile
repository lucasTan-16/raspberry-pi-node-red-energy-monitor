MKIMAGE ?= mkimage

.PHONY: all clean

all: boot.scr

boot.scr: boot.cmd
	$(MKIMAGE) -A arm64 -T script -C none -n "Energy Monitor boot" -d $< $@

clean:
	rm -f boot.scr
