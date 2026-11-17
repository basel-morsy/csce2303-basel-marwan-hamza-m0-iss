## Basel Morsy (Member A: decoder, disassembler, loads, stores, PUSH and POP)

### CP1: 
For CP1, I wrote the decoder and disassembler.
In `src/decoder.cpp`, I defined the `Opcode` enum, which consists of one value for each of the 67 encodings + UNDEFINED. 
I also defined the `Instruction` struct that the rest of the team builds on.
As for the decode function, it takes the instruction's halfword (and the next one for BL) and fills in the struct accordingly.
Anything outside the encodings gets labeled as UNDEFINED.
In `src/disasm.cpp`, I wrote the disasm function, which turns a decoded instruction back into text in objdump's style.
I also wrote my CP1 Thumb program, which is Question 5e of Homework 3.

### CP2:
For CP2, I wrote the word loads and stores in `src/execution.cpp`: ldr_lit, ldr_imm, str_imm, ldr_reg, str_reg, ldr_sp and str_sp. 
Moreover, I also wrote the push and pop functions.

## Hamza (Member B: arithmetic, logic, shifts, flags and branches)

### CP1:

### CP2:


## Marwan (Member C: loader, memory, reset, faults, SVC services, trace and command line)

### CP1:
For CP1, I wrote my Thumb program, which is Question 5b of Homework 3 (GCD), in `csce2303-m0-iss-student-cpp/csce2303-m0-iss-student-v1.1/Programs/CP1/Ass3Q5B.s` with its dump.

### CP2:
For CP2, I wrote the simulator's driver in `src/main.cpp`: the fetch loop (`step()`), which fetches, decodes and executes one instruction and moves pc on, together with the shared `next_pc` that branches use.
I also wrote the trace (`--trace`), which records changed registers, memory writes and flags for every instruction, and the command line, with `--disasm`, `--trace`, `--max-instr`, `--seed`, `--cpu` and the exit codes.
In `src/execution.cpp`, I wrote the `svc` function with the CP2 console services: EXIT, PUTCHAR, PUTS, PUTINT, PUTHEX, GETCHAR and GETINT.
