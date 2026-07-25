#include <stdint.h>
#include <stdio.h>

#include <arm7.h>
#include <isa.h>
#include <common.h>



bool check_conditional(Cpu *cpu, uint8_t cond) {
    bool z = cpu->cpsr.z;
    bool c = cpu->cpsr.c;
    bool n = cpu->cpsr.n;
    bool v = cpu->cpsr.v;
    switch (cond) {
        case EQ: return (z == 1); // equal
        case NE: return (z == 0); // not equal
        case CS: return (c == 1); // c set
        case CC: return (c == 0); // c clear 
        case MI: return (n == 1); // negative
        case PL: return (n == 0); // positive
        case VS: return (v == 1); // overflowed
        case VC: return (v == 0); // not overflowed
        case HI: return (c == 1 && z == 0); // unsigned higher
        case LS: return (c == 0 && z == 1); // unsigned lower or same
        case GE: return (n == v);
        case LT: return (n != v);
        case GT: return (z == 0 && n == v);
        case LE: return (z == 1 || n != v);
        case AL: return true;
        default: 
            // undefined behavior
            perror("condition code is an undefined value");
            break;
    }
    return false;
}




#define DP_S_BIT(INS) ((INS >> 20) & 0x1) // the s bit in a data processing instruction
#define DP_RD_REG(INS) ((INS >> 12) & 0xF) // the destination register in a data processing instruction
#define DP_RN_REG(INS) ((INS >> 16) & 0xF) // the first operand register in a data processing instruction



/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// 

// void functionplaceholder(Cpu *cpu, uint32_t ins)
// use operand in body.
DEFINE_DATA_PROCESSING_INSTRUCTION(AND,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t result = rn & operand;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = cpu->shifter_carry;
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0) ? 0x1 : 0x0;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(EOR,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t result = rn ^ operand;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = cpu->shifter_carry;
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0) ? 0x1 : 0x0;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(SUB,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t result = rn - operand;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = (rn >= operand);  // NOT borrow
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0);
        cpu->cpsr.v = (((rn ^ operand) & (rn ^ result)) >> 31) & 1;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(RSB,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t result = operand - rn;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = (operand >= rn);  // NOT borrow
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0);
        cpu->cpsr.v = (((operand ^ rn) & (operand ^ result)) >> 31) & 1;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(ADD,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t result = rn + operand;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = cpu->shifter_carry;  // NOT borrow
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0);
        cpu->cpsr.v = (result < rn);
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(ADC,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t carry = cpu->cpsr.c;
    uint64_t result64 = rn + operand + carry;
    uint32_t result = rn + operand + carry;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = ((result64 >> 32) & 1);
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0);
        cpu->cpsr.v = ((~(rn ^ operand) & (rn ^ result)) >> 31) & 1;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(SBC,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t carry = cpu->cpsr.c;
    uint64_t result64 = rn + ~(operand) + carry;
    uint32_t result = rn + ~(operand) + carry;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = ((result64 >> 32) & 1);
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result = 0);
        cpu->cpsr.v = ((~(rn ^ ~operand) & (rn ^ result)) >> 31) & 1;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)

/////////////////// DATA PROCESSING INSTRUCTION DEFINITION /////////////////// 



/////////////////// TABLE IMPLEMENTATION /////////////////// 

_instructionFunc instructionTable[4096];


void register_instruction(uint16_t mask,
                          uint16_t value,
                          _instructionFunc fn)
{
    for (uint16_t key = 0; key < 4096; key++) {
        if ((key & mask) == value) {
            instructionTable[key] = fn;
            printf("instruction inserted \n");
        }
    }
}


 /* the bits 0-11 of table_index:
 * [00] [i_bit(1)] [opcode(4)] [addrmode(4)]
 */
#define PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(INSNAME, OPCODE) \
register_instruction( \
    0b111111100000, \
    0b001 ## OPCODE ## 00000, \
    _instruction_ ## INSNAME ## _I \
); \
register_instruction( \
    0b111111101111, \
    0b000 ## OPCODE ## 00000, \
    _instruction_ ## INSNAME ## _R \
); \
register_instruction( \
    0b111111100111, \
    0b000 ## OPCODE ## 00000, \
    _instruction_ ## INSNAME ## _LSL_I \
); \
register_instruction( \
    0b111111101111, \
    0b000 ## OPCODE ## 00001, \
    _instruction_ ## INSNAME ## _LSL_R \
); \
register_instruction( \
    0b111111100111, \
    0b000 ## OPCODE ## 00010, \
    _instruction_ ## INSNAME ## _LSR_I \
); \
register_instruction( \
    0b111111101111, \
    0b000 ## OPCODE ## 00011, \
    _instruction_ ## INSNAME ## _LSR_R \
); \
register_instruction( \
    0b111111100111, \
    0b000 ## OPCODE ## 00100, \
    _instruction_ ## INSNAME ## _ASR_I \
); \
register_instruction( \
    0b111111101111, \
    0b000 ## OPCODE ## 00101, \
    _instruction_ ## INSNAME ## _ASR_R \
); \
register_instruction( \
    0b111111100111, \
    0b000 ## OPCODE ## 00110, \
    _instruction_ ## INSNAME ## _ROR_I \
); \
register_instruction( \
    0b111111101111, \
    0b000 ## OPCODE ## 00111, \
    _instruction_ ## INSNAME ## _ROR_R \
);


void init_insruction_table() {
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(AND, 0000);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(EOR, 0001);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(SUB, 0010);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(RSB, 0011);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(ADD, 0100);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(ADC, 0101);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(SBC, 0110);
}

/////////////////// TABLE IMPLEMENTATION /////////////////// 









void functionplaceholder(Cpu *cpu, uint32_t ins) {
    uint32_t operand;
    do {
        uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
        uint32_t rd = DP_RD_REG(ins);
        uint32_t result = rn & operand;
        writeRegister(cpu, rd, result);
        if (DP_S_BIT(ins) == 1) {
            cpu->cpsr.c = cpu->shifter_carry;
            cpu->cpsr.n = ((result >> 31) & 0x1);
            cpu->cpsr.z = (result = 0) ? 0x1 : 0x0;
            if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
        }
    } while (0);
}



