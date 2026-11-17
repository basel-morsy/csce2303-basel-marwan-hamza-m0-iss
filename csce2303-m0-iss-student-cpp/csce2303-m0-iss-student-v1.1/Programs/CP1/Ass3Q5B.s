@ main(void) is not used: this image enters at _start.
@ HW3 Q5(b): GCD, rewritten in Thumb from the RARS version (Student C).
@ Reads unsigned a and b, calls gcd(a, b), prints "GCD: <result>".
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
        ldr     r0, =prompt_a     @ la a0, prompt_a
        svc     #0x11             @ PUTS (RARS ecall 4)
        svc     #0x15             @ GETINT (r0 = a)
        movs    r4, r0            @ mv s0, a0

        ldr     r0, =prompt_b     @ la a0, prompt_b
        svc     #0x11             @ PUTS
        svc     #0x15             @ GETINT (r0 = b)
        movs    r1, r0            @ mv a1, a0 (b = 2nd argument)
        movs    r0, r4            @ mv a0, s0 (a = 1st argument)
        bl      gcd               @ jal ra, gcd
        movs    r5, r0            @ mv s1, a0 (save result)

        ldr     r0, =result       @ la a0, result
        svc     #0x11             @ PUTS
        movs    r0, r5            @ mv a0, s1
        svc     #0x12             @ PUTINT (RARS ecall 1)
        ldr     r0, =newline      @ la a0, newline
        svc     #0x11             @ PUTS
        movs    r0, #0            @ exit status 0
        svc     #0x00             @ EXIT (RARS ecall 10)

@ gcd: r0 = a, r1 = b (unsigned); returns r0 = gcd(a, b)
gcd:
        cmp     r0, r1            @ compare a with b, sets the flags
        beq     gcd_done          @ beq a0, a1, gcd_done
        bhi     gcd_reduce_a      @ bltu a1, a0, gcd_reduce_a (a > b unsigned)
        subs    r1, r1, r0        @ sub a1, a1, a0 (b = b - a)
        b       gcd               @ j gcd
gcd_reduce_a:
        subs    r0, r0, r1        @ sub a0, a0, a1 (a = a - b)
        b       gcd               @ j gcd
gcd_done:
        bx      lr                @ ret

        .ltorg                    @ literal pool for the ldr rX, =label constants

        .section .rodata
prompt_a: .asciz "Enter positive unsigned a: "
prompt_b: .asciz "Enter positive unsigned b: "
result:   .asciz "GCD: "
newline:  .asciz "\n"
