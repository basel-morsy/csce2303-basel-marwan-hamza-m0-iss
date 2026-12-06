@ main(void) is not used: this image enters at _start.
@ basel_unaligned_ldrh_reg: register-offset ldrh with odd address faults as unaligned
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
	ldr r1, =0x20000000
	movs r2, #1
	ldrh r0, [r1, r2]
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