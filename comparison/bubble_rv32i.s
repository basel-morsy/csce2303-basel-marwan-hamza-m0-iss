.data
arr:
        .word 34, 217, 116, 371, 616, -67, 62, 128, -400, 235
        .word 17, -20, 512, 0, -9, 999, -1, 45, 300, -128

        .text
main:
        la      a0, arr
        li      a1, 20
        jal     ra, bubble_rv32i
        li      a7, 10
        ecall

bubble_rv32i:
        addi    t0, a1, -1      # outer limit: i = n - 1
        blez    t0, br_done
br_outer:
        mv      t1, a0          # p = &arr[0]
        mv      t2, t0          # inner steps remaining
        li      t3, 0           # swapped = 0
br_inner:
        lw      t4, 0(t1)       # a = p[0]
        lw      t5, 4(t1)       # b = p[1]
        ble     t4, t5, br_noswap
        sw      t5, 0(t1)       # swap
        sw      t4, 4(t1)
        li      t3, 1           # swapped = 1
br_noswap:
        addi    t1, t1, 4       # p++
        addi    t2, t2, -1
        bgtz    t2, br_inner

        beqz    t3, br_done     # early exit if sorted
        addi    t0, t0, -1
        bgtz    t0, br_outer
br_done:
        ret
