@ main(void) is not used: this image enters at _start.
@ basel_stm_base_in_list: stm r1!, {r1, r2} stores original r1 and writes back r1 + 8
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
	ldr r2, =0x22222222
	stm r1!, {r1, r2}

	ldr r3, =0x20000000
	ldr r0, [r3, #0]
	bl phex
	ldr r0, [r3, #4]
	bl phex

	movs r0, r1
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