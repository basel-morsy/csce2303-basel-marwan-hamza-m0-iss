
@ main(void) is not used: this image enters at _start.
@ Hamza test: BLX function pointer.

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
        ldr     r4, =my_function    @ Load function address
        blx     r4                  @ Call function through pointer

        movs    r0, #0
        svc     #0x00               @ Exit successfully

        .thumb_func
        .global my_function
my_function:
        ldr     r0, =msg
        svc     #0x11               @ PUTS: print message
        bx      lr                  @ Return to caller

        .ltorg

        .section .rodata
msg:
        .asciz  "BLX function pointer works!\n"
