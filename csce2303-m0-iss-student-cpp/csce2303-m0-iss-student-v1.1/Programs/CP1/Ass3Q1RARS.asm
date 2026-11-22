# Count and sum of the values in a range with a given step.

.data
prompt_first: .asciz "Enter the first value: "
prompt_last:  .asciz "Enter the last value: "
prompt_step:  .asciz "Enter the step: "
msg_count:    .asciz "Count = "
msg_sum:      .asciz "Sum = "
msg_newline:  .asciz "\n"
msg_badstep:  .asciz "Error: step must be greater than 0.\n"

.text
.globl main

main:
    la   a0, prompt_first
    jal  read_int            # a0 = first
    mv   s0, a0              # s0 = first

    la   a0, prompt_last
    jal  read_int
    mv   s1, a0              # s1 = last

    la   a0, prompt_step
    jal  read_int
    mv   s2, a0              # s2 = step

    blez s2, bad_step        # step <= 0 would loop forever

    mv   a0, s0
    mv   a1, s1
    mv   a2, s2
    jal  range_count_sum     # a0 = count, a1 = sum

    jal  print_results
    j    exit

bad_step:
    la   a0, msg_badstep
    li   a7, 4               # PrintString
    ecall

exit:
    li   a7, 10              # Exit
    ecall

read_int:
    li   a7, 4               # PrintString 
    ecall
    li   a7, 5               # ReadInt 
    ecall
    ret

range_count_sum:
    li   t0, 0               # t0 = count
    li   t1, 0               # t1 = sum
    mv   t2, a0              # t2 = current value
loop:
    bgt  t2, a1, loop_done   # stop once current passes last
    addi t0, t0, 1           # count++
    add  t1, t1, t2          # sum += current
    add  t2, t2, a2          # current += step
    j    loop
loop_done:
    mv   a0, t0
    mv   a1, t1
    ret

print_results:
    mv   t0, a0              # save count (a0 is reused for syscalls)
    mv   t1, a1              # save sum
    la   a0, msg_count
    li   a7, 4
    ecall
    mv   a0, t0
    li   a7, 1               # PrintInt
    ecall
    la   a0, msg_newline
    li   a7, 4
    ecall
    la   a0, msg_sum
    li   a7, 4
    ecall
    mv   a0, t1
    li   a7, 1
    ecall
    la   a0, msg_newline
    li   a7, 4
    ecall
    ret
