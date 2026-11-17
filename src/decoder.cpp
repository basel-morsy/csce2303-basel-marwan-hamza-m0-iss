#include "decoder.hpp"

using namespace std;

Instruction decode(uint16_t hw_hi, uint16_t hw_lo) {
    Instruction instruction{.size = 2, .full = hw_hi};
    
    //opcode 67
    if((hw_hi >> 11) >= 0x1D) {
        instruction.size = 4;
        uint32_t hw = ((uint32_t)hw_hi << 16) | hw_lo;
        instruction.full = hw;
        if ((hw_hi & 0xF800) == 0xF000 && (hw_lo & 0xD000) == 0xD000) {
            instruction.op = Opcode::BL;
            // hi part
            uint16_t immhi= hw_hi & 0x03FF;
            uint8_t sb = (hw_hi >> 10) & 0x0001;

            // lo part
            uint16_t immlo = hw_lo & 0x7FF;
            uint8_t lodiff11 = (hw_lo >> 11) & 0x0001;
            uint8_t lodiff13 = (hw_lo >> 13) & 0x0001;
            // combined
            uint8_t i1 = !(sb ^ lodiff13);
            uint8_t i2 = !(sb ^ lodiff11);
            uint32_t fullimm = sb << 24 | i1 << 23 | i2 << 22 | immhi << 12 | immlo << 1;
            if (sb) fullimm -= 1 << 25;
            instruction.imm = fullimm;
            return instruction;
        } else {
            instruction.op = Opcode::UNDEFINED;
            return instruction;
        }
    }

    // opcodes 8-11
    if ((hw_hi >> 13) == 1) {
        uint8_t diff = ((hw_hi >> 11) & 0b011);
        switch (diff) {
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
        return instruction;
    }

    // opcodes 12-27
    if ((hw_hi & 0xFC00) == 0x4000) {
        uint8_t diff = ((hw_hi >> 6) & 0xF);
        Opcode arrcodes[16] = {Opcode::ANDS, Opcode::EORS, Opcode::LSLS_REG, Opcode::LSRS_REG, 
        Opcode::ASRS_REG, Opcode::ADCS, Opcode::SBCS, Opcode::RORS, Opcode::TST, Opcode::NEGS, 
        Opcode::CMP_REG, Opcode::CMN, Opcode::ORRS, Opcode::MULS, Opcode::BICS, Opcode::MVNS};
        instruction.op = arrcodes[diff];
        instruction.rm = (hw_hi >> 3) & 0x0007;
        instruction.rd = hw_hi & 0x0007;
        instruction.rn = hw_hi & 0x0007;
        instruction.setFlags = true;
        return instruction;
    }    
     
    // opcodes 4-7
    if (((hw_hi >> 11) == 3)) {
        uint8_t diff = ((hw_hi >> 9) & 0b011);
        switch(diff) {
            case 0:
                instruction.op = Opcode::ADDS_REG;
                break;
            case 1:
                instruction.op = Opcode::SUBS_REG;
                break;
            case 2:
                instruction.op = Opcode::ADDS_IMM3;
                break;
            case 3:
                instruction.op = Opcode::SUBS_IMM3;
                break;
        }
        uint8_t I = (hw_hi >> 10) & 0x0001;
        instruction.rd = hw_hi & 0x0007;
        instruction.rn = (hw_hi >> 3) & 0x0007;
        instruction.rm = !I ? ((hw_hi >> 6) & 0x0007) : 0; 
        instruction.imm = I ? ((hw_hi >> 6) & 0x0007) : 0; 
        instruction.setFlags = true;
        return instruction;
    }

    // opcodes 1-3
    if ((hw_hi >> 13) == 0) {
        uint8_t diff = ((hw_hi >> 11) & 0b011);
        switch(diff) {
            case 0:
                instruction.op = Opcode::LSLS_IMM;
                break;
            case 1:
                instruction.op = Opcode::LSRS_IMM;
                break;
            case 2:
                instruction.op = Opcode::ASRS_IMM;
                break;
    }

    instruction.imm = (hw_hi >> 6) & 0x001F;
    if (instruction.imm == 0 && (instruction.op == Opcode::LSRS_IMM || instruction.op == Opcode::ASRS_IMM)) 
        instruction.imm = 32;
    instruction.rm = (hw_hi >> 3) & 0x0007;
    instruction.rd = hw_hi & 0x0007;
    instruction.setFlags = true;
    return instruction;
    }
    
    // opcodes 28-32
    if ((hw_hi & 0xFC00) == 0x4400) {
        uint8_t diff = ((hw_hi >> 8) & 0x0003);
        uint8_t D = (hw_hi >> 7) & 1;
        switch(diff) {
            case 0:
                instruction.op = Opcode::ADD_HI;
                instruction.rn = (D << 3) | (hw_hi & 0x0007);
                instruction.rd = (D << 3) | (hw_hi & 0x0007);
                break;
            case 1:
                instruction.op = Opcode::CMP_HI;
                instruction.rn = (D << 3) | (hw_hi & 0x0007);
                instruction.rd = (D << 3) | (hw_hi & 0x0007);
                instruction.setFlags = true;
                break;
            case 2:
                instruction.op = Opcode::MOV_HI;
                instruction.rn = (D << 3) | (hw_hi & 0x0007);
                instruction.rd = (D << 3) | (hw_hi & 0x0007);
                break;
            case 3:
                D ? instruction.op = Opcode::BLX : instruction.op = Opcode::BX;
                break;
        }
        instruction.rm = (hw_hi >> 3) & 0x000F;
        return instruction;
    }

    // opcode 33
    if ((hw_hi & 0xF800) == 0x4800) {
        instruction.op = Opcode::LDR_LIT;
        instruction.imm = (hw_hi & 0x00FF) * 4;
        instruction.rd = ((hw_hi >> 8) & 0x0007);
        return instruction;
    }

    //opcodes 34 - 41
    if ((hw_hi & 0xF000) == 0x5000) {
        Opcode arrcodes[8] = {Opcode::STR_REG, Opcode::STRH_REG, Opcode::STRB_REG, 
        Opcode::LDRSB_REG, Opcode::LDR_REG, Opcode::LDRH_REG, Opcode::LDRB_REG, Opcode::LDRSH_REG};
        uint8_t diff = ((hw_hi >> 9) & 0x0007);
        instruction.op = arrcodes[diff];
        instruction.rd = hw_hi & 0x0007;
        instruction.rn = (hw_hi >> 3) & 0x0007;
        instruction.rm = (hw_hi >> 6) & 0x0007;
        return instruction;
    }

    // opcodes 42 - 45
    if ((hw_hi & 0xE000) == 0x6000) {
        Opcode arrcodes[4] = {Opcode::STR_IMM, Opcode::LDR_IMM, Opcode::STRB_IMM, Opcode::LDRB_IMM};
        uint8_t diff = ((hw_hi >> 11) & 0x0003);
        instruction.op = arrcodes[diff];
        instruction.rd = hw_hi & 0x0007;
        instruction.rn = (hw_hi >> 3) & 0x0007;
        (diff < 2) ? instruction.imm = ((hw_hi >> 6) & 0x001F) * 4 : instruction.imm = ((hw_hi >> 6) & 0x001F);
        return instruction;
    }

    // opcodes 46, 47
    if ((hw_hi & 0xF000) == 0x8000) {
        uint8_t diff = ((hw_hi >> 11) & 0x0001);
        diff ? instruction.op = Opcode::LDRH_IMM : instruction.op = Opcode::STRH_IMM;
        instruction.rd = hw_hi & 0x0007;
        instruction.rn = (hw_hi >> 3) & 0x0007;
        instruction.imm = ((hw_hi >> 6) & 0x001F) * 2;
        return instruction;
    }

    // opcodes 48, 49
    if ((hw_hi & 0xF000) == 0x9000) {
        uint8_t diff = ((hw_hi >> 11) & 0x0001);
        diff ? instruction.op = Opcode::LDR_SP : instruction.op = Opcode::STR_SP;
        instruction.imm = ((hw_hi & 0x00FF) * 4);
        instruction.rd = (hw_hi >> 8) & 0x0007;
        return instruction;
    }

    // opcodes 50, 51
    if ((hw_hi & 0xF800) == 0xA000 || (hw_hi & 0xF800) == 0xA800) {
        uint16_t diff = ((hw_hi & 0xF800));
        diff == 0xA000 ? instruction.op = Opcode::ADR : instruction.op = Opcode::ADD_RD_SP;
        instruction.imm = ((hw_hi & 0x00FF) * 4);
        instruction.rd = (hw_hi >> 8) & 0x0007;
        return instruction;
    }

    // opcodes 52 - 61
    if ((hw_hi & 0xF000) == 0xB000) {
        if((hw_hi & 0xFF00) == 0xB000) {
            uint8_t diff = (hw_hi >> 7) & 0x0001;
            diff ? instruction.op = Opcode::SUB_SP_IMM : instruction.op = Opcode::ADD_SP_IMM;
            instruction.imm = (hw_hi & 0x007F) * 4; 
            return instruction;
        }
        else if((hw_hi & 0xFF00) == 0xB200) {
            Opcode arrcodes[4] = {Opcode::SXTH, Opcode::SXTB, Opcode::UXTH, Opcode::UXTB};
            uint8_t diff = (hw_hi >> 6) & 0x0003;
            instruction.op = arrcodes[diff];
            instruction.rd = hw_hi & 0x0007;
            instruction.rm = (hw_hi >> 3) & 0x0007;
            return instruction;
        }
        else if((hw_hi & 0xFE00) == 0xB400) {
            instruction.op = Opcode::PUSH;
            uint8_t diff = (hw_hi >> 8) & 0x0001;
            diff ? instruction.regList = (hw_hi & 0x00FF) | (1 << 14) : instruction.regList = hw_hi & 0x00FF;
            return instruction;
        }
        else if((hw_hi & 0xFE00) == 0xBC00) {
            instruction.op = Opcode::POP;
            uint8_t diff = (hw_hi >> 8) & 0x0001;
            diff ? instruction.regList = (hw_hi & 0x00FF) | (1 << 15): instruction.regList = hw_hi & 0x00FF;
            return instruction;
        }
        else if((hw_hi & 0xFFC0) == 0xBA00) {
            instruction.op = Opcode::REV;
            instruction.rd = hw_hi & 0x0007;
            instruction.rm = (hw_hi >> 3) & 0x0007;
            return instruction;
        }
        else if(hw_hi == 0xBF00) {
            instruction.op = Opcode::NOP;
            return instruction;
        }
        else {
            instruction.op = Opcode::UNDEFINED;     // i know it's useless, but just to know it's undefined
            return instruction;
        }
}
    // opcodes 62 - 63
    if ((hw_hi & 0xF000) == 0xC000) {
        uint8_t diff = ((hw_hi >> 11) & 0x0001);
        diff ? instruction.op = Opcode::LDM : instruction.op = Opcode::STM;
        instruction.regList = (hw_hi & 0x00FF);
        instruction.rn = (hw_hi >> 8) & 0x0007;
        return instruction;
    }

    // opcode 65
    if ((hw_hi & 0xFF00) == 0xDF00) {
        instruction.op = Opcode::SVC;
        instruction.imm = (hw_hi & 0x00FF);
        return instruction;
    }
    if ((hw_hi & 0xFF00) == 0xDE00) {
        instruction.op = Opcode::UNDEFINED;
        return instruction;
    }
    //opcode 
    if ((hw_hi & 0xF800) == 0xE000) {
        uint8_t sb = (hw_hi >> 10) & 0x0001;
        instruction.op = Opcode::B;
        instruction.imm = sb ? ((hw_hi & 0x07FF) - 0x0800) * 2 : (hw_hi & 0x07FF) * 2;
        return instruction;
    }

    // opcode 
    if ((hw_hi & 0xF000) == 0xD000) {
        uint8_t sb = (hw_hi >> 7) & 0x0001;
        instruction.op = Opcode::B_COND;
        instruction.imm = sb ? ((hw_hi & 0x00FF) - 0x0100) * 2 : (hw_hi & 0x00FF) * 2;
        instruction.cond = ((hw_hi >> 8) & 0x000F);
        return instruction;
    }
    return instruction;
}

string disasm(Instruction instruction, uint32_t addr) {
    string s;
    
    return s;
}