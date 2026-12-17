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

## What I plan to do in the near future:
- Add an autoindexer so I don't have to manually figure out where in memory characters and words have to go in.
- Cursor support
- Input support