        .text
main:
        li      a0, 15
        jal     ra, fib
        li      a7, 10
        ecall

# GCC -O2 output for fib (RV32I), .L labels renamed, auipc+jalr call written as call
fib:
	li	a5,1
	bgeu	a5,a0,L44
	addi	a5,a0,-1
	addi	sp,sp,-144
	andi	a4,a5,-2
	sw	s10,96(sp)
	sub	s10,a0,a4
	sw	s5,116(sp)
	sw	s11,92(sp)
	sw	ra,140(sp)
	mv	s11,s10
	li	s5,0
	li	a1,1
	mv	a4,a5
	beq	s11,a0,L49
L3:
	sw	s3,124(sp)
	addi	s3,a0,-2
	andi	a5,s3,-2
	sw	s0,136(sp)
	sw	s1,132(sp)
	sw	s2,128(sp)
	sw	s6,112(sp)
	sw	s4,120(sp)
	sw	s7,108(sp)
	sw	s8,104(sp)
	sw	s9,100(sp)
	sub	s6,a4,a5
	li	s1,0
	mv	s2,s11
	mv	s0,s3
L9:
	addi	a5,a4,-1
	beq	s6,a4,L50
L6:
	addi	s7,a4,-2
	andi	a4,s7,-2
	sub	s10,a5,a4
	li	s11,0
L13:
	addi	a3,a5,-1
	beq	s10,a5,L51
	addi	s9,a5,-2
	andi	a5,s9,-2
	sub	a5,a3,a5
	li	s4,0
	mv	a6,s5
	mv	a0,s2
	mv	s5,a5
	mv	a4,s6
	mv	s3,s4
	mv	a5,s1
L17:
	addi	a2,a3,-1
	beq	s5,a3,L52
	addi	s8,a3,-2
	andi	s6,s8,-2
	sub	s6,a2,s6
	mv	t5,a6
	mv	t3,a4
	mv	t1,a5
	li	s2,0
	mv	a5,s9
	mv	t4,a0
	mv	s1,s6
	mv	s9,s5
	mv	a4,s8
	mv	a6,s0
	mv	a7,s7
L21:
	addi	a3,a2,-1
	beq	a2,s1,L53
	addi	s6,a2,-2
	andi	s8,s6,-2
	sub	s8,a3,s8
	li	s5,0
L25:
	addi	s4,a3,-1
	beq	a3,s8,L54
	addi	s0,a3,-2
	andi	a2,s0,-2
	addi	a0,a3,-5
	addi	t2,a3,-3
	sub	a3,s4,a2
	sw	a3,24(sp)
	mv	a2,s4
	li	a3,0
	mv	t6,a0
L29:
	lw	a0,24(sp)
	addi	s7,a2,-1
	beq	a2,a0,L55
	andi	a0,t2,-2
	sub	a0,s7,a0
	sw	t5,20(sp)
	sw	a0,12(sp)
	sw	t6,16(sp)
	li	t0,0
	mv	t5,s0
L33:
	lw	a0,12(sp)
	addi	s4,s7,-1
	beq	s7,a0,L56
	li	s0,0
L30:
	addi	a0,s4,-1
	sw	a7,76(sp)
	sw	t5,72(sp)
	sw	a6,68(sp)
	sw	a4,64(sp)
	sw	a5,60(sp)
	sw	t2,56(sp)
	sw	t6,52(sp)
	sw	t0,48(sp)
	sw	a3,44(sp)
	sw	a2,40(sp)
	sw	t1,36(sp)
	sw	t3,32(sp)
	sw	t4,28(sp)
	call	fib
	addi	s4,s4,-2
	li	a1,1
	lw	t4,28(sp)
	lw	t3,32(sp)
	lw	t1,36(sp)
	lw	a2,40(sp)
	lw	a3,44(sp)
	lw	t0,48(sp)
	lw	t6,52(sp)
	lw	t2,56(sp)
	lw	a5,60(sp)
	lw	a4,64(sp)
	lw	a6,68(sp)
	lw	t5,72(sp)
	lw	a7,76(sp)
	add	s0,s0,a0
	bltu	a1,s4,L30
	lw	s4,16(sp)
	addi	s7,s7,-2
	andi	a0,s4,1
	add	a0,a0,s0
	add	t0,t0,a0
	addi	a0,s4,-2
	sw	a0,16(sp)
	bne	s7,a1,L33
	mv	s0,t5
	lw	t5,20(sp)
	addi	s4,t0,1
L31:
	addi	a2,a2,-2
	add	a3,a3,s4
	addi	t2,t2,-2
	addi	t6,t6,-2
	bne	a2,a1,L29
	addi	s7,a3,1
L27:
	mv	a3,s0
	add	s5,s5,s7
	bltu	a1,s0,L25
	add	s0,s0,s5
L23:
	mv	a2,s6
	add	s2,s2,s0
	bltu	a1,s6,L21
	mv	s5,s9
	mv	s8,a4
	mv	s9,a5
	mv	s0,a6
	mv	a0,t4
	mv	a5,t1
	mv	a4,t3
	mv	a6,t5
	mv	s7,a7
	add	s1,s6,s2
L19:
	mv	a3,s8
	add	s3,s3,s1
	bltu	a1,s8,L17
	mv	s5,a6
	mv	s2,a0
	mv	s6,a4
	mv	s1,a5
	add	a2,s8,s3
L15:
	mv	a5,s9
	add	s11,s11,a2
	bltu	a1,s9,L13
	add	a3,s9,s11
	mv	a4,s7
	add	s1,s1,a3
	bltu	a1,s7,L9
L57:
	mv	s3,s0
	add	a5,s7,s1
	mv	s11,s2
	mv	a0,s3
	add	s5,s5,a5
	bgeu	a1,s3,L38
L58:
	addi	a5,s3,-1
	lw	s0,136(sp)
	lw	s1,132(sp)
	lw	s2,128(sp)
	lw	s3,124(sp)
	lw	s4,120(sp)
	lw	s6,112(sp)
	lw	s7,108(sp)
	lw	s8,104(sp)
	lw	s9,100(sp)
	mv	a4,a5
	bne	s11,a0,L3
L49:
	lw	ra,140(sp)
	lw	s10,96(sp)
	lw	s11,92(sp)
	add	a0,a5,s5
	lw	s5,116(sp)
	addi	sp,sp,144
	ret
L54:
	add	s0,s4,s5
	j	L23
L55:
	add	s7,s7,a3
	j	L27
L56:
	mv	s0,t5
	add	s4,s4,t0
	lw	t5,20(sp)
	j	L31
L53:
	mv	s5,s9
	mv	s8,a4
	mv	s9,a5
	mv	s0,a6
	mv	a0,t4
	mv	a5,t1
	mv	a4,t3
	mv	a6,t5
	mv	s7,a7
	add	s1,a3,s2
	j	L19
L52:
	mv	s5,a6
	mv	s2,a0
	mv	s6,a4
	mv	s1,a5
	add	a2,a2,s3
	j	L15
L51:
	add	a3,a3,s11
	mv	a4,s7
	add	s1,s1,a3
	bgeu	a1,s7,L57
	addi	a5,a4,-1
	bne	s6,a4,L6
L50:
	mv	s3,s0
	add	a5,a5,s1
	mv	s11,s2
	mv	a0,s3
	add	s5,s5,a5
	bltu	a1,s3,L58
L38:
	lw	s0,136(sp)
	lw	ra,140(sp)
	add	a0,s3,s5
	lw	s1,132(sp)
	lw	s2,128(sp)
	lw	s3,124(sp)
	lw	s4,120(sp)
	lw	s6,112(sp)
	lw	s7,108(sp)
	lw	s8,104(sp)
	lw	s9,100(sp)
	lw	s5,116(sp)
	lw	s10,96(sp)
	lw	s11,92(sp)
	addi	sp,sp,144
	ret
L44:
	ret
