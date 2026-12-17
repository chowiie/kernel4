;this is for simple addition function fornow.
global run_sum_test
extern addition

section .text
run_sum_test:
	push dword 4
	push dword 2
	call addition
	add esp, 8
	ret