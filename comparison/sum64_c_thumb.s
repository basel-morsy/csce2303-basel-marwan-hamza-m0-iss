@ main(void) is not used: this image enters at _start.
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
	ldr r0, =arr
	movs r1, #16
	bl sum64
	svc #0x30              @ INSTRET
	svc #0x12
	movs r0, #10
	svc #0x10
	svc #0x31              @ CYCLES
	svc #0x12
	movs r0, #10
	svc #0x10
	movs r0, #0
	svc #0x00

	.thumb_func
sum64:
	push	{r4, r5, lr}
	cmp	r1, #0
	ble	sc_1c
	lsls	r1, r1, #3
	adds	r2, r0, r1
	movs	r3, r0
	movs	r1, #0
	movs	r0, #0
sc_10:
	ldmia	r3!, {r4, r5}
	adds	r0, r0, r4
	adcs	r1, r5
	cmp	r3, r2
	bne	sc_10
sc_1a:
	pop	{r4, r5, pc}
sc_1c:
	movs	r0, #0
	movs	r1, #0
	b	sc_1a
	nop

	.ltorg
	.section .rodata
arr:	.word 0xFFFFFFFF,1, 1,0, 0xFFFFFFFF,0, 0x80000000,2
	.word 0x80000000,0, 0,0x10000000, 0xDEADBEEF,0, 0x12345678,3
	.word 0xFFFFFFFE,0, 2,0, 0,0x1234, 0xC0000000,0
	.word 0xC0000000,0, 1,1, 0,0x7FFFFFFF, 0xAAAAAAAA,0
