.data
msg:    .asciz "Basel Marwan Hamza"

        .text
main:
        la      a0, msg
        jal     ra, strlen_rv32i
        li      a7, 10
        ecall

strlen_rv32i:
        li      t2, 0           # len = 0
str_loop:
        add     t1, a0, t2      # [1] address = base + len
        lbu     t1, 0(t1)       # [2] load unsigned byte
        beqz    t1, str_done    # [3] exit if null terminator
        addi    t2, t2, 1       # [4] len++
        j       str_loop        # [5] repeat loop (5 instructions in loop)
str_done:
        mv      a0, t2          # return length in a0
        ret
