#include "headerfiles/gdt.h"

extern const struct gdt_ptr gdt_descriptor;

void gdt_init(void) {
	gdt_flush(&gdt_descriptor);
}