@ main(void) is not used: this image enters at _start.
@ basel_signed_loads: ldrb/ldrh vs ldrsb/ldrsh on negative and positive values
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
	ldr r1, =bytes
	ldrb r0, [r1, #0]
	bl phex
	ldrb r0, [r1, #1]
	bl phex
	movs r2, #0
	ldrsb r0, [r1, r2]
	bl phex
	movs r2, #1
	ldrsb r0, [r1, r2]
	bl phex
	movs r0, #10
	svc #0x10

	ldr r1, =halves
	ldrh r0, [r1, #0]
	bl phex
	ldrh r0, [r1, #2]
	bl phex
	movs r2, #0
	ldrsh r0, [r1, r2]
	bl phex
	movs r2, #2
	ldrsh r0, [r1, r2]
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
	.section .rodata
	.balign 2
bytes:	.byte 0x80, 0x7f
	.balign 2
halves:	.hword 0x8001, 0x7fff