.data
arr:
        .word 34, 217, 116, 371, 616, -67, 62, 128, -400, 235
        .word 17, -20, 512, 0, -9, 999, -1, 45, 300, -128

        .text
main:
        la      a0, arr
        li      a1, 20
        jal     ra, bubble
        li      a7, 10
        ecall

bubble:
        blez    a1, bc_L1
        li      a5, 1
        beq     a1, a5, bc_L1
        slli    a2, a1, 2
        add     a2, a0, a2
        li      a6, 0
        addi    a0, a0, 4
bc_L6:
        mv      a5, a0
bc_L5:
        lw      a4, -4(a5)
        lw      a3, 0(a5)
        bge     a3, a4, bc_L4
        sw      a3, -4(a5)
        sw      a4, 0(a5)
bc_L4:
        addi    a5, a5, 4
        bne     a5, a2, bc_L5
        addi    a6, a6, 1
        bne     a1, a6, bc_L6
bc_L1:
        ret
