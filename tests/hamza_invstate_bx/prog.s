
@ main(void) is not used: this image enters at _start.
@ Hamza test: BX to an address with bit 0 clear.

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
        ldr     r0, =bad_target     @ Load an even address
        bx      r0                  @ Should trigger INVSTATE

        .ltorg

@ not marked with .thumb_func. on purpose 
@ Its address must have bit 0 clear.
bad_target:
        nop

