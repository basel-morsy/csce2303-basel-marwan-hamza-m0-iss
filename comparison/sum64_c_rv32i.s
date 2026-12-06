.data
arr:
        .word 0xFFFFFFFF,1, 1,0, 0xFFFFFFFF,0, 0x80000000,2
        .word 0x80000000,0, 0,0x10000000, 0xDEADBEEF,0, 0x12345678,3
        .word 0xFFFFFFFE,0, 2,0, 0,0x1234, 0xC0000000,0
        .word 0xC0000000,0, 1,1, 0,0x7FFFFFFF, 0xAAAAAAAA,0

        .text
main:
        la      a0, arr
        li      a1, 16
        jal     ra, sum64
        li      a7, 10
        ecall

sum64:
        blez    a1, sc_L4
        slli    a1, a1, 3
        add     a6, a0, a1
        mv      a5, a0
        li      a1, 0
        li      a0, 0
sc_L3:
        lw      a4, 0(a5)
        lw      a2, 4(a5)
        addi    a5, a5, 8
        add     a4, a0, a4
        sltu    a3, a4, a0
        add     a1, a1, a2
        mv      a0, a4
        add     a1, a3, a1
        bne     a5, a6, sc_L3
        ret
sc_L4:
        li      a0, 0
        li      a1, 0
        ret
