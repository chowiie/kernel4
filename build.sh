#!/usr/bin/env bash
set -e

nasm -f elf32 loader.asm -o buildfiles/loader.o
nasm -f elf32 io.asm -o buildfiles/io.o
gcc -m32 -ffreestanding -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c  kmain.c -o buildfiles/kmain.o
ld -T linker.ld -melf_i386 buildfiles/loader.o buildfiles/io.o buildfiles/kmain.o -o iso/boot/kernel.elf
grub-mkrescue -o testos.iso iso
qemu-system-i386 -cdrom testos.iso