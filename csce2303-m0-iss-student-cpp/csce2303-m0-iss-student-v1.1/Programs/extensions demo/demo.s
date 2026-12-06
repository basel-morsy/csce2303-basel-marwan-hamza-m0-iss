
@ main(void) is not used: this image enters at _start.
@ CSCE 2303 assembly template. Debugging Aids demonstration.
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
        svc     #0x43             @ TRACE_OFF: first instruction

        ldr     r4, =array        @ Address of array
        movs    r5, #8            @ Eight words

fill_loop:
        svc     #0x32             @ RAND: result in r0
        str     r0, [r4]          @ Store random number
        adds    r4, #4            @ Next word
        subs    r5, #1
        bne     fill_loop

        ldr     r0, =array
        movs    r1, #32           @ 8 words = 32 bytes
        svc     #0x41             @ DUMP_MEM: original array

        movs    r6, #7            @ Outer loop: 7 passes

        svc     #0x42             @ TRACE_ON

       
outer_loop:
        ldr     r4, =array
        movs    r5, r6            @ Comparisons in this pass

inner_loop:
        ldr     r2, [r4]          @ First element
        ldr     r3, [r4, #4]      @ Next element
        cmp     r2, r3
        bls     no_swap           @ Skip if first <= second

        str     r3, [r4]          @ Swap elements
        str     r2, [r4, #4]

no_swap:
        adds    r4, #4
        subs    r5, #1
        bne     inner_loop

        subs    r6, #1
        bne     outer_loop

        svc     #0x43             @ TRACE_OFF

        ldr     r0, =array
        movs    r1, #32
        svc     #0x41             @ DUMP_MEM: sorted array

        movs    r0, #0
        svc     #0x00             @ EXIT

        .ltorg

        .section .bss
        .align  2
array:
        .space  32                @ Reserve 8 words in RAM
