# problem 5b: recursive gcd

        .data
value_a:          .asciz "Enter a: "
value_b:          .asciz "Enter b: "
not_positive:     .asciz "Both numbers must be positive.\n"
result:           .asciz "gcd = "

        .text
        .globl main
main:
        la   a0, value_a
        li   a7, 4
        ecall
        li   a7, 5
        ecall
        mv   s0, a0             # s0 = a

        la   a0, value_b
        li   a7, 4
        ecall
        li   a7, 5
        ecall
        mv   s1, a0             # s1 = b

        blez s0, invalid_input      # if (a <= 0 || b <= 0) error
        blez s1, invalid_input      # (a 0 would make it recurse forever)

        mv   a0, s0
        mv   a1, s1
        call gcd                # result = gcd(a, b)
        mv   s2, a0

        la   a0, result
        li   a7, 4
        ecall
        mv   a0, s2
        li   a7, 1
        ecall                   # print result
        j    exit

invalid_input:
        la   a0, not_positive
        li   a7, 4
        ecall
exit:
        li   a7, 10
        ecall

# a0 = a, a1 = b, returns gcd(a, b) in a0
gcd:
        bne  a0, a1, recurse    # if (a == b)
        ret                     #     return a
recurse:
        addi sp, sp, -4
        sw   ra, 0(sp)
        bgtu a0, a1, a_bigger   # if (a > b), unsigned compare
        sub  a1, a1, a0         # else return gcd(a, b - a)
        j    call_gcd
a_bigger:
        sub  a0, a0, a1         # return gcd(a - b, b)
call_gcd:
        call gcd
        lw   ra, 0(sp)
        addi sp, sp, 4
        ret
