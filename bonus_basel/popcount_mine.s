popcount32:
    movs    r1, r0          @ r1 = x (also sets Z=1 if x == 0; r0 is already 0)
    beq     .Ldone          @ if x == 0, return 0
    movs    r0, #0          @ count = 0
    movs    r2, #0          @ r2 = 0 (for adding Carry)
.Lloop:
    lsrs    r1, r1, #1      @ x >>= 1; bit 0 goes into Carry flag (C)
    adcs    r0, r2          @ count += 0 + C
    cmp     r1, #0          @ while (x != 0)
    bne     .Lloop
.Ldone:
    bx      lr
