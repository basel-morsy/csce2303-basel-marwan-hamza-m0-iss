# Individual reflection: Marwan (Member C)

## Question 1: What does a flags register buy, and what does it cost?

Because you get reuse (and compact branches). For example, in my Thumb GCD if I have one cmp r0,r1 that sets the flags and two branches to use them. A beq gcd_done and then bhi gcd_reduce_a. The branch doesn't specify any registers for a thumb instruction so the beq can fit into 16 bits (d004 is condition (4-bits) + offset(8)). But if you want RV32I to do something similar with beq a0,a1,label it has to name two registers and thus needs 32. Also for example the carry flag means that a 64-bit add takes two instructions (adds then adcs). In RV32I you need to use add, sltu, add, add just to re-construct the carry bit.

But there is a cost here because now flags are an implicit register which most every instruction writes and every conditional branch reads. So if you have a pipelined or out of order core it needs to track/rename this like any other real register. And partial updates don't help since for example in muls only N and Z change so the new flags are now some combination old value + new value. For instance, I see in my trace code that we print a register if and when it changes but NZCV gets printed on every line because almost any instruction may update them.

## Question 2: A spill caused by the r0 to r7 limit

I made a simple loop to count a character in a string (count_char.c). The GCC code for the M0 puts it inside of push {r4, r5, lr} / pop {r4, r5, pc}. RV32I doesn't use stack at all and uses a4/a5 registers. Loop uses 6 values: count value, end pointer, character value, current pointer, loaded byte, temp value. M0 has scratch registers r0..r3 and r12 but 16-bit ldrb / adds / negs cannot use r12 so GCC needs to use (and save) r4/r5. The same C code for Cortex-M3 which uses 32bit instructions that can use r12 doesn't have push or pop at all! In our cycle model, M0 has 10 cycles per call for saving and restoring (push is 4, then pop with pc loading is 6) and 6 memory accesses, but the pop also replaces the 3-cycle bx lr, so the real extra is 7 cycles.

## Question 3: Three places where I missed x0

First in my Thumb string length loop I have cmp r2,#0 before bne loop (ldrb doesn't modify flags). In rv32i I had bnez t1,loop (bne t1,x0,loop really), so the extra cmp runs 44 times in total. That's the difference between my 180 Thumb and 136 RV32I instructions. Second in RARS GCD, I have blez s0,invalid_input for both inputs. It's bge x0,s0, invalid_input (each is a single instruction). My translated Thumb code reads unsigned numbers so it omits that test. If not then I would need cmp r4,#0 and ble each time (for two inputs) - double the number of instructions. Third when exiting with status 0, i have movs r0,#0. You can see its side effect in my trace: 2000 r0=00000000 NZCV=0100 On M0 there are simple ways to get a zero (movs,eors and subs) but they modify flags too. While RV32I li a0,0 is addi a0,x0,0 - nothing else affected.

## Question 5: PUSH and POP vs sw and lw

My marwan_reset_sp_align test has second instruction "push {r4, lr}" (after movs r4, #4) which is single (b510) 2 bytes instruction trace line has two writes [2003fff8]=00000004 and [2003fffc]=ffffffff. All registers that saved by push pass my write_mem() function to writes[] list so I need space for 9 items in this list (push {r0-r7, lr}).

RV32I prologue is addi sp,sp,-8, sw ra,4(sp),sw s0,0(sp) - 12 bytes.

epilogue lw,lw,addi,ret is 16 bytes vs pop {r4,pc} which is only 2 bytes.

So PUSH and POP are much smaller but not faster for 5 stage pipeline. Because memory stage can make single access per cycle so two registers push takes it for two cycles. That stalls next instructions.

Three RV32I instructions pass one per cycle. Our cycle model confirms that this push has cost of 3 cycles the same as three RV32I instructions
