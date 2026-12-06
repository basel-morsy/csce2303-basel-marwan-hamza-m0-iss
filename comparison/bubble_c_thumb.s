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
	movs r1, #20
	bl bubble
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
bubble:
	push	{r4, r5, r6, lr}
	cmp	r1, #0
	ble	bc_2c
	cmp	r1, #1
	beq	bc_2c
	movs	r6, #0
	lsls	r5, r1, #2
	subs	r3, r0, #4
	adds	r5, r5, r3
bc_12:
	movs	r3, r0
bc_14:
	ldr	r2, [r3, #0]
	ldr	r4, [r3, #4]
	cmp	r2, r4
	ble	bc_20
	str	r4, [r3, #0]
	str	r2, [r3, #4]
bc_20:
	adds	r3, #4
	cmp	r3, r5
	bne	bc_14
	adds	r6, #1
	cmp	r1, r6
	bne	bc_12
bc_2c:
	pop	{r4, r5, r6, pc}
	nop

	.ltorg
	.data
arr:	.word 34, 217, 116, 371, 616, -67, 62, 128, -400, 235
	.word 17, -20, 512, 0, -9, 999, -1, 45, 300, -128
