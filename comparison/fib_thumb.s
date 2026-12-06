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
	movs r0, #15
	bl fib_thumb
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
fib_thumb:
        cmp     r0, #1          @ if n <= 1, return n
        bls     ft_done
        push    {r0, lr}        @ save n and return address
        subs    r0, r0, #1      @ arg = n - 1
        bl      fib_thumb       @ r0 = fib(n - 1)
        pop     {r1, r2}        @ r1 = n, r2 = return address
        push    {r0, r2}        @ save fib(n - 1) and return address
        subs    r0, r1, #2      @ arg = n - 2
        bl      fib_thumb       @ r0 = fib(n - 2)
        pop     {r1, r2}        @ r1 = fib(n - 1), r2 = return address
        adds    r0, r0, r1      @ r0 = fib(n - 2) + fib(n - 1)
        bx      r2              @ return
ft_done:
        bx      lr

	.ltorg
