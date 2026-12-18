;working on cursor movement

global outb

;outb - sends a byte to an I/O port
;stack: [esp+8] the data byte
;		[esp+4]	the I/O port
;		[esp]	return address
section .text
outb:
	mov al, [esp+8]	;move the data to be sent into al
	mov dx, [esp+4]	;move the address of I/O into dx
	out dx, al      ;send the data to the I/O port
	ret				;return back.