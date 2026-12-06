#include "decoder.hpp"

extern uint32_t r[16];

extern int N, Z, C, V;  // including the flags and registers from main to be able to update them

void set_nz(uint32_t x);

uint32_t read_mem(uint32_t addr, int size);
void write_mem(uint32_t addr, uint32_t v, int size);
void fault(const char *kind);

// defined in main.cpp, declared here because this file is included first
extern uint32_t next_pc;
extern bool exit_requested;
extern int exit_status;
extern uint64_t instret;    // instructions retired before this one
extern int n_writes;        // memory writes recorded for this trace line
extern uint64_t totalCycles; 
extern bool tracing;        // false while TRACE_OFF is in effect
extern uint32_t rand_state;


void set_CV_add(uint32_t a,uint32_t b,uint32_t result) {
    C=(uint64_t)a+b>0xFFFFFFFF;
    V=(~(a^b)&(a^result))>>31;  //check if the sign bit changed, and if the two operands had the same sign.
}

void set_CV_sub(uint32_t a,uint32_t b,uint32_t result) {
    C=(a>=b);       //due to two's compliment addition.
    V=((a^b)&(a^result))>>31;
}

//Member B
void lsls_imm(Instruction instruction) {
    uint32_t value=r[instruction.rm];
    unsigned amount=instruction.imm;

    if(amount!=0) {
        C=(value>>(32-amount))&1;
        value=value<<amount;
    }

    r[instruction.rd]=value;
    set_nz(value);
}
//Member B
void lsrs_imm(Instruction instruction) {
    uint32_t value=r[instruction.rm];
    unsigned amount=instruction.imm;

    if(amount==0) {
        amount=32;
    }

    C=(value>>(amount-1))&1;

    if(amount==32) {
        value=0;
    }
    else {
        value=value>>amount;
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void asrs_imm(Instruction instruction) {
    uint32_t value=r[instruction.rm];
    unsigned amount=instruction.imm;

    if(amount==0) {
        amount=32;
    }

    C=(value>>(amount-1))&1;        //set the carry flag to the last bit shifted out

    if(amount==32) {
        if(value&0x80000000u) {
            value=0xFFFFFFFFu;
        }
        else {
            value=0;
        }
    }
    else {
        uint32_t result=value>>amount;

        if(value&0x80000000u) {
            result=result|(0xFFFFFFFFu<<(32-amount));
        }

        value=result;
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void adds_reg(Instruction instruction) {
    uint32_t a=r[instruction.rn];
    uint32_t b=r[instruction.rm];

    r[instruction.rd]=a+b;

    set_nz(r[instruction.rd]);
    set_CV_add(a,b,r[instruction.rd]);
}

//Member B
void subs_reg(Instruction instruction) {
    uint32_t a=r[instruction.rn];
    uint32_t b=r[instruction.rm];

    r[instruction.rd]=a-b;

    set_nz(r[instruction.rd]);
    set_CV_sub(a,b,r[instruction.rd]);
}

//Member B
void adds_imm3(Instruction instruction) {   //uses rn and rd
    uint32_t a=r[instruction.rn];
    uint32_t b=(uint32_t)instruction.imm;

    r[instruction.rd]=a+b;

    set_nz(r[instruction.rd]);
    set_CV_add(a,b,r[instruction.rd]);
}

//Member B
void subs_imm3(Instruction instruction) {
    uint32_t a=r[instruction.rn];
    uint32_t b=(uint32_t)instruction.imm;

    r[instruction.rd]=a-b;

    set_nz(r[instruction.rd]);
    set_CV_sub(a,b,r[instruction.rd]);
}

//Member B
void movs_imm(Instruction instruction) {
    r[instruction.rd]=(uint32_t)instruction.imm;
    set_nz(r[instruction.rd]);
}

//Member B
void cmp_imm(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=(uint32_t)instruction.imm;
    uint32_t result=a-b;

    set_nz(result);
    set_CV_sub(a,b,result);
}

//Member B
void adds_imm8(Instruction instruction) {           //can only use rd, rn is the same as rd
    uint32_t a=r[instruction.rd];
    uint32_t b=(uint32_t)instruction.imm;

    r[instruction.rd]=a+b;

    set_nz(r[instruction.rd]);
    set_CV_add(a,b,r[instruction.rd]);
}

//Member B
void subs_imm8(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=(uint32_t)instruction.imm;

    r[instruction.rd]=a-b;

    set_nz(r[instruction.rd]);
    set_CV_sub(a,b,r[instruction.rd]);
}

//Member B
void ands(Instruction instruction) {
    r[instruction.rd]=r[instruction.rd]&r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
void eors(Instruction instruction) {
    r[instruction.rd]=r[instruction.rd]^r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
void lsls_reg(Instruction instruction) {
    uint32_t value=r[instruction.rd];
    unsigned amount=r[instruction.rm]&0xFF;

    if(amount!=0) {
        if(amount<32) {
            C=(value>>(32-amount))&1;
            value=value<<amount;
        }
        else if(amount==32) {
            C=value&1;
            value=0;
        }
        else {
            C=0;
            value=0;
        }
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void lsrs_reg(Instruction instruction) {
    uint32_t value=r[instruction.rd];
    unsigned amount=r[instruction.rm]&0xFF;

    if(amount!=0) {
        if(amount<32) {
            C=(value>>(amount-1))&1;
            value=value>>amount;
        }
        else if(amount==32) {
            C=(value>>31)&1;
            value=0;
        }
        else {
            C=0;
            value=0;
        }
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void asrs_reg(Instruction instruction) {
    uint32_t value=r[instruction.rd];
    unsigned amount=r[instruction.rm]&0xFF;

    if(amount!=0) {
        if(amount<32) {
            C=(value>>(amount-1))&1;
        }
        else {
            C=(value>>31)&1;
        }

        if(amount>=32) {
            if(value&0x80000000u) {
                value=0xFFFFFFFFu;
            }
            else {
                value=0;
            }
        }
        else {
            uint32_t result=value>>amount;

            if(value&0x80000000u) {
                result=result|(0xFFFFFFFFu<<(32-amount));
            }

            value=result;
        }
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void adcs(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=r[instruction.rm];
    uint32_t carry_in=C;

    uint64_t result=(uint64_t)a+b+carry_in;

    r[instruction.rd]=(uint32_t)result;

    set_nz(r[instruction.rd]);
    C=(result>>32)&1;

    int64_t signed_result=(int64_t)(int32_t)a+(int64_t)(int32_t)b+carry_in;
    V=(signed_result>INT32_MAX||signed_result<INT32_MIN);
}
//Member B
void sbcs(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=r[instruction.rm];
    uint32_t borrow_in=1-C;

    uint64_t subtrahend=(uint64_t)b+borrow_in;

    r[instruction.rd]=(uint32_t)((uint64_t)a-subtrahend);

    set_nz(r[instruction.rd]);
    C=((uint64_t)a>=subtrahend);

    int64_t signed_result=(int64_t)(int32_t)a-(int64_t)(int32_t)b-borrow_in;
    V=(signed_result>INT32_MAX||signed_result<INT32_MIN);
}

//Member B
void rors(Instruction instruction) {        //rotate right
    uint32_t value=r[instruction.rd];
    unsigned amount=r[instruction.rm]&0xFF; //only the bottom 8 bits are used

    if(amount!=0) {
        amount=amount%32;   //restrict the amount to 0-31

        if(amount!=0) {
            value=(value>>amount)|(value<<(32-amount));
        }

        C=(value>>31)&1;    //set the carry flag to the last bit rotated out of the value
    }

    r[instruction.rd]=value;
    set_nz(value);
}

//Member B
void tst(Instruction instruction) {         
    uint32_t result=r[instruction.rd]&r[instruction.rm];
    set_nz(result);
}

//Member B
void negs(Instruction instruction) {        //negates the value in rm and stores it in rd
    uint32_t a=r[instruction.rm];
    uint32_t result=0-a;

    r[instruction.rd]=result;

    set_nz(result);
    C=(a==0);
    V=(a==0x80000000u);
}

//Member B
void cmp_reg(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=r[instruction.rm];
    uint32_t result=a-b;

    set_nz(result);
    set_CV_sub(a,b,result);
}

//Member B
void cmn(Instruction instruction) {
    uint32_t a=r[instruction.rd];
    uint32_t b=r[instruction.rm];
    uint32_t result=a+b;

    set_nz(result);
    set_CV_add(a,b,result);
}

//Member B
void orrs(Instruction instruction) {
    r[instruction.rd]=r[instruction.rd]|r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
void muls(Instruction instruction) {
    r[instruction.rd]=r[instruction.rd]*r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
void bics(Instruction instruction) {        //clears bits in rd that are set in rm
    r[instruction.rd]=r[instruction.rd]&~r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
void mvns(Instruction instruction) {
    r[instruction.rd]=~r[instruction.rm];
    set_nz(r[instruction.rd]);
}

//Member B
uint32_t read_reg(uint8_t n) { 
    if(n==15) {
        return r[15]+4;
    }
    return r[n];
}

//Member B
void write_reg_hi(uint8_t n,uint32_t value) {
    if(n==15) {
        next_pc=value&~1u;  //for data allignment to be a multiple of 2
    }
    else if(n==13) {
        r[13]=value&~3u;    //to allign the stack pointer to a multiple of 4
    }
    else {
        r[n]=value;
    }
}

//Member B
void add_hi(Instruction instruction) {
    uint32_t result=read_reg(instruction.rd)+read_reg(instruction.rm);
    write_reg_hi(instruction.rd,result);
}

//Member B
void cmp_hi(Instruction instruction) {  //compare high registers
    uint32_t a=read_reg(instruction.rd);
    uint32_t b=read_reg(instruction.rm);
    uint32_t result=a-b;

    set_nz(result);
    set_CV_sub(a,b,result);
}
//Member B
void mov_hi(Instruction instruction) {  //encoding supports high registers,r8–r15
    write_reg_hi(instruction.rd,read_reg(instruction.rm));
}

//Member B
void bx(Instruction instruction) {
    uint32_t target=read_reg(instruction.rm);

    if((target&1)==0) {     //check state, arm or thumb 
        fault("INVSTATE");
    }

    next_pc=target&~1u;
}

//Member B
void blx(Instruction instruction) {
    uint32_t target = read_reg(instruction.rm);
    if ((target & 1) == 0) {
        fault("INVSTATE");
        return;
    }
    r[14] = (r[15] + 2) | 1;
    next_pc = target & ~1u;
}

//Member A
void ldr_lit(Instruction instruction) {
    uint32_t addr = ((r[15] + 4) & ~3u) + instruction.imm;  // pc + 4 rounded down to a multiple of 4
    r[instruction.rd] = read_mem(addr, 4);
}

//Member A
void str_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    write_mem(addr, r[instruction.rd], 4);
}

//Member A
void strh_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    write_mem(addr, r[instruction.rd] & 0xFFFF, 2);
}

//Member A
void strb_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    write_mem(addr, r[instruction.rd] & 0xFF, 1);
}

//Member A
void ldrsb_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    uint32_t byte = read_mem(addr, 1);
    r[instruction.rd]=(uint32_t)(int32_t)(int8_t)byte;
}

// Member A
void ldr_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    r[instruction.rd] = read_mem(addr, 4);
}

// Member A
void ldrh_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    r[instruction.rd] = read_mem(addr, 2);
}

// Member A
void ldrb_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    r[instruction.rd] = read_mem(addr, 1);
}

// Member A
void ldrsh_reg(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + r[instruction.rm];
    uint32_t halfword = read_mem(addr, 2);
    r[instruction.rd]=(uint32_t)(int32_t)(int16_t)halfword;
}

// Member A
void str_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    write_mem(addr, r[instruction.rd], 4);
}

// Member A
void ldr_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    r[instruction.rd] = read_mem(addr, 4);
}

// Member A
void strb_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    write_mem(addr, r[instruction.rd] & 0xFF, 1);
}

// Member A
void ldrb_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    r[instruction.rd] = read_mem(addr, 1);
}

// Member A
void strh_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    write_mem(addr, r[instruction.rd] & 0xFFFF, 2);
}

// Member A
void ldrh_imm(Instruction instruction) {
    uint32_t addr = r[instruction.rn] + instruction.imm;
    r[instruction.rd] = read_mem(addr, 2);
}

// Member A
void str_sp(Instruction instruction) {
    uint32_t addr = r[13] + instruction.imm;
    write_mem(addr, r[instruction.rd], 4);
}

// Member A
void ldr_sp(Instruction instruction) {
    uint32_t addr = r[13] + instruction.imm;
    r[instruction.rd] = read_mem(addr, 4);
}

//Member B
void adr(Instruction instruction) {         //Calculate the address of a label and store it in a register.
    uint32_t addr=((r[15]+4)&~3u)+instruction.imm;
    r[instruction.rd]=addr;
}

//Member B
void add_rd_sp(Instruction instruction) {
    r[instruction.rd]=r[13]+(uint32_t)instruction.imm;
}

//Member B
void add_sp_imm(Instruction instruction) {
    r[13]+=(uint32_t)instruction.imm;
}

//Member B
void sub_sp_imm(Instruction instruction) {
    r[13]-=(uint32_t)instruction.imm;
}
//Member B
void sxth(Instruction instruction) {    //sign bit extention
    r[instruction.rd]=(uint32_t)(int32_t)(int16_t)(r[instruction.rm]&0xFFFF);
}

//Member B
void sxtb(Instruction instruction) {
    r[instruction.rd]=(uint32_t)(int32_t)(int8_t)(r[instruction.rm]&0xFF);
}

//Member B
void uxth(Instruction instruction) {  //zero extention
    r[instruction.rd]=r[instruction.rm]&0xFFFF;
}

//Member B
void uxtb(Instruction instruction) {
    r[instruction.rd]=r[instruction.rm]&0xFF;
}

//Member A
void push(Instruction instruction) {
    uint8_t count = 0;
    uint16_t n = instruction.regList;
    for (uint8_t i = 0; i < 16; i++) {
        if ((n >> i) & 0x0001) {
            count++; 
        } 
    }
    uint32_t addr = r[13] - (4 * count);
    r[13] = r[13] - (4 * count);
    for (uint8_t i = 0; i < 16; i++) {
        if ((n >> i) & 0x0001) {
            write_mem(addr, r[i], 4);
            addr += 4; 
        } 
    }
}

// Member A
void pop(Instruction instruction) {
    uint8_t count = 0;
    uint32_t value;
    uint16_t n = instruction.regList;
    for (uint8_t i = 0; i < 16; i++) {
        if ((n >> i) & 0x0001) {
            count++; 
        } 
    }
    uint32_t addr = r[13];
    for (uint8_t i = 0; i < 8; i++) {
        if ((n >> i) & 0x0001) {
            r[i] = read_mem(addr, 4);
            addr +=4;
        } 
    }
    if ((n >> 15) & 0x0001) {
        value = read_mem(addr, 4);
        if ((value & 0x0001) == 0) fault("INVSTATE");
        next_pc = value & ~1u;      // to clear last bit making it alighned
    }
    r[13] = r[13] + 4 * count;
}

// Member B
void rev(Instruction instruction) {     //reverse byte order.
    uint32_t value=r[instruction.rm];

    r[instruction.rd]=
        ((value&0x000000FFu)<<24)|
        ((value&0x0000FF00u)<<8)|
        ((value&0x00FF0000u)>>8)|
        ((value&0xFF000000u)>>24);
}

// Member A
void nop(Instruction instruction) {

}

// Member A
void stm(Instruction instruction) {
    uint8_t count = 0;
    uint16_t n = instruction.regList;
    for (uint8_t i = 0; i < 16; i++) {
        if ((n >> i) & 0x0001) {
            count++; 
        } 
    }
    uint32_t addr = r[instruction.rn];
    for (uint8_t i = 0; i < 16; i++) {
        if ((n >> i) & 0x0001) {
            write_mem(addr, r[i], 4);
            addr += 4; 
        } 
    }
    r[instruction.rn] = r[instruction.rn] + (4 * count);
}

// Member A
void ldm(Instruction instruction) {
    uint16_t n = instruction.regList;

    uint32_t addr = r[instruction.rn];
    for (uint8_t i = 0; i < 8; i++) {
        if ((n >> i) & 0x0001) {
            r[i] = read_mem(addr, 4);
            addr +=4;
        } 
    }
    if (((n >> instruction.rn) & 1) == 0)
        r[instruction.rn] = addr;
}

//Member B
bool condition_passed(uint8_t cond) {
    switch(cond) {
        case 0x0: return Z;          // BEQ - Branch if Equal
        case 0x1: return !Z;         // BNE - Branch if Not Equal
        case 0x2: return C;          // BCS/BHS - Branch if Carry Set / Higher or Same
        case 0x3: return !C;         // BCC/BLO - Branch if Carry Clear / Lower
        case 0x4: return N;          // BMI - Branch if Minus (Negative)
        case 0x5: return !N;         // BPL - Branch if Plus (Non-negative)
        case 0x6: return V;          // BVS - Branch if Overflow Set
        case 0x7: return !V;         // BVC - Branch if Overflow Clear
        case 0x8: return C&&!Z;      // BHI - Branch if Higher (Unsigned)
        case 0x9: return !C||Z;      // BLS - Branch if Lower or Same (Unsigned)
        case 0xA: return N==V;       // BGE - Branch if Greater or Equal (Signed)
        case 0xB: return N!=V;      // BLT - Branch if Less Than (Signed)
        case 0xC: return !Z&&N==V;   // BGT - Branch if Greater Than (Signed)
        case 0xD: return Z||N!=V;    // BLE - Branch if Less or Equal (Signed)
        default: return false;
    }
}

// Member B
void b_cond(Instruction instruction) {
    if(condition_passed(instruction.cond)) {
        next_pc=r[15]+4+(uint32_t)instruction.imm;
    }
}

// stdin with a small buffer for bytes GETINT puts back
int pushed_back[4];
int n_pushed_back = 0;

int input_get() {
    if (n_pushed_back > 0) return pushed_back[--n_pushed_back];
    return getchar();
}

void input_unget(int c) {
    if (c != EOF) pushed_back[n_pushed_back++] = c;
}

bool is_space(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f';
}

// SVC services (handout section 5)
void svc(Instruction instruction) {
    switch (instruction.imm) {
        // 0x00 EXIT: stop with status r0 & 0xFF (main.cpp exits after the trace line)
        case 0x00:
            exit_requested = true;
            exit_status = r[0] & 0xFF;
            break;

        // 0x10 PUTCHAR: print the low byte of r0
        case 0x10:
            putchar(r[0] & 0xFF);
            break;

        // 0x11 PUTS: print the string at r0 (find the NUL first so a bad pointer faults before printing)
        case 0x11: {
            uint32_t end = r[0];
            while (read_mem(end, 1) != 0)
                end++;
            for (uint32_t a = r[0]; a < end; a++)
                putchar(read_mem(a, 1));
            break;
        }

        // 0x12 PUTINT: print r0 as a signed decimal
        case 0x12:
            printf("%d", (int32_t)r[0]);
            break;

        // 0x13 PUTHEX: print r0 as 0x and 8 uppercase hex digits
        case 0x13:
            printf("0x%08X", r[0]);
            break;

        // 0x14 GETCHAR: r0 = next input byte, or -1 at end of input
        case 0x14:
            r[0] = (uint32_t)input_get();
            break;

        // 0x15 GETINT: r0 = next integer (skip white space, optional sign, digits)
        case 0x15: {
            int c = input_get();
            while (is_space(c))
                c = input_get();

            int sign = 0;
            if (c == '+' || c == '-') {
                sign = c;
                c = input_get();
            }

            // no digits: return 0 and leave the input unread
            if (c < '0' || c > '9') {
                input_unget(c);
                if (sign) input_unget(sign);
                r[0] = 0;
                break;
            }

            uint32_t value = 0;
            while (c >= '0' && c <= '9') {
                value = value * 10 + (c - '0');
                c = input_get();
            }
            input_unget(c);
            r[0] = (sign == '-') ? 0u - value : value;
            break;
        }

        // 0x22 READ: r0 = descriptor (only 0), r1 = buffer, r2 = count
        // r0 = bytes read, 0 at end of file, or -9 for a bad descriptor
        case 0x22: {
            if (r[0] != 0) {
                r[0] = (uint32_t)-9;            // checked if stdin before the buffer
                break;
            }
            uint32_t got = 0;                  // chars read so far
            int c;                              // most recent char read
            // only bytes actually read are written, each one must land in RAM (BUS fault otherwise)
            while (got < r[2] && (c = input_get()) != EOF) {
                write_mem(r[1] + got, (uint8_t)c, 1);
                got++;
            }
            n_writes = 0;                       // memory written by a service is not in the trace
            r[0] = got;
            break;
        }

        // 0x23 WRITE: r0 = descriptor (1 = stdout, 2 = stderr), r1 = buffer, r2 = count
        // r0 = bytes written, or -9 for a bad descriptor
        case 0x23: {
            if (r[0] != 1 && r[0] != 2) {
                r[0] = (uint32_t)-9;            // checked before the buffer
                break;
            }
            // check every byte first, so a bad buffer faults before anything is printed
            for (uint32_t i = 0; i < r[2]; i++)
                read_mem(r[1] + i, 1);
            FILE *out = (r[0] == 1) ? stdout : stderr;
            for (uint32_t i = 0; i < r[2]; i++)
                fputc(read_mem(r[1] + i, 1), out);
            r[0] = r[2];
            break;
        }

        // 0x30 INSTRET: r0 (low) and r1 (high) = instructions retired, counting this SVC
        // (main.cpp adds this SVC to instret only after it runs, hence the + 1)
        case 0x30:
            r[0] = (uint32_t)(instret + 1);
            r[1] = (uint32_t)((instret + 1) >> 32);
            break;
        
        // 0x31
        case 0x31:
            r[0] = (uint32_t)(totalCycles + 1);
            r[1] = (uint32_t)((totalCycles + 1) >> 32);
            break;
            // 0x32 RAND: next xorshift32 value in r0
        case 0x32:
            rand_state ^= rand_state << 13;
            rand_state ^= rand_state >> 17;
            rand_state ^= rand_state << 5;
            r[0] = rand_state;
            break;

        // 0x40 DUMP_REGS: r0 to r12, sp, lr, pc and the flags to stderr; pc is this SVC's address
        case 0x40: {
            static const char *names[16] = { "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
                                             "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc" };
            for (int i = 0; i < 16; i++)
                fprintf(stderr, "%s=%08x ", names[i], r[i]);
            fprintf(stderr, "NZCV=%d%d%d%d\n", N, Z, C, V);
            break;
        }

        case 0x41: {
            for (uint32_t i = 0; i < r[1]; i++)
                read_mem(r[0] + i,1);
            for (uint32_t i = 0; i < r[1]; i++) {
                if (i % 16 == 0) 
                    fprintf(stderr, "%08x:", r[0] + i);
                fprintf(stderr, " %02x", read_mem(r[0] + i, 1));
                if (i % 16 == 15 || i == r[1] - 1)
                    fprintf (stderr, "\n");
            }
            break;
        }

        // 0x42 TRACE_ON: resume the trace
        case 0x42:
            tracing = true;
            break;

        // 0x43 TRACE_OFF: pause the trace
        case 0x43:
            tracing = false;
            break;

        // unknown service number
        default:
            fault("UNDEFINED");
    }
}
//member B
void b(Instruction instruction) {
    next_pc=r[15]+4+(uint32_t)instruction.imm;
}

//Member B
void bl(Instruction instruction) {
    r[14]=(r[15]+4)|1;
    next_pc=r[15]+4+(uint32_t)instruction.imm;
}

//function that decides which instruction to execute based on the opcode of the instruction
void execute(Instruction instruction) {
    switch(instruction.op) {
        case Opcode::LSLS_IMM:
            lsls_imm(instruction);
            break;
        case Opcode::LSRS_IMM:
            lsrs_imm(instruction);
            break;
        case Opcode::ASRS_IMM:
            asrs_imm(instruction);
            break;
        case Opcode::ADDS_REG:
            adds_reg(instruction);
            break;
        case Opcode::SUBS_REG:
            subs_reg(instruction);
            break;
        case Opcode::ADDS_IMM3:
            adds_imm3(instruction);
            break;
        case Opcode::SUBS_IMM3:
            subs_imm3(instruction);
            break;
        case Opcode::MOVS_IMM:
            movs_imm(instruction);
            break;
        case Opcode::CMP_IMM:
            cmp_imm(instruction);
            break;
        case Opcode::ADDS_IMM8:
            adds_imm8(instruction);
            break;
        case Opcode::SUBS_IMM8:
            subs_imm8(instruction);
            break;
        case Opcode::ANDS:
            ands(instruction);
            break;
        case Opcode::EORS:
            eors(instruction);
            break;
        case Opcode::LSLS_REG:
            lsls_reg(instruction);
            break;
        case Opcode::LSRS_REG:
            lsrs_reg(instruction);
            break;
        case Opcode::ASRS_REG:
            asrs_reg(instruction);
            break;
        case Opcode::ADCS:
            adcs(instruction);
            break;
        case Opcode::SBCS:
            sbcs(instruction);
            break;
        case Opcode::RORS:
            rors(instruction);
            break;
        case Opcode::TST:
            tst(instruction);
            break;
        case Opcode::NEGS:
            negs(instruction);
            break;
        case Opcode::CMP_REG:
            cmp_reg(instruction);
            break;
        case Opcode::CMN:
            cmn(instruction);
            break;
        case Opcode::ORRS:
            orrs(instruction);
            break;
        case Opcode::MULS:
            muls(instruction);
            break;
        case Opcode::BICS:
            bics(instruction);
            break;
        case Opcode::MVNS:
            mvns(instruction);
            break;
        case Opcode::ADD_HI:
            add_hi(instruction);
            break;
        case Opcode::CMP_HI:
            cmp_hi(instruction);
            break;
        case Opcode::MOV_HI:
            mov_hi(instruction);
            break;
        case Opcode::BX:
            bx(instruction);
            break;
        case Opcode::BLX:
            blx(instruction);
            break;
        case Opcode::LDR_LIT:
            ldr_lit(instruction);
            break;
        case Opcode::STR_REG:
            str_reg(instruction);
            break;
        case Opcode::STRH_REG:
            strh_reg(instruction);
            break;
        case Opcode::STRB_REG:
            strb_reg(instruction);
            break;
        case Opcode::LDRSB_REG:
            ldrsb_reg(instruction);
            break;
        case Opcode::LDR_REG:
            ldr_reg(instruction);
            break;
        case Opcode::LDRH_REG:
            ldrh_reg(instruction);
            break;
        case Opcode::LDRB_REG:
            ldrb_reg(instruction);
            break;
        case Opcode::LDRSH_REG:
            ldrsh_reg(instruction);
            break;
        case Opcode::STR_IMM:
            str_imm(instruction);
            break;
        case Opcode::LDR_IMM:
            ldr_imm(instruction);
            break;
        case Opcode::STRB_IMM:
            strb_imm(instruction);
            break;
        case Opcode::LDRB_IMM:
            ldrb_imm(instruction);
            break;
        case Opcode::STRH_IMM:
            strh_imm(instruction);
            break;
        case Opcode::LDRH_IMM:
            ldrh_imm(instruction);
            break;
        case Opcode::STR_SP:
            str_sp(instruction);
            break;
        case Opcode::LDR_SP:
            ldr_sp(instruction);
            break;
        case Opcode::ADR:
            adr(instruction);
            break;
        case Opcode::ADD_RD_SP:
            add_rd_sp(instruction);
            break;
        case Opcode::ADD_SP_IMM:
            add_sp_imm(instruction);
            break;
        case Opcode::SUB_SP_IMM:
            sub_sp_imm(instruction);
            break;
        case Opcode::SXTH:
            sxth(instruction);
            break;
        case Opcode::SXTB:
            sxtb(instruction);
            break;
        case Opcode::UXTH:
            uxth(instruction);
            break;
        case Opcode::UXTB:
            uxtb(instruction);
            break;
        case Opcode::PUSH:
            push(instruction);
            break;
        case Opcode::POP:
            pop(instruction);
            break;
        case Opcode::REV:
            rev(instruction);
            break;
        case Opcode::NOP:
            nop(instruction);
            break;
        case Opcode::STM:
            stm(instruction);
            break;
        case Opcode::LDM:
            ldm(instruction);
            break;
        case Opcode::B_COND:
            b_cond(instruction);
            break;
        case Opcode::SVC:
            svc(instruction);
            break;
        case Opcode::B:
            b(instruction);
            break;
        case Opcode::BL:
            bl(instruction);
            break;
        default:
            break;
    }
}