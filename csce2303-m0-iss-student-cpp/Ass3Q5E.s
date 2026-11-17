@ main(void) is not used: this image enters at _start.
@ CSCE 2303 assembly template. Keep the vector table; write your program after _start.
@ r1 = g, r3 = i, r5 = &A, r2 = g - i, r4 = i * 4

        .syntax unified
        .cpu    cortex-m0
        .thumb

        .section .vectors, "a"
        .word   0x20040000        @ initial sp: top of RAM
        .word   _start            @ reset vector

        .text
        .thumb_func
        .global _start
_start:
        svc #0x15                 @ GETINT: g
        movs r3, #0               @ addi s3, zero, 0
        movs r1, r0
        ldr r5, =array
    Loop:
        cmp r3, #4                @ addi t0, zero, 4 + bge s3, t0, Exit
        bge Exit
        subs r2, r1, r3           @ sub t1, s1, s3
        lsls r4, r3, #2           @ slli t2, s3, 2
        str r2, [r5, r4]          @ add t2, s5, t2 + sw t1, 0(t2)
        adds r3, #1               @ addi s3, s3, 1
        b Loop                    @ jal zero, Loop
    Exit:
        @ print A[0..3]
        ldr r0, [r5, #0]
        svc #0x12                 @ PUTINT
        movs r0, #32
        svc #0x10                 @ PUTCHAR
        ldr r0, [r5, #4]
        svc #0x12                 @ PUTINT
        movs r0, #32
        svc #0x10                 @ PUTCHAR
        ldr r0, [r5, #8]
        svc #0x12                 @ PUTINT
        movs r0, #32
        svc #0x10                 @ PUTCHAR
        ldr r0, [r5, #12]
        svc #0x12                 @ PUTINT
        movs r0, #10
        svc #0x10                 @ PUTCHAR
        movs r0, #0
        svc #0x00                 @ EXIT 0

        .data
        .balign 4
array:  .space 16