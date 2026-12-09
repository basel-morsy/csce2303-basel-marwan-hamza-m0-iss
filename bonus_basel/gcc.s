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
	ldr  r4, =inputs
	movs r5, #6
next:
	svc  #0x30            @ INSTRET before -> r0
	movs r6, r0
	ldr  r0, [r4]         @ x
	bl   popcount32
	movs r7, r0           @ result
	svc  #0x30            @ INSTRET after -> r0
	subs r0, r0, r6
	subs r0, r0, #5       @ minus harness: svc, movs, ldr, bl, movs
	movs r6, r0
	ldr  r0, [r4]
	svc  #0x13            @ PUTHEX x
	movs r0, #32
	svc  #0x10
	movs r0, r7
	svc  #0x12            @ PUTINT result
	movs r0, #32
	svc  #0x10
	movs r0, r6
	svc  #0x12            @ PUTINT instructions in popcount32
	movs r0, #10
	svc  #0x10
	adds r4, #4
	subs r5, #1
	bne  next
	movs r0, #0
	svc  #0x00

	.thumb_func
@ GCC -O2 output for popcount32 (cortex-m0); only addresses turned into labels
popcount32:
    movs r3, r0
    movs r0, #0
    cmp  r3, #0
    beq  gc_14
    movs r1, #1
gc_a:
    movs r2, r1
    ands r2, r3
    adds r0, r0, r2
    lsrs r3, r3, #1
    bne  gc_a
gc_14:
    bx   lr
    nop

	.ltorg
	.section .rodata
	.align 2
inputs:	.word 0x00000000, 0x00000001, 0x12345678, 0xAAAAAAAA, 0x80000000, 0xFFFFFFFF
