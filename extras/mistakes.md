## QEMU quirks
- `Ctrl + Alt + 2 opens` QEMU monitor.
	- `info registers` opens up the registers panel.

## KERNEL quirks
- for some reason, `GDT` is hosted on 0x00101018 when the kernel is booted. `GDT` is on 0x00008280 on GRUB.
- for now, segment registers except for cs lies on 0x10, the third segment selector. cs lies on 0x08, the second segment selector.

## CODING quirks
- don't include -I when compiling c code to object files. Spawns a whole bunch of problems.
- when mentioning headerfiles, make sure to palce in /headerfiles and explicitly mentioning the name when include in kmain or something
- assembly: make sure to label something as global if going to be used in C.
- assembly: FUNCTION: aren't functions. they're "bookmarks", for a lack of a better word; kind of like BASIC's GOTO 10 but without the line number.