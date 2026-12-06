
@ main(void) is not used: this image enters at _start.
@ Hamza test: register-controlled shifts and boundary amounts.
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
        ldr     r6, =0x80000000
        movs    r7, #1

        @ LSLS: Logical Shift Left
        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #0
        lsls    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #31
        lsls    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #32
        lsls    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #33
        lsls    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #255
        lsls    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        @ LSRS: Logical Shift Right
        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #0
        lsrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #31
        lsrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #32
        lsrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #33
        lsrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #255
        lsrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        @ ASRS: Arithmetic Shift Right
        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #0
        asrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #31
        asrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #32
        asrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #33
        asrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #255
        asrs    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        @ RORS: Rotate Right
        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #0
        rors    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #31
        rors    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #32
        rors    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #33
        rors    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        cmp     r6, r7
        ldr     r0, =0x81234567
        movs    r1, #255
        rors    r0, r1
        svc     #0x13
        movs    r0, #10
        svc     #0x10

        movs    r0, #0
        svc     #0x00

        .ltorg
