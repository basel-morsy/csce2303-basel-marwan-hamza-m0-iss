.syntax unified
.cpu cortex-m0
.thumb

.section .vectors, "a"
.word 0x20040000
.word _start

.text
.global _start
.thumb_func

_start:
    ldr r0, =0x80000000
    bl popcount32

    cmp r0, #1
    bne fail

    movs r0, #0
    svc #0x00

fail:
    movs r0, #1
    svc #0x00