@ main(void) is not used: this image enters at _start.
	.syntax unified
	.cpu cortex-m0
	.thumb
	.section .vectors, "a"
	.word 0x20040000
	.word _start
	.text
	.thumb_func
	.global _start
_start:
	ldr r0, =arr
	movs r1, #16
	bl sum64_thumb
	svc #0x30              @ INSTRET
	svc #0x12
	movs r0, #10
	svc #0x10
	svc #0x31              @ CYCLES
	svc #0x12
	movs r0, #10
	svc #0x10
	movs r0, #0
	svc #0x00

	.thumb_func
sum64_thumb:
        push    {r4, r5, lr}    @ save callee-saved r4-r5 and return address
        movs    r2, #0          @ sum_lo = 0
        movs    r3, #0          @ sum_hi = 0
        cmp     r1, #0
        beq     s64t_done
s64t_loop:
        ldmia   r0!, {r4, r5}   @ r4 = low, r5 = high; advance r0 by 8 bytes
        adds    r2, r2, r4      @ sum_lo += low; set Carry
        adcs    r3, r3, r5      @ sum_hi += high + Carry
        subs    r1, r1, #1      @ n--
        bne     s64t_loop       @ 5 instructions inside loop body
s64t_done:
        mov     r0, r2          @ return sum_lo in r0
        mov     r1, r3          @ return sum_hi in r1
        pop     {r4, r5, pc}    @ restore r4-r5 and return

	.ltorg
	.section .rodata
arr:	.word 0xFFFFFFFF,1, 1,0, 0xFFFFFFFF,0, 0x80000000,2
	.word 0x80000000,0, 0,0x10000000, 0xDEADBEEF,0, 0x12345678,3
	.word 0xFFFFFFFE,0, 2,0, 0,0x1234, 0xC0000000,0
	.word 0xC0000000,0, 1,1, 0,0x7FFFFFFF, 0xAAAAAAAA,0
