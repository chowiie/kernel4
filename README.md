# kernel4
I wanted to start kernel development again because I have time off from school. I want this to become a lifelong kernel, something that I can work on whenever I'm bored or have free time.

## What I've done so far:
- Created Git config
- Created loader.asm with .bss C stack support
- Created a VERY simple linker.ld because I don't want to deal with linkers right now. Hopefully I don't have to touch them anytime soon.
- Created io.asm to try out assembly linking with C (cdecl)
- Created a kmain.c
	- created support for text output with color formatting from characters 0 - 3999
	- created support for outputting words
	- created support for clearing the screen
- Created command parser support (Structure: COMMAND INPUT1NUMBER INPUT INPUT2NUMBER INPUT)
- Added cursor support, finicky as of now. Needs refining.
- Created a GDT.
	- First segment ofc is a null descriptor, second segment is going to be 32 bit code with PT0, third segment is 32bitdata with PT0
	- everything except for cs is in 0x10. cs is in 0x08, the first segment table. 0x10 is second segment table.
	- for some reason the gdt is in 0x00101018, thought it was GRUB's for a sec but background checks all make sense

## What I plan to do in the near future:
- Add an autoindexer so I don't have to manually figure out where in memory characters and words have to go in.
- Cursor support
- Input support
- If needed, I'll add another segment selector in the GDT. Haven't touched inputs yet, I might need more just in case,