@ main(void) is not used: this image enters at _start.
@ harness for strlen_thumb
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
	bl strlen_thumb        @ this is deleted in the baseline
	svc #0x30              @ INSTRET -> r0
	svc #0x12              @ print it
	movs r0, #10
	svc #0x10              @ newline
	svc #0x31              @ CYCLES -> r0
	svc #0x12              @ print it
	movs r0, #0
	svc #0x00
    bx lr

	.thumb_func
strlen_thumb:
	movs r1, #0            @ n = 0
sl_loop:
	ldrb r2, [r0, r1]      @ r2 = str[n]
	cmp  r2, #0
	beq  sl_done           @ hit '\0' -> stop
	adds r1, r1, #1        @ n++
	b    sl_loop
sl_done:
	movs r0, r1            @ return n
	

	.ltorg
	.section .rodata
msg:	.asciz "Basel Marwan Hamza"