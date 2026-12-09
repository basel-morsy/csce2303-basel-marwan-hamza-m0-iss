## Basel Morsy (Member A: decoder, disassembler, loads, stores, PUSH and POP)

### CP1: 
For CP1, I wrote the decoder and disassembler.
In `src/decoder.cpp`, I defined the `Opcode` enum, which consists of one value for each of the 67 encodings + UNDEFINED. 
I also defined the `Instruction` struct that the rest of the team builds on.
As for the decode function, it takes the instruction's halfword (and the next one for BL) and fills in the struct accordingly.
Anything outside the encodings gets labeled as UNDEFINED.
In `src/disasm.cpp`, I wrote the disasm function, which turns a decoded instruction back into text in objdump's style. I also wrote the byte loads and stores, ldrb and strb, in both the register and immediate forms.
I also wrote my CP1 Thumb program, which is Problem 1 of Homework 3, together with its dump and the original RARS version.

### CP2:
For CP2, I wrote the word loads and stores in `src/execution.cpp`: ldr_lit, ldr_imm, str_imm, ldr_reg, str_reg, ldr_sp and str_sp. 
Moreover, I also wrote the push and pop functions.

### CP3:
For CP3, I finished the remaining loads and stores in `src/execution.cpp`.
I wrote the halfword versions, ldrh and strh, in both the immediate and register forms which follow the same pattern as the byte and word versions, except that they read or write 2 bytes.
I wrote the signed loads, ldrsb and ldrsh, which load a byte or a halfword and then sign extend it to 32 bits.
I also wrote ldm and stm: stm stores the listed registers upwards from the base register and always writes the base back, while ldm loads them and only writes the base back when the base register is not in the list.

### Final:
For the final checkpoint, I wrote the cycle counting extension: the cycle model in `step()` in `src/main.cpp`, and the CYCLES service in `src/execution.cpp`.
I also wrote four test programs in `tests/`: `basel_signed_loads`, `basel_stm_base_in_list`, `basel_ldr_literal_align` and `basel_unaligned_ldrh_reg`.
I also worked on the comparison study with the team, and I am responsible for explaining its method, the results table and the 64-bit sum difference.
My individual reflection is in `reflection_basel.pdf`.

## Hamza (Member B: arithmetic, logic, shifts, flags and branches)

### CP1:
For CP1, I wrote my Thumb program from Homework 3 (ToUpper), in `csce2303-m0-iss-student-cpp/csce2303-m0-iss-student-v1.1/Programs/CP1/Ass3Q5D.s` with its dump, together with its RARS counterpart.

### CP2:
For CP2, I wrote the arithmetic, logic, shift and compare functions in `src/execution.cpp`, with the flag helpers `set_CV_add` and `set_CV_sub`: ADDS, SUBS, ADCS, SBCS, NEGS, CMP, CMN, MULS, the logical operations, LSLS, LSRS, ASRS and RORS, the extends, REV and the sp forms. I also wrote the branches: B, conditional B through `condition_passed`, BL, and BX with the INVSTATE fault.

### CP3:
For CP3, I implemented the remaining functions in `src/execution.cpp`, including ADR for pc-relative address calculations and BLX for register-based branch calls with INVSTATE fault handling.
I also made sure that ADCS and SBCS handle the incoming carry and update the flags correctly, so that edge cases still execute correctly, and I reviewed my previously implemented functions to confirm their behaviour.

### Final:
For the final checkpoint, I wrote the RAND service (0x32) in `svc` in `src/execution.cpp`, which returns the next xorshift32 value in r0, seeded from `--seed` in `src/main.cpp`.
I also wrote the extensions demo program in `csce2303-m0-iss-student-cpp/csce2303-m0-iss-student-v1.1/Programs/extensions demo/demo.s` with its dump, and four test programs in `tests/`: `hamza_adds_carry_overflow`, `hamza_blx_function_pointer`, `hamza_invstate_bx` and `hamza_shift_by_register`. I also worked on the large_c program bonus as well as my individual bonus.
I also worked on the comparison study with the team, and I am responsible for explaining its bubble sort difference (see the team note). My individual reflection is in `reflection_hamza.md`.


## Marwan (Member C: loader, memory, reset, faults, SVC services, trace and command line)

### CP1:
For CP1, I wrote my Thumb program, which is Question 5b of Homework 3 (GCD), in `csce2303-m0-iss-student-cpp/csce2303-m0-iss-student-v1.1/Programs/CP1/Ass3Q5B.s` with its dump.

### CP2:
For CP2, I wrote the simulator's driver in `src/main.cpp`: the fetch loop (`step()`), which fetches, decodes and executes one instruction and moves pc on, together with the shared `next_pc` that branches use.
I also wrote the trace (`--trace`), which records changed registers, memory writes and flags for every instruction, and the command line, with `--disasm`, `--trace`, `--max-instr`, `--seed`, `--cpu` and the exit codes.
In `src/execution.cpp`, I wrote the `svc` function with the CP2 console services: EXIT, PUTCHAR, PUTS, PUTINT, PUTHEX, GETCHAR and GETINT.

### CP3:
For CP3, I added the remaining Core services to `svc` in `src/execution.cpp`: READ, WRITE, INSTRET and DUMP_REGS.
READ and WRITE return -9 for a bad descriptor, and fault with BUS when the buffer is outside mapped memory or a READ would write into ROM. READ's memory writes are left out of the trace. 

### Final:
For the final checkpoint, I wrote three of the debugging aid services in `svc` in `src/execution.cpp`: DUMP_MEM, TRACE_ON and TRACE_OFF.
DUMP_MEM checks every requested byte first and then prints them to stderr in rows of 16, each row starting with its address, while TRACE_ON and TRACE_OFF switch the `tracing` flag that `step()` checks before printing each trace line.
I also wrote four test programs in `tests/`: `marwan_reset_sp_align`, `marwan_fault_bus_write_partial`, `marwan_services_read_write` and `marwan_undefined_svc`. I also worked on the comparison study with the team, and I am responsible for explaining its fibonacci difference (see the team note).
My individual reflection is in `reflection_marwan.md`.







## Comparison study (team)
The comparison study in `comparison/` was done together by all three of us: Basel the method, the results table and the 64-bit sum difference; Hamza the bubble sort difference; and Marwan the Fibonacci difference.
