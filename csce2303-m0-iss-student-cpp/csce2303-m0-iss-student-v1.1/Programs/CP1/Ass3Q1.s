@ main(void) is not used: this image enters at _start.
@ CSCE2303 HW3 - Problem 1
@ Count and sum of the values in a range with a given step.
        .syntax unified
        .cpu    cortex-m0
        .thumb

        .section .vectors, "a"
        .word   0x20040000              @ initial sp: top of RAM
        .word   _start                  @ reset vector

        .text
        .thumb_func
        .global _start
_start:
main:
        ldr  r0, =prompt_first          @ la   a0, prompt_first
        bl   read_int                   @ jal  read_int
        mov  r4, r0                     @ mv   s0, a0

        ldr  r0, =prompt_last
        bl   read_int
        mov  r5, r0                     @ mv   s1, a0

        ldr  r0, =prompt_step
        bl   read_int
        mov  r6, r0                     @ mv   s2, a0

        cmp  r6, #0                     @ blez s2, bad_step
        ble  bad_step

        mov  r0, r4                     @ mv   a0, s0
        mov  r1, r5                     @ mv   a1, s1
        mov  r2, r6                     @ mv   a2, s2
        bl   range_count_sum

        bl   print_results
        b    exit                       @ j    exit

bad_step:
        ldr  r0, =msg_badstep
        svc  #0x11                      @ li a7, 4  +  ecall  (PrintString)

exit:
        movs r0, #0                     @ li a7, 10 +  ecall  (Exit, status 0)
        svc  #0x00

read_int:
        svc  #0x11                      @ li a7, 4  +  ecall  (PrintString)
        svc  #0x15                      @ li a7, 5  +  ecall  (ReadInt -> r0)
        bx   lr                         @ ret

range_count_sum:
        push {r4, r5, lr}               @ ARM: save registers used as t1, t2
        movs r3, #0                     @ li   t0, 0
        movs r4, #0                     @ li   t1, 0
        mov  r5, r0                     @ mv   t2, a0
loop:
        cmp  r5, r1                     @ bgt  t2, a1, loop_done
        bgt  loop_done
        adds r3, r3, #1                 @ addi t0, t0, 1
        adds r4, r4, r5                 @ add  t1, t1, t2
        adds r5, r5, r2                 @ add  t2, t2, a2
        b    loop
loop_done:
        mov  r0, r3                     @ mv   a0, t0
        mov  r1, r4                     @ mv   a1, t1
        pop  {r4, r5, pc}               @ ret

print_results:
        mov  r2, r0                     @ mv   t0, a0
        mov  r3, r1                     @ mv   t1, a1
        ldr  r0, =msg_count
        svc  #0x11                      @ li a7, 4  +  ecall  (PrintString)
        mov  r0, r2
        svc  #0x12                      @ li a7, 1  +  ecall  (PrintInt)
        ldr  r0, =msg_newline
        svc  #0x11
        ldr  r0, =msg_sum
        svc  #0x11
        mov  r0, r3
        svc  #0x12
        ldr  r0, =msg_newline
        svc  #0x11
        bx   lr                         @ ret

        .ltorg                          @ literal pool for the ldr rX, =label constants

        .section .rodata
prompt_first: .asciz "Enter the first value: "
prompt_last:  .asciz "Enter the last value: "
prompt_step:  .asciz "Enter the step: "
msg_count:    .asciz "Count = "
msg_sum:      .asciz "Sum = "
msg_newline:  .asciz "\n"
msg_badstep:  .asciz "Error: step must be greater than 0.\n"
