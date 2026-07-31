#include <arm7.h>
#include <isa.h>

#include <string.h>
#include <stdint.h>
#include <stdio.h>


#define FLAG_TRUE(FLAG) ( (FLAG) ? "True" : "False")

uint32_t make_dp_imm(
    unsigned cond,
    unsigned opcode,
    unsigned s,
    unsigned rn,
    unsigned rd,
    unsigned rotate,
    unsigned imm8)
{
    return
        ((cond   & 0xF) << 28) |
        (1u               << 25) |
        ((opcode & 0xF) << 21) |
        ((s      & 1) << 20) |
        ((rn     & 0xF) << 16) |
        ((rd     & 0xF) << 12) |
        ((rotate & 0xF) << 8) |
        (imm8 & 0xFF);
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

    uint32_t add_ins = make_dp_imm(0b1110,
                                   0b0100, 
                                   0b0001, 
                                   0b0001, 
                                   0b0000, 
                                   0b0000, 
                                   8);

    cpu.r[1] = 91;
    printf("instruction binary: %b\n", add_ins);
    uint16_t key = get_instruction_table_key(add_ins);

    printf("ins = %08X\n", add_ins);
    printf("key = %04X\n", key);

    cpu.memory.store32(&cpu.memory, (uint32_t)add_ins, 0x1);

    int cycles = cpu_step(&cpu);

    print_cpu_values(cpu);

    return 0;
}
