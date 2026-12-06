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
	movs r1, #20
	bl bubble_thumb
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
bubble_thumb:
        push    {r4, r5, r6, lr}
        cmp     r1, #1
        ble     bt_done
bt_outer:
        movs    r2, r0          @ p = &arr[0]
        subs    r3, r1, #1      @ inner count = remaining - 1
        movs    r4, #0          @ swapped = 0
bt_inner:
        ldr     r5, [r2, #0]    @ a = p[0]
        ldr     r6, [r2, #4]    @ b = p[1]
        cmp     r5, r6
        ble     bt_noswap
        str     r6, [r2, #0]    @ swap
        str     r5, [r2, #4]
        movs    r4, #1          @ swapped = 1
bt_noswap:
        adds    r2, r2, #4      @ p++
        subs    r3, r3, #1
        bne     bt_inner
        cmp     r4, #0
        beq     bt_done
        subs    r1, r1, #1
        cmp     r1, #1
        bgt     bt_outer
bt_done:
        pop     {r4, r5, r6, pc}

	.ltorg
	.data
arr:	.word 34, 217, 116, 371, 616, -67, 62, 128, -400, 235
	.word 17, -20, 512, 0, -9, 999, -1, 45, 300, -128
