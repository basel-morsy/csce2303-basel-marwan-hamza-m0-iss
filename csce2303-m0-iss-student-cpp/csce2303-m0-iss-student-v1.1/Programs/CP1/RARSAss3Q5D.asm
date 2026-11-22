
.data
msg:        .asciz "Enter a string: "
result_msg: .asciz "\nThe uppercase string is: "
input_str:  .space 100               #space for string

.text
.globl main
main:
    la a0, msg
    li a7, 4
    ecall

    la a0, input_str                 #address of input string
    li a1, 100                       #maximum input length
    li a7, 8                         
    ecall

    la a0, input_str                 #pass string address
    jal ra, toUpper                  #call toUpper function

    la a0, result_msg
    li a7, 4
    ecall

    la a0, input_str
    li a7, 4
    ecall

    li a7, 10
    ecall

toUpper:                     #convert lowercase to uppercase
upper_loop:
    lb t0, 0(a0)                     #load current character
    beq t0,zero, upper_done              #if null terminator, exit

    li t1, 97                        #ASCII value of a
    blt t0, t1, upper_next           #if character<a, skip

    li t1, 122                       #ASCII value of z
    bgt t0, t1, upper_next           #if character>z, skip

    addi t0, t0, -32                 #convert lowercase to uppercase
    sb t0, 0(a0)                     #store modified character

upper_next:
    addi a0, a0, 1                   #move to next character
    j upper_loop

upper_done:
    ret
