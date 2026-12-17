global loader	;entry symbol for ELF
MAGIC_NUMBER	equ 0x1BADB002
FLAGS			equ 0x0
CHECKSUM		equ -MAGIC_NUMBER
KERNEL_STACK_SIZE equ 4096

extern kmain
extern run_sum_test

section .text
align 4
	dd MAGIC_NUMBER
	dd FLAGS
	dd CHECKSUM

loader:
	mov eax, 0xCAFEBABE
	mov esp, kernel_stack + KERNEL_STACK_SIZE		;point esp to the start of the stack -- stacks point DOWNWARDS, so we need to send it ot the end
	call kmain
.loop:
	jmp .loop



section .bss		;utilizing .bss for our C code.
align 4				;beginning of our memory
kernel_stack:
	resb KERNEL_STACK_SIZE		;reserving the stack for the kernel

;now this will load 0xCAFEBABE into the eax register.