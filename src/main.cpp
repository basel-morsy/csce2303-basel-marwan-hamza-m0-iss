#include <stdio.h> 
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32 // windows only, so stdin, stdout and stderr stay raw bytes
#include <io.h>
#include <fcntl.h>
#endif

#include "decoder.cpp"
#include "execution.cpp"
#include "disasm.cpp"

#define ROM_BASE  0x00000000u
#define ROM_SIZE  (1u << 20)              /* 1 MB   */
#define RAM_BASE  0x20000000u
#define RAM_SIZE  (256u << 10)            /* 256 KB */
#define MAX_INSTR 100000000ull

uint8_t  rom[ROM_SIZE], ram[RAM_SIZE];
uint32_t r[16];                    /*r[13] = sp, r[14] = lr, r[15] = pc */
int      N, Z, C, V;               /* the APSR flags */
uint64_t instret;                  // retired instructions count
uint32_t rand_state;

uint64_t totalCycles = 0;
uint32_t memAccesses = 0;
bool cpu_m0plus  = false;


uint32_t next_pc;
bool exit_requested; // set by EXIT
int exit_status;

// trace state (trace_file is NULL without --trace)
FILE *trace_file;
bool tracing = true;
struct MemWrite { uint32_t addr, value; int size; }; // record of one memory write
MemWrite writes[16];
int n_writes;

// .text range, for --disasm
uint32_t text_start = 0xFFFFFFFFu, text_end = 0;

void fault(const char *kind) // BUS, UNALIGNED, UNDEFINED, INVSTATE
{
    fprintf(stderr, "FAULT %s at pc=0x%08x\n", kind, r[15]);
    exit(255);
}

/* Pointer to the byte at addr, or NULL if addr is unmapped. */
uint8_t *mem_ptr(uint32_t addr)
{
    if (addr - ROM_BASE < ROM_SIZE) return &rom[addr - ROM_BASE];
    if (addr - RAM_BASE < RAM_SIZE) return &ram[addr - RAM_BASE];
    return NULL;
}

uint32_t read_mem(uint32_t addr, int size)       /* size = 1, 2 or 4 */
{
    if (addr % size) fault("UNALIGNED"); // checks if addr is multiple of size
    uint8_t *p = mem_ptr(addr);
    if (!p) fault("BUS");
    uint32_t v = 0;
    for (int i = size - 1; i >= 0; i--)                  /* little-endian */
        v = (v << 8) | p[i];
    memAccesses += 1;
    return v;
}

void write_mem(uint32_t addr, uint32_t v, int size)
{
    if (addr % size) fault("UNALIGNED");  // checks if addr is multiple of size
    if (addr - RAM_BASE >= RAM_SIZE) fault("BUS");       /* only RAM is writable */
    for (int i = 0; i < size; i++)
        ram[addr - RAM_BASE + i] = (uint8_t)(v >> (8 * i));
    // record the write for the trace
    if (n_writes < 16) {
        uint32_t mask = (size == 4) ? 0xFFFFFFFFu : (1u << (8 * size)) - 1;
        writes[n_writes++] = { addr, v & mask, size };
    }
    memAccesses += 1;
}

/* Load a `readelf -x` dump. A data line looks like
     "  0x00000100 094811df 0a2000f0 03f812df 002000df .H... ......"
   The 35 characters after the address hold up to 16 bytes; the rest is ASCII. */
void load_dump(const char *path)
{
    FILE *f = fopen(path, "r");
    if (!f) { perror(path); exit(253); }
    char line[256];
    bool in_text = false;
    int loaded = 0;                                      /* bytes placed in memory */
    while (fgets(line, sizeof line, f)) {
        // track whether we are inside .text
        if (strncmp(line, "Hex dump of section", 19) == 0) {
            in_text = strstr(line, "'.text'") != NULL;
            continue;
        }
        char *s = line;
        while (*s == ' ') s++; // skip leading spaces
        if (strncmp(s, "0x", 2) != 0) continue;          /* headers, blank lines */
        uint32_t addr = (uint32_t)strtoul(s, &s, 16);
        s++;                                             /* the space after the address */
        for (int i = 0; i + 1 < 35 && s[i] && s[i] != '\n'; ) {
            if (s[i] == ' ') { i++; continue; }
            unsigned byte;
            if (sscanf(s + i, "%2x", &byte) != 1) break;
            uint8_t *p = mem_ptr(addr++);
            if (!p) { fprintf(stderr, "load error\n"); exit(253); }
            *p = (uint8_t)byte;
            loaded++;
            if (in_text) {
                if (addr - 1 < text_start) text_start = addr - 1;
                if (addr > text_end)       text_end   = addr;
            }
            i += 2;
        }
    }
    fclose(f);
    // a file with no data lines is not a program (exit 253, like refiss)
    if (loaded == 0) { fprintf(stderr, "load error: no data lines in %s\n", path); exit(253); }
}

void reset(void)
{
    r[13] = read_mem(0, 4) & ~3u;            /* initial sp, bits 1 and 0 cleared (section 3) */
    uint32_t pc = read_mem(4, 4);            /* reset vector */
    r[15] = pc;                            /* diagnostic uses the reset vector */
    if (!(pc & 1)) fault("INVSTATE");
    r[15] = pc & ~1u;
    r[14] = 0xFFFFFFFFu;
}

void set_nz(uint32_t x) { N = x >> 31; Z = (x == 0); }
// one trace line, e.g.
// 00000110 b510 sp=2003fff8 [2003fff8]=00000000 [2003fffc]=0000010b NZCV=0000 ; push {r4, lr}
void trace_line(uint32_t pc, Instruction ins, const uint32_t before[15])
{
    static const char *names[15] = { "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
                                     "r8", "r9", "r10", "r11", "r12", "sp", "lr" };
    FILE *f = trace_file;

    fprintf(f, "%08x ", pc);
    fprintf(f, ins.size == 4 ? "%08x" : "%04x", ins.full);

    // registers that changed (pc excluded)
    for (int i = 0; i < 15; i++)
        if (r[i] != before[i])
            fprintf(f, " %s=%08x", names[i], r[i]);

    // memory writes, sorted by address
    for (int i = 1; i < n_writes; i++)
        for (int j = i; j > 0 && writes[j].addr < writes[j - 1].addr; j--) {
            MemWrite t = writes[j]; writes[j] = writes[j - 1]; writes[j - 1] = t;
        }
    for (int i = 0; i < n_writes; i++)
        fprintf(f, " [%08x]=%0*x", writes[i].addr, writes[i].size * 2, writes[i].value);

    fprintf(f, " NZCV=%d%d%d%d ; %s\n", N, Z, C, V, disasm(ins, pc).c_str());
}

// run one instruction. During execute, r[15] is its own address.
void step(void)
{
    uint32_t pc = r[15];
    uint32_t cost;
    bool taken = false;
    // fetch (a second halfword only for BL)
    uint16_t first  = (uint16_t)read_mem(pc, 2);
    uint16_t second = 0;
    if ((first >> 11) >= 0x1D)
        second = (uint16_t)read_mem(pc + 2, 2);

    // decode
    Instruction ins = decode(first, second);
    if (ins.op == Opcode::UNDEFINED)
        fault("UNDEFINED");

    // execute; a branch changes next_pc, a fault exits with no trace line
    uint32_t before[15];
    memcpy(before, r, sizeof before);
    n_writes = 0;
    memAccesses = 0;
    next_pc = pc + ins.size;
    execute(ins);

    // retire
    r[15] = next_pc;
    instret++;
    if (ins.op == Opcode::SVC) {
        cost = 1;
    } 
    else {
        cost = 1 + memAccesses;
        if (ins.op == Opcode::B || ins.op == Opcode::BL || ins.op == Opcode::BX || ins.op == Opcode::BLX) taken = true;
        if (ins.op == Opcode::B_COND && condition_passed(ins.cond)) taken = true;
        if (ins.op == Opcode::POP && (ins.regList >> 15) == 1) taken = true;
        if ((ins.op == Opcode::ADD_HI || ins.op == Opcode::MOV_HI) && ins.rd == 15) taken = true;
        if (taken) cost += (cpu_m0plus ? 1 : 2);
        if (ins.op == Opcode::BL) cost += 1;
    }
    totalCycles += cost;

    // trace line first, so EXIT gets one
    if (trace_file && tracing)
        trace_line(pc, ins, before);
    if (exit_requested)
        exit(exit_status);
}

// --disasm, one line per instruction in .text
void print_disassembly(void)
{
    uint32_t a = text_start;
    while (a < text_end) {
        uint16_t first  = (uint16_t)read_mem(a, 2);
        uint16_t second = 0;
        if ((first >> 11) >= 0x1D && a + 2 < text_end)
            second = (uint16_t)read_mem(a + 2, 2);
        Instruction ins = decode(first, second);
        if (ins.size == 4)
            printf("%08x: %08x       %s\n", a, ins.full, disasm(ins, a).c_str());
        else
            printf("%08x: %04x           %s\n", a, ins.full, disasm(ins, a).c_str());
        a += (ins.size == 4) ? 4 : 2;
    }
}

// print the command line format and exit
void usage(void)
{
    fprintf(stderr, "usage: iss [--disasm] [--trace FILE] [--max-instr N] [--seed N] "
                    "[--cpu m0|m0plus] PROGRAM\n");
    exit(2);
}

int main(int argc, char **argv)
{
    // command line (handout section 6)
    bool        disasm_only = false;
    const char *trace_path  = NULL;
    const char *program     = NULL;
    uint64_t    max_instr   = MAX_INSTR;
    uint32_t    seed        = 2463534242u;
                cpu_m0plus  = false;

    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        bool has_value = i + 1 < argc;
        if      (!strcmp(a, "--disasm"))                  disasm_only = true;
        else if (!strcmp(a, "--trace")     && has_value)  trace_path = argv[++i];
        else if (!strcmp(a, "--max-instr") && has_value)  max_instr = strtoull(argv[++i], NULL, 10);
        else if (!strcmp(a, "--seed")      && has_value)  seed = (uint32_t)strtoull(argv[++i], NULL, 10);
        else if (!strcmp(a, "--cpu")       && has_value) {
            const char *cpu = argv[++i];
            if      (!strcmp(cpu, "m0"))     cpu_m0plus = false;
            else if (!strcmp(cpu, "m0plus")) cpu_m0plus = true;
            else usage();
        }
        else if (a[0] == '-' || program)                  usage();
        else                                              program = a;
    }
   if (!program) usage();
    rand_state = seed;       // Initialize RAND using the supplied seed
    (void)cpu_m0plus;        // Used later by CYCLES

#ifdef _WIN32
    _setmode(_fileno(stdin),  _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
    _setmode(_fileno(stderr), _O_BINARY);   /* WRITE to stderr is checked byte for byte */
#endif

    load_dump(program);

    if (disasm_only) {
        print_disassembly();
        return 0;
    }

    if (trace_path) {
        trace_file = fopen(trace_path, "w");
        if (!trace_file) { perror(trace_path); exit(253); }
    }

    reset();
    for (;;) {
        if (instret >= max_instr) {
            fprintf(stderr, "LIMIT at pc=0x%08x\n", r[15]);
            exit(254);
        }
        step();
    }
}
