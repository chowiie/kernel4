global gdt_flush
global gdt_descriptor

section .text
gdt_flush:
	mov eax, [esp+4]		;pointer to gdt_ptr struct
	lgdt [eax]				;load the gdt

	mov ax, 0x10
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov ss, ax

	jmp 0x08:.flush
.flush:
	ret

section .rodata
align 8
gdt_start:
	dq 0x0000000000000000	;first segment: null descriptor
	dq 0x00CF9A000000FFFF	;second segment: 0x08, 32 bit code, base 0, limit 4GB, PL0
	dq 0x00CF92000000FFFF	;third segment, 32 bit data, base 0, limit 4gb, PL0
gdt_end:

gdt_descriptor:
	dw gdt_end - gdt_start - 1
	dd gdt_start


; interestingly, these "functions" are permamently hardwired to memory.
; the reason why gdt_end - gdt_start works is because 0x0000000000000000,
; 0x00cf9a000000ffff and so on are actually inbetween gdt_start and gdt_end,
; because these AREN'T FUNCTIONS. it's kind of like BASIC in a way -- GOTO 10
; goes back to line 10 in the print("hellO") function.