@ main(void) is not used: this image enters at _start.
@ marwan_reset_sp_align: sp set to 0x20040003 at reset and to 0x20030003 by mov sp, r1 has bits 1 and 0 cleared
	.syntax unified
	.cpu cortex-m0
	.thumb
	.section .vectors, "a"
	.word 0x20040003
	.word _start
	.text
	.thumb_func
	.global _start
_start:
	movs r4, #4
	push {r4, lr}
	mov r0, sp
	svc #0x13
	movs r0, #10
	svc #0x10
	pop {r4, r5}
	mov r0, sp
	svc #0x13
	movs r0, #10
	svc #0x10

	ldr r1, =0x20030003
	mov sp, r1
	mov r0, sp
	svc #0x13
	movs r0, #10
	svc #0x10

	movs r0, #0
	svc #0x00
	.ltorg
