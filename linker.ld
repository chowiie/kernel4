ENTRY(loader)

SECTIONS {
	. = 0x00100000; /*now loaded at 1 meagbyte -- GRUB uses a megayte of memory.*/

	.text ALIGN (0x1000) :		/*align at 4kb*/
	{
		*(.text)				/*all text from all files*/
	}

	.rodata ALIGN (0x1000):
	{
		*(.rodata*)				/*all read only data sections*/
	}

	.data ALIGN (0x1000):
	{
		*(.data)				/*all data sections*/
	}

	.bss ALIGN (0x1000):
	{
		*(COMMON)				/*all COMMON sections*/
		*(.bss)					/*all bss sections*/
	}
}

/*in theory, this should link the files together.*/