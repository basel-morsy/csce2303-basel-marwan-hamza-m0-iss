#include "decoder.hpp"
#include <sstream>
using namespace std;

string reg[16] = {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc"};

string toHex(uint32_t n) {
    stringstream ss;
    ss << hex << n;
    return ss.str();
}

// for PUSH, POP, LDM, and STM
string regList(uint16_t mask) {
    string regs = "{";
    bool first = true;
    for (uint8_t i = 0; i < 16; i++) {
        if (mask & (1 << i)) {
            if (first) {
                regs += reg[i];
                first = false;
            } else {
                regs += ", " + reg[i];
            }
        }
    }
    regs += "}";
    return regs;
}

string names[68] = {"undefined", "lsls", "lsrs", "asrs", "adds", "subs", 
"adds", "subs", "movs", "cmp", "adds", "subs", "ands", "eors", 
"lsls", "lsrs", "asrs", "adcs", "sbcs", "rors", "tst", "negs", "cmp", "cmn", 
"orrs", "muls", "bics", "mvns", "add", "cmp", "mov", "bx", "blx", "ldr", "str", 
"strh", "strb", "ldrsb", "ldr", "ldrh", "ldrb", "ldrsh", "str", 
"ldr", "strb", "ldrb", "strh", "ldrh", "str", "ldr", "add", "add", 
"add", "sub", "sxth", "sxtb", "uxth", "uxtb", "push", "pop", "rev", "nop", "stmia", 
"ldmia", "b", "svc", "b", "bl"};

string cond_names[14] = {"eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le"};

string disasm(Instruction instruction, uint32_t addr) {
    string name = names[(int)instruction.op];

    switch (instruction.op) {
        case Opcode::ANDS:
        case Opcode::EORS:
        case Opcode::LSLS_REG:
        case Opcode::LSRS_REG:
        case Opcode::ASRS_REG:
        case Opcode::ADCS:
        case Opcode::SBCS:
        case Opcode::RORS:
        case Opcode::TST:
        case Opcode::NEGS:
        case Opcode::CMP_REG:
        case Opcode::CMN:
        case Opcode::ORRS:
        case Opcode::MULS:
        case Opcode::BICS:
        case Opcode::MVNS:
        case Opcode::SXTH:
        case Opcode::SXTB:
        case Opcode::UXTH:
        case Opcode::UXTB:
        case Opcode::REV:
        case Opcode::ADD_HI:
        case Opcode::MOV_HI:
            if (instruction.op == Opcode::MOV_HI && instruction.rd == 8 && instruction.rm == 8) {
                return "nop";
            }
            return name + " " + reg[instruction.rd] + ", " + reg[instruction.rm];

        case Opcode::CMP_HI:
            return name + " " + reg[instruction.rn] + ", " + reg[instruction.rm];

        case Opcode::ADDS_REG:
        case Opcode::SUBS_REG:
            return name + " " + reg[instruction.rd] + ", " + reg[instruction.rn] + ", " + reg[instruction.rm];

        case Opcode::ADDS_IMM3:
        case Opcode::SUBS_IMM3:
            return name + " " + reg[instruction.rd] + ", " + reg[instruction.rn] + ", #" + to_string(instruction.imm);

        case Opcode::LSLS_IMM:
        case Opcode::LSRS_IMM:
        case Opcode::ASRS_IMM:
            if (instruction.op == Opcode::LSLS_IMM && instruction.imm == 0) {
                return "movs " + reg[instruction.rd] + ", " + reg[instruction.rm];
            }
            return name + " " + reg[instruction.rd] + ", " + reg[instruction.rm] + ", #" + to_string(instruction.imm);

        case Opcode::MOVS_IMM:
        case Opcode::ADDS_IMM8:
        case Opcode::SUBS_IMM8:
            return name + " " + reg[instruction.rd] + ", #" + to_string(instruction.imm);

        case Opcode::CMP_IMM:
            return name + " " + reg[instruction.rn] + ", #" + to_string(instruction.imm);

        case Opcode::LDR_IMM:
        case Opcode::STR_IMM:
        case Opcode::LDRB_IMM:
        case Opcode::STRB_IMM:
        case Opcode::LDRH_IMM:
        case Opcode::STRH_IMM:
            return name + " " + reg[instruction.rd] + ", [" + reg[instruction.rn] + ", #" + to_string(instruction.imm) + "]";

        case Opcode::STR_REG:
        case Opcode::STRH_REG:
        case Opcode::STRB_REG:
        case Opcode::LDRSB_REG:
        case Opcode::LDR_REG:
        case Opcode::LDRH_REG:
        case Opcode::LDRB_REG:
        case Opcode::LDRSH_REG:
            return name + " " + reg[instruction.rd] + ", [" + reg[instruction.rn] + ", " + reg[instruction.rm] + "]";

        case Opcode::LDR_SP:
        case Opcode::STR_SP:
            return name + " " + reg[instruction.rd] + ", [sp, #" + to_string(instruction.imm) + "]";

        case Opcode::LDR_LIT:
            return name + " " + reg[instruction.rd] + ", [pc, #" + to_string(instruction.imm) + "]";

        case Opcode::ADR:
            return name + " " + reg[instruction.rd] + ", pc, #" + to_string(instruction.imm);

        case Opcode::ADD_RD_SP:
            return name + " " + reg[instruction.rd] + ", sp, #" + to_string(instruction.imm);

        case Opcode::ADD_SP_IMM:
        case Opcode::SUB_SP_IMM:
            return name + " sp, #" + to_string(instruction.imm);

        case Opcode::PUSH:
        case Opcode::POP:
            return name + " " + regList(instruction.regList);

        case Opcode::STM:
        case Opcode::LDM: {
            string e = "!";
            if (instruction.op == Opcode::LDM && (instruction.regList & (1 << instruction.rn))) {
                e = "";
            }
            return name + " " + reg[instruction.rn] + e + ", " + regList(instruction.regList);
        }

        case Opcode::B:
        case Opcode::BL:
            return name + " " + toHex(addr + 4 + instruction.imm);

        case Opcode::B_COND:
            return "b" + cond_names[instruction.cond] + " " + toHex(addr + 4 + instruction.imm);

        case Opcode::BX:
        case Opcode::BLX:
            return name + " " + reg[instruction.rm];

        case Opcode::SVC:
            return name + " " + to_string(instruction.imm);

        case Opcode::NOP:
            return name;

        case Opcode::UNDEFINED:
        default:
            return name;
    }
}
