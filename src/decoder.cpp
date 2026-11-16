#include <cstdint>
#include <string>

using namespace std;


/* 
opcode ENUMS are divided this way according
to how each instruction's 16 bits are divided
*/

enum class Opcode {
    UNDEFINED,                                      // opcode 0
    LSLS_IMM, LSRS_IMM, ASRS_IMM,                   // opcodes 1-3; shifting by imm
    ADDS_REG, SUBS_REG, ADDS_IMM3, SUBS_IMM3,       // opcodes 4-7; 3 regs, imm3
    MOVS_IMM, CMP_IMM, ADDS_IMM8, SUBS_IMM8,        // opcodes 8-11; imm8
    ANDS, EORS, LSLS_REG, LSRS_REG, ASRS_REG,       // opcodes 12 - 27; data processing
    ADCS, SBCS, RORS, TST, NEGS, CMP_REG, CMN, 
    ORRS,MULS, BICS, MVNS,                               
    ADD_HI, CMP_HI, MOV_HI, BX, BLX,                // opcodes 28 - 32; high regs + BX/BLX
    LDR_LIT,                                        // opcode 33; literal load
    STR_REG, STRH_REG, STRB_REG, LDRSB_REG,         // opcodes 34 - 41; reg + reg
    LDR_REG,LDRH_REG, LDRB_REG, LDRSH_REG,
    STR_IMM, LDR_IMM, STRB_IMM, LDRB_IMM,           // opcodes 42 - 47; reg + imm
    STRH_IMM, LDRH_IMM,
    STR_SP, LDR_SP,                                 // opcodes 48, 49; sp + imm
    ADR, ADD_RD_SP,                                 // opcodes 50, 51; address add
    ADD_SP_IMM, SUB_SP_IMM, SXTH, SXTB, UXTH,       // opcodes 52-61; miscellaneous
    UXTB, PUSH, POP, REV, NOP,                       
    STM, LDM,                                       // opcodes 62,63; multiple
    B_COND, SVC, B, BL                              // opcodes 64-67; branches and SVC
};

struct Instruction {
    Opcode op = Opcode::UNDEFINED;      // instruction
    uint8_t rd = 0, rn = 0, rm = 0;     // destination, first source, second source
    int32_t imm = 0;                    
    uint8_t size = 0;                   // instruction length in bytes (2 normal, 4 for BL)
    uint8_t cond = 0;                   // only for B_COND (beq -> 0, bne -> 1)
    uint16_t regList = 0;               // only for PUSH, POP, LDM, STM (1 bit per reg)
    bool setFlags = false;              // does instruction update flags
    uint32_t full = 0;                  // for disasm
};

Instruction decode(uint16_t hw_hi, uint16_t hw_lo) {
    uint32_t hw = ((uint32_t)hw_hi << 16) | hw_lo;
    Instruction instruction{.size = 2, .full = hw_hi};
    
    if ((hw_hi >> 13) == 1) {
        uint8_t diff = ((hw_hi >> 11) & 0b011);
        switch (diff)
        {
        case 0:
            instruction.op = Opcode::MOVS_IMM;
            break;
        case 1:
            instruction.op = Opcode::CMP_IMM;
            break;
        case 2:
            instruction.op = Opcode::ADDS_IMM8;
            break;
        case 3:
            instruction.op = Opcode::SUBS_IMM8;
            break;
        }
        instruction.imm = (hw_hi & 0x00FF);
        instruction.rd = (hw_hi >> 8) & 0x7;
        instruction.rn = (hw_hi >> 8) & 0x7;
        instruction.setFlags = true;

    }

        
     

    return instruction;
}

string disasm(Instruction instruction, uint32_t addr) {
    string s;


    return s;
}