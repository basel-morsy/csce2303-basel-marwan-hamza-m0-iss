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
	ldr r0, =msg
	bl my_strlen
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
my_strlen:
	ldrb	r3, [r0, #0]
	movs	r2, r0
	movs	r0, #0
	cmp	r3, #0
	beq	ms_12
ms_a:
	adds	r0, #1
	ldrb	r3, [r2, r0]
	cmp	r3, #0
	bne	ms_a
ms_12:
	bx	lr

	.ltorg
	.section .rodata
msg:	.asciz "Basel Marwan Hamza"
