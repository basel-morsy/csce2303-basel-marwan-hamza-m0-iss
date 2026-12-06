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
	bl fib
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

@ GCC 13.2 -O2 output for fib (cortex-m0), addresses turned into labels
	.thumb_func
fib:
	push	{r4, r5, r6, r7, lr}
	mov	lr, fp
	mov	r7, sl
	mov	r6, r9
	mov	r5, r8
	push	{r5, r6, r7, lr}
	sub	sp, #84
	cmp	r0, #1
	bhi	fc_14
	b	fc_246
fc_14:
	subs	r3, r0, #1
	movs	r2, #1
	movs	r1, r3
	bics	r1, r2
	subs	r2, r0, r1
	mov	sl, r2
	movs	r2, #0
	movs	r6, r0
	movs	r7, r2
	movs	r2, r3
	cmp	sl, r6
	bne	fc_2e
	b	fc_240
fc_2e:
	subs	r6, #2
	movs	r1, #1
	movs	r3, r6
	bics	r3, r1
	subs	r3, r2, r3
	movs	r4, #0
	movs	r1, r2
	mov	r9, r3
	mov	fp, sl
fc_40:
	subs	r2, r1, #1
	cmp	r9, r1
	bne	fc_48
	b	fc_22c
fc_48:
	subs	r5, r1, #2
	movs	r3, r5
	movs	r1, #1
	bics	r3, r1
	subs	r3, r2, r3
	str	r3, [sp, #72]
	movs	r3, #0
	mov	sl, r6
	mov	r8, r3
	str	r7, [sp, #40]
fc_5c:
	ldr	r1, [sp, #72]
	subs	r3, r2, #1
	cmp	r1, r2
	bne	fc_66
	b	fc_216
fc_66:
	subs	r7, r2, #2
	movs	r1, #1
	movs	r2, r7
	bics	r2, r1
	subs	r2, r3, r2
	str	r2, [sp, #76]
	mov	r2, r9
	movs	r1, #0
	str	r2, [sp, #48]
	mov	r2, fp
	str	r4, [sp, #44]
	movs	r4, r1
	str	r2, [sp, #52]
	str	r5, [sp, #56]
fc_82:
	ldr	r1, [sp, #76]
	subs	r2, r3, #1
	cmp	r1, r3
	bne	fc_8c
	b	fc_204
fc_8c:
	subs	r5, r3, #2
	movs	r3, r5
	movs	r1, #1
	bics	r3, r1
	subs	r3, r2, r3
	str	r3, [sp, #28]
	movs	r3, #0
	mov	fp, r3
	mov	r3, r8
	mov	r9, r5
	mov	r8, fp
	str	r3, [sp, #60]
	str	r4, [sp, #64]
	str	r7, [sp, #68]
fc_a8:
	ldr	r1, [sp, #28]
	subs	r3, r2, #1
	cmp	r2, r1
	bne	fc_b2
	b	fc_1f2
fc_b2:
	subs	r4, r2, #2
	movs	r2, r4
	movs	r1, #1
	mov	fp, sl
	movs	r7, #0
	mov	sl, r4
	bics	r2, r1
	subs	r2, r3, r2
	str	r2, [sp, #32]
fc_c4:
	ldr	r2, [sp, #32]
	subs	r5, r3, #1
	cmp	r3, r2
	bne	fc_ce
	b	fc_1d6
fc_ce:
	subs	r2, r3, #3
	subs	r6, r3, #2
	movs	r3, r6
	str	r2, [sp, #12]
	movs	r2, #1
	bics	r3, r2
	subs	r3, r5, r3
	str	r3, [sp, #36]
	movs	r3, #0
	str	r3, [sp, #0]
fc_e2:
	ldr	r3, [sp, #36]
	subs	r4, r5, #1
	cmp	r5, r3
	beq	fc_1e0
	movs	r2, #1
	subs	r3, r5, #4
	str	r3, [sp, #24]
	ldr	r3, [sp, #12]
	bics	r3, r2
	subs	r3, r4, r3
	str	r3, [sp, #20]
	movs	r3, #0
	str	r3, [sp, #4]
fc_fc:
	subs	r3, r4, #1
	str	r3, [sp, #8]
	ldr	r3, [sp, #20]
	cmp	r4, r3
	beq	fc_1e8
	movs	r3, #0
	str	r3, [sp, #16]
fc_10a:
	ldr	r3, [sp, #8]
	subs	r0, r3, #1
	bl	fib
	ldr	r2, [sp, #16]
	ldr	r3, [sp, #8]
	mov	ip, r2
	add	ip, r0
	mov	r2, ip
	subs	r3, #2
	str	r3, [sp, #8]
	str	r2, [sp, #16]
	cmp	r3, #1
	bhi	fc_10a
	ldr	r1, [sp, #16]
	movs	r3, #1
	mov	ip, r1
	ldr	r2, [sp, #24]
	ldr	r1, [sp, #4]
	ands	r3, r2
	add	r3, ip
	mov	ip, r1
	add	ip, r3
	mov	r3, ip
	subs	r4, #2
	str	r3, [sp, #4]
	subs	r3, r2, #2
	str	r3, [sp, #24]
	cmp	r4, #1
	bne	fc_fc
	ldr	r3, [sp, #4]
	adds	r3, #1
fc_14a:
	ldr	r2, [sp, #0]
	subs	r5, #2
	mov	ip, r2
	add	ip, r3
	mov	r3, ip
	str	r3, [sp, #0]
	ldr	r3, [sp, #12]
	subs	r3, #2
	str	r3, [sp, #12]
	cmp	r5, #1
	bne	fc_e2
	ldr	r4, [sp, #0]
	adds	r4, #1
fc_164:
	movs	r3, r6
	adds	r7, r7, r4
	cmp	r6, #1
	bhi	fc_c4
	mov	r4, sl
	mov	sl, fp
	adds	r7, r6, r7
fc_172:
	movs	r2, r4
	add	r8, r7
	cmp	r4, #1
	bhi	fc_a8
	ldr	r3, [sp, #60]
	mov	fp, r8
	movs	r6, r4
	mov	r8, r3
	mov	r5, r9
	ldr	r7, [sp, #68]
	ldr	r4, [sp, #64]
	add	r6, fp
fc_18a:
	movs	r3, r5
	adds	r4, r4, r6
	cmp	r5, #1
	bls	fc_194
	b	fc_82
fc_194:
	ldr	r3, [sp, #48]
	movs	r1, r4
	mov	r9, r3
	ldr	r3, [sp, #52]
	movs	r0, r5
	mov	fp, r3
	ldr	r4, [sp, #44]
	ldr	r5, [sp, #56]
	adds	r1, r0, r1
fc_1a6:
	movs	r2, r7
	add	r8, r1
	cmp	r7, #1
	bls	fc_1b0
	b	fc_5c
fc_1b0:
	movs	r1, r7
	movs	r3, r1
	add	r3, r8
	mov	r6, sl
	movs	r1, r5
	ldr	r7, [sp, #40]
	adds	r4, r4, r3
	cmp	r5, #1
	bls	fc_1c4
	b	fc_40
fc_1c4:
	adds	r4, r5, r4
	mov	sl, fp
	adds	r7, r7, r4
	cmp	r6, #1
	bhi	fc_236
fc_1ce:
	mov	r9, r7
	movs	r0, r6
	add	r0, r9
	b	fc_246
fc_1d6:
	mov	r4, sl
	mov	sl, fp
	mov	fp, r5
	add	r7, fp
	b	fc_172
fc_1e0:
	ldr	r3, [sp, #0]
	mov	ip, r3
	add	r4, ip
	b	fc_164
fc_1e8:
	ldr	r2, [sp, #4]
	ldr	r3, [sp, #8]
	mov	ip, r2
	add	r3, ip
	b	fc_14a
fc_1f2:
	mov	fp, r8
	ldr	r2, [sp, #60]
	add	r3, fp
	mov	r8, r2
	mov	r5, r9
	movs	r6, r3
	ldr	r4, [sp, #64]
	ldr	r7, [sp, #68]
	b	fc_18a
fc_204:
	movs	r1, r4
	ldr	r3, [sp, #48]
	ldr	r4, [sp, #44]
	mov	r9, r3
	ldr	r3, [sp, #52]
	ldr	r5, [sp, #56]
	mov	fp, r3
	adds	r1, r2, r1
	b	fc_1a6
fc_216:
	add	r3, r8
	mov	r6, sl
	movs	r1, r5
	ldr	r7, [sp, #40]
	adds	r4, r4, r3
	cmp	r5, #1
	bls	fc_1c4
	subs	r2, r1, #1
	cmp	r9, r1
	beq	fc_22c
	b	fc_48
fc_22c:
	adds	r4, r2, r4
	mov	sl, fp
	adds	r7, r7, r4
	cmp	r6, #1
	bls	fc_1ce
fc_236:
	subs	r3, r6, #1
	movs	r2, r3
	cmp	sl, r6
	beq	fc_240
	b	fc_2e
fc_240:
	mov	r9, r7
	add	r3, r9
	movs	r0, r3
fc_246:
	add	sp, #84
	pop	{r4, r5, r6, r7}
	mov	fp, r7
	mov	sl, r6
	mov	r9, r5
	mov	r8, r4
	pop	{r4, r5, r6, r7, pc}

	.ltorg
