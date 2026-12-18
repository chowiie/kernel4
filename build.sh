#!/usr/bin/env bash
set -e

nasm -f elf32 loader.asm -o buildfiles/loader.o
nasm -f elf32 io.asm -o buildfiles/io.o
nasm -f elf32 gdt.asm -o buildfiles/gdta.o
gcc -m32 -ffreestanding -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c  kmain.c -o buildfiles/kmain.o
gcc -m32 -ffreestanding -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c  gdt.c -o buildfiles/gdt.o
ld -T linker.ld -melf_i386 buildfiles/loader.o buildfiles/io.o buildfiles/kmain.o buildfiles/gdta.o buildfiles/gdt.o -o iso/boot/kernel.elf
grub-mkrescue -o testos.iso iso
qemu-system-i386 -cdrom testos.iso