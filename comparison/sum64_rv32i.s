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
        jal     ra, sum64_rv32i
        li      a7, 10
        ecall

sum64_rv32i:
        li      t2, 0           # sum_lo = 0
        li      t4, 0           # sum_hi = 0
        beqz    a1, s64r_done
s64r_loop:
        lw      t0, 0(a0)       # low word
        lw      t1, 4(a0)       # high word
        addi    a0, a0, 8       # advance pointer by 8 bytes
        add     t2, t2, t0      # sum_lo += low
        sltu    t3, t2, t0      # carry = (sum_lo < low) ? 1 : 0
        add     t4, t4, t1      # sum_hi += high
        add     t4, t4, t3      # sum_hi += carry
        addi    a1, a1, -1      # n--
        bnez    a1, s64r_loop
s64r_done:
        mv      a0, t2          # return sum_lo in a0
        mv      a1, t4          # return sum_hi in a1
        ret
