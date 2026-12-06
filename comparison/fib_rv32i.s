.text
main:
        li      a0, 15
        jal     ra, fib_rv32i
        li      a7, 10
        ecall

fib_rv32i:
        li      t0, 1
        ble     a0, t0, fr_done # if n <= 1, return n
        addi    sp, sp, -12     # allocate frame for ra, n, fib(n-1)
        sw      ra, 8(sp)
        sw      a0, 4(sp)
        addi    a0, a0, -1      # n - 1
        jal     ra, fib_rv32i   # a0 = fib(n - 1)
        sw      a0, 0(sp)       # save fib(n - 1)
        lw      a0, 4(sp)       # restore n
        addi    a0, a0, -2      # n - 2
        jal     ra, fib_rv32i   # a0 = fib(n - 2)
        lw      t0, 0(sp)       # t0 = fib(n - 1)
        add     a0, a0, t0      # fib(n - 2) + fib(n - 1)
        lw      ra, 8(sp)       # restore ra
        addi    sp, sp, 12
fr_done:
        ret
