.syntax unified
.cpu cortex-m0
.thumb
.text

.global popcount32
.type popcount32, %function
.thumb_func

popcount32:
    movs r1, #0
    cmp  r0, #0
    beq  done

loop:
    adds r1, #1
    subs r2, r0, #1
    ands r0, r2
    bne  loop

done:
    mov  r0, r1
    bx   lr

.size popcount32, .-popcount32
