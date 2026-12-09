@ GCC -O2 output for popcount32 (cortex-m0); only addresses turned into labels
popcount32:
    movs r3, r0
    movs r0, #0
    cmp  r3, #0
    beq  gc_14
    movs r1, #1
gc_a:
    movs r2, r1
    ands r2, r3
    adds r0, r0, r2
    lsrs r3, r3, #1
    bne  gc_a
gc_14:
    bx   lr
    nop
