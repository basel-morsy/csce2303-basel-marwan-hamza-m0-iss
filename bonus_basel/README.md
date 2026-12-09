# Beat GCC: popcount32 (Basel Morsy)

Mine: `popcount_mine.s`. GCC 13.2 -O2: `popcount_gcc.s`. Run with `./iss bonus_basel/mine.dump` and `./iss bonus_basel/gcc.dump`.
It reads INSTRET around each call and subtracts its own 5 instructions.

Executed instructions (GCC vs mine): 0 -> 5 vs 3, 1 -> 11 vs 9, 0x12345678 -> 151 vs 121, 0xAAAAAAAA -> 166 vs 133, 0x80000000 -> 166 vs 133, 0xFFFFFFFF -> 166 vs 133. Both have the same popcount on every input.
Size: GCC 24 bytes, mine 18 bytes.
Trick used: `lsrs` shifts bit 0 into the carry flag, and `adcs` adds it to the count in one instruction.
