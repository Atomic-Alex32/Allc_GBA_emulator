#include <arm7.h>
#include <isa.h>

#include <string.h>
#include <stdint.h>
#include <stdio.h>


#define FLAG_TRUE(FLAG) ( (FLAG) ? "True" : "False")
// 1110 01 i p u 0 w 1 rn rd addrmode
#define LDR_INS_UNC 0b11100100000100000000000000000000

uint32_t make_ldr_ins_unc(unsigned i, 
                          unsigned p, 
                          unsigned u, 
                          unsigned w, 
                          uint8_t rn, 
                          uint8_t rd, 
                          uint16_t addrmode) {
    return LDR_INS_UNC |
        ((i & 0x1) << 25) |
        ((p & 0x1) << 24) |
        ((u & 0x1) << 23) |
        ((w & 0x1) << 21) |
        ((rn & 0xF) << 16) |
        ((rd & 0xF) << 12) |
        ((addrmode & 0xFFF));
}


void test_cpu_init(Cpu *cpu) {
    memset(cpu, 0, sizeof(Cpu));
    cpu->r[ARM_PC] = 0x1;
    cpu->priviledgeMode = USR_MODE;
    cpu->executionMode = ARM_MODE;
    init_memory(&cpu->memory);
}

void print_cpu_values(const Cpu cpu) {
    for (int i = 0; i < 16; i++) {
        printf("register %u: %u\n", i, cpu.r[i]);
    }
    // print cpsr values
    printf("CPSR-c_flag: %s\n", FLAG_TRUE(cpu.cpsr.c));
    printf("CPSR-v_flag: %s\n", FLAG_TRUE(cpu.cpsr.v));
    printf("CPSR-z_flag: %s\n", FLAG_TRUE(cpu.cpsr.z));
    printf("CPSR-n_flag: %s\n", FLAG_TRUE(cpu.cpsr.n));
}


int main(int argc, char *argv[])
{
    init_instruction_table();

    Cpu cpu;
    test_cpu_init(&cpu);

    uint32_t ldr_ins = make_ldr_ins_unc(0, 1, 1, 0, 1, 0, 4);

    cpu.r[1] = 4;
    printf("instruction binary: %b\n", ldr_ins);
    uint16_t key = get_instruction_table_key(ldr_ins);

    printf("ins = %08X\n", ldr_ins);
    printf("key = %04X\n", key);

    cpu.memory.store32(&cpu.memory, (uint32_t)ldr_ins, 1);
    cpu.memory.store32(&cpu.memory, 4, 8);

    int cycles = cpu_step(&cpu);

    print_cpu_values(cpu);

    return 0;
}
