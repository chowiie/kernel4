//INCLUDE_IO_H
#ifndef INCLUDE_IO_H
#define INCLUDE_IO_H
/*outb: sends the given data to the given I/O port. Defined in io.asm.*/
void outb(unsigned short port, unsigned char data);
#endif

//end