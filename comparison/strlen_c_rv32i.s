.data
msg:    .asciz "Basel Marwan Hamza"

        .text
main:
        la      a0, msg
        jal     ra, my_strlen
        li      a7, 10
        ecall

my_strlen:
        lbu     a5, 0(a0)
        mv      a4, a0
        li      a0, 0
        beqz    a5, ms_L4
ms_L3:
        addi    a0, a0, 1
        add     a5, a4, a0
        lbu     a5, 0(a5)
        bnez    a5, ms_L3
        ret
ms_L4:
        ret
