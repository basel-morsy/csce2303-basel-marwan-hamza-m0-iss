@ ToUpper program from assignment 3, question 5c. Copied template from templates folder.
@ main(void) is not used: this image enters at _start.
@ CSCE 2303 assembly template. Keep the vector table; write your program after _start.
        .syntax unified
        .cpu    cortex-m0
        .thumb

        .section .vectors, "a"
        .word   0x20040000        @ initial sp: top of RAM
        .word   _start            @ reset vector
        .bss
        InputString:
                    .space 100


        .text
        .thumb_func
        .global _start
_start:
        ldr r1, =InputString   @ saving base address for input string
        ldr     r0, =Prompt
        svc     #0x11             @ PUTS
        movs    r2, #0
Read_String:
        svc     #0x14            
        cmp     r0, #10
        beq end
        cmp     r2, #99            @ Buffer can hold 99 characters + '\0'
        beq     end
        strb    r0, [r1,r2]

        adds    r2, #1
        b Read_String
end:
movs    r0, #0
        strb    r0, [r1, r2]      @ Add null terminator
        ldr    r0,=InputString 
        bl toUpper
        ldr     r0, =output
        svc     #0x11             @ Print converted string
        ldr     r0, =InputString
        svc     #0x11

        movs    r0, #0
        svc     #0x00   
        
        .thumb_func          @ Exit successfully
toUpper:
        mov     r1, r0             @ Copy base address into r1

Upper_Loop:
        ldrb    r2, [r1]           
        cmp     r2, #0             
        beq     Upper_Done

        cmp     r2, #97            @ Compare with 'a'
        blo     Next_Char          @ If below 'a', skip conversion

        cmp     r2, #122           @ Compare with 'z'
        bhi     Next_Char          @ If above 'z', skip conversion

        subs    r2, #32            @ Convert lowercase to uppercase
        strb    r2, [r1]           @ Store converted character

Next_Char:
        adds    r1, #1             @ Move to next character
        b  Upper_Loop

Upper_Done:
        bx  lr                 @ Return to _start


        .ltorg                    @ literal pool for the ldr rX, =value constants

        .section .rodata
Prompt: .asciz "Enter the String:"
output: .asciz "Uppercase String: "