@ main(void) is not used: this image enters at _start.
@ basel_ldr_literal_align: literal load at non-4-byte-aligned address rounds (pc + 4) down to multiple of 4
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
	movs r7, #0
	ldr r0, =0x12345678
	bl phex
	ldr r0, =0xCAFEBABE
	bl phex
	movs r0, #10
	svc #0x10

	movs r0, #0
	svc #0x00

@ phex: helper from the public tests
	.thumb_func
phex:	push {r0, lr}
	svc #0x13
	ldr r0, =32
	svc #0x10
	pop {r0, pc}
	.ltorg