#include <string.h>
#include <stdio.h>

#include "../include/arm7.h"
#include "../include/isa.h"
#include "../include/arm_memory.h"

union test_dp_instruction {
    struct {
        uint8_t imm8;

        unsigned rd : 4;
        unsigned shift_rotate : 4;

        unsigned opcode2to4 : 3;
        unsigned s : 1;
        unsigned rn : 4;

        unsigned cond : 4; 
        unsigned i_class : 3;
        unsigned opcode1 : 1;
    };
    uint32_t packed;
};

void init_cpu_test(Cpu *cpu) {
    memset(cpu, 0, sizeof(Cpu));
    cpu->priviledgeMode = USR_MODE;
    cpu->executionMode = ARM_MODE;
    cpu->r[0] = 91;
    cpu->r[ARM_PC] = 0x0;

    init_memory(&cpu->memory);
}

void print_cpu_fields(Cpu *cpu) {
    for (int i = 0; i < 16; i++) {
        printf("r%ui: %ui \n", i, cpu->r[i]);
    }
}

int main(int argc, char *argv[])
{
    Cpu cpu;
    init_cpu_test(&cpu);
    //   cond cls opcd s  rn   rd  rots  imm(8)
    // 0b 1110 001 0100 1 0000 0001 0000 00001001
    union test_dp_instruction addIns = {
        .imm8 = 9,
        .rd = 1,
        .shift_rotate = 0,
        .opcode1 = 0,
        .opcode2to4 = 0b100,
        .s = 1,
        .rn = 0,
        .cond = 0b1110,
        .i_class = 0b001,
    };
    *(uint32_t*)(&cpu.memory.mem[0x0]) = addIns.packed;


    print_cpu_fields(&cpu);

    return 0;
}
