@ main(void) is not used: this image enters at _start.
@ marwan_fault_bus_write_partial: write of 8 bytes from the last word of ram faults as bus before printing any byte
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
	movs r0, #65
	svc #0x10
	ldr r1, =0x2003fffc
	ldr r0, =0x45444342
	str r0, [r1]
	movs r0, #1
	movs r2, #8
	svc #0x23

	movs r0, #0
	svc #0x00
	.ltorg
