#ifndef GDT_H
#define GDT_H

struct __attribute__((packed)) gdt_ptr {
	unsigned short limit;
	unsigned int base;
};

extern void gdt_flush(const struct gdt_ptr *ptr);
void gdt_init(void);
#endif