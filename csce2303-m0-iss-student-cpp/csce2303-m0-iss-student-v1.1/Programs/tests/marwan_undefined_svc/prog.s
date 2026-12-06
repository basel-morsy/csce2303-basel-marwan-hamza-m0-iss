@ main(void) is not used: this image enters at _start.
@ marwan_undefined_svc: svc with unknown number 0x44 faults as undefined after puts has printed
	.syntax unified
	.cpu cortex-m0
	.thumb
	.section .vectors, "a"
	.word 0x20040000
	.word _start
	.text
	.thumb_func
	.global _start
_start:
	ldr r0, =msg
	svc #0x11
	svc #0x44

	movs r0, #0
	svc #0x00
	.ltorg
	.section .rodata
msg:	.asciz "before the bad svc\n"
