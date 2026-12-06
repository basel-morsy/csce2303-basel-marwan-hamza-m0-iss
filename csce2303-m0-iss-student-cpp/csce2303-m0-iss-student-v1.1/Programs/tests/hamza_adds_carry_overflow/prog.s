
@ main(void) is not used: this image enters at _start.
@ Hamza test: ADDS carry and overflow, SUBS overflow.

        .syntax unified
        .cpu    cortex-m0
        .thumb

        .section .vectors, "a"
        .word   0x20040000
        .word   _start

        .text
        .thumb_func
        .global _start

_start:
        @ TEST 1: 0xFFFFFFFF + 1 = 0
        @ Expected NZCV = 0110
        ldr     r1, =0xFFFFFFFF
        movs    r2, #1
        adds    r0, r1, r2

        svc     #0x13             @ Print result
        movs    r0, #10
        svc     #0x10             @ Newline

        @ TEST 2: 0x7FFFFFFF + 1 = 0x80000000
        @ Expected NZCV = 1001
        ldr     r1, =0x7FFFFFFF
        movs    r2, #1
        adds    r0, r1, r2

        svc     #0x13
        movs    r0, #10
        svc     #0x10

        @ TEST 3: 0x80000000 - 1 = 0x7FFFFFFF
        @ Expected NZCV = 0011
        ldr     r1, =0x80000000
        movs    r2, #1
        subs    r0, r1, r2

        svc     #0x13
        movs    r0, #10
        svc     #0x10

        movs    r0, #0
        svc     #0x00             @ EXIT successfully

        .ltorg
