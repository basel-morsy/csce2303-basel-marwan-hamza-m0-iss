@ main(void) is not used: this image enters at _start.
@ marwan_services_read_write: read and write byte counts, end of file, bad descriptors and zero-byte write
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
	movs r0, #0
	ldr r1, =buf
	movs r2, #4
	svc #0x22
	mov r2, r0
	movs r0, #1
	ldr r1, =buf
	svc #0x23
	svc #0x12
	bl newline

	movs r0, #0
	ldr r1, =buf
	movs r2, #100
	svc #0x22
	mov r4, r0
	svc #0x12
	bl newline
	movs r0, #1
	ldr r1, =buf
	mov r2, r4
	svc #0x23
	bl newline

	movs r0, #0
	movs r1, #0
	movs r2, #5
	svc #0x22
	svc #0x12
	bl newline

	movs r0, #1
	ldr r1, =buf
	movs r2, #1
	svc #0x22
	svc #0x12
	bl newline
	movs r0, #3
	ldr r1, =0x40000000
	movs r2, #10
	svc #0x23
	svc #0x12
	bl newline

	movs r0, #1
	ldr r1, =0x40000000
	movs r2, #0
	svc #0x23
	svc #0x12
	bl newline

	movs r0, #2
	ldr r1, =errmsg
	movs r2, #13
	svc #0x23
	svc #0x12
	bl newline

	movs r0, #7
	svc #0x00

@ newline: helper that prints a newline
newline:	movs r0, #10
	svc #0x10
	bx lr
	.ltorg
	.section .rodata
errmsg:	.ascii "to stderr \xff\x80\n"
	.data
buf:	.space 128
