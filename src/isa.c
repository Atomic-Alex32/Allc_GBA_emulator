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


#define CHECK_SUB_OVERFLOW(A, B, RESULT) (((~(A ^ ~B) & (A ^ RESULT)) >> 31) & 1)
#define CHECK_ADD_OVERFLOW(A, B, RESULT) (((~(A ^ B) & (A ^ RESULT)) >> 31) & 1)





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
        cpu->cpsr.z = (result == 0) ? 0x1 : 0x0;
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
        cpu->cpsr.z = (result == 0) ? 0x1 : 0x0;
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
        cpu->cpsr.z = (result == 0);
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
        cpu->cpsr.z = (result == 0);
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
        cpu->cpsr.z = (result == 0);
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
        cpu->cpsr.z = (result == 0);
        cpu->cpsr.v = CHECK_ADD_OVERFLOW(rn, operand, result);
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
        cpu->cpsr.z = (result == 0);
        cpu->cpsr.v = CHECK_SUB_OVERFLOW(rn, operand, result);
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
DEFINE_DATA_PROCESSING_INSTRUCTION(RSC,
do {
    uint32_t rn = readRegister(cpu, DP_RN_REG(ins));
    uint32_t rd = DP_RD_REG(ins);
    uint32_t carry = cpu->cpsr.c;
    uint64_t result64 = operand + ~(rn) + carry;
    uint32_t result = operand + ~(rn) + carry;
    writeRegister(cpu, rd, result);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = ((result64 >> 32) & 1);
        cpu->cpsr.n = ((result >> 31) & 0x1);
        cpu->cpsr.z = (result == 0);
        cpu->cpsr.v = CHECK_SUB_OVERFLOW(rn, operand, result);
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)
// - unmade instructions
// -
// -
// -
// -
DEFINE_DATA_PROCESSING_INSTRUCTION(MOV,
do {
    uint32_t rd = DP_RD_REG(ins);
    writeRegister(cpu, rd, operand);
    uint32_t rd_val = readRegister(cpu, rd);
    if (DP_S_BIT(ins) == 1) {
        cpu->cpsr.c = cpu->shifter_carry;
        cpu->cpsr.n = ((rd_val >> 31) & 0x1);
        cpu->cpsr.z = (rd_val = 0) ? 0x1 : 0x0;
        if (rd == ARM_PC) cpu->cpsr.packed = getSPSR(cpu);
    }
} while (0);
)

/////////////////// DATA PROCESSING INSTRUCTION DEFINITION /////////////////// 





/////////////////// SINGLE LOAD AND STORE INSTRUCTIONS DEFINITION /////////////////// {
// the load and store instructions define variables address, index, rn, but not rd
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION(LDR, 
    uint8_t rd = LDSTR_RD_REG(ins);
    uint32_t data = cpu->memory.read32(&cpu->memory, address);
    data = _ror_shift(data, ((address & 0x3) * 8));

    if (rd == ARM_PC) 
        writeRegister(cpu, ARM_PC, (data & 0xFFFFFFFC) );
    else 
        writeRegister(cpu, rd, data);
)




/////////////////// SINGLE LOAD AND STORE INSTRUCTIONS DEFINITION /////////////////// }



/////////////////// BRANCH INSTRUCTIONS DEFINITION ///////////////////  {

DEFINE_BRANCH_LINK_INSTRUCTION(B, 
/* Extract, sign-extend, and multiply by 4 in a single operation */ \
   int32_t offset = ((int32_t)(ins << 8)) >> 6; \
    cpu->r[ARM_PC] += offset;
) 


#define DEFINE_BRANCH_EXCHANGE_INSTRUCTION(NAME, BODY) \
void _instruction_ ## NAME ## (Cpu *cpu, uint32_t ins) { \
}

/////////////////// BRANCH INSTRUCTIONS DEFINITION ///////////////////  }



/////////////////// TABLE IMPLEMENTATION /////////////////// {

_instructionFunc instructionTable[4096];


void register_instruction(uint16_t mask,
                          uint16_t value,
                          _instructionFunc fn)
{
    for (uint16_t key = 0; key < 4096; key++) {
        if ((key & mask) == value) {
            instructionTable[key] = fn;
            // printf("instruction inserted:  \n");
        }
    }
}




void init_instruction_table() {
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(AND, 0000);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(EOR, 0001);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(SUB, 0010);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(RSB, 0011);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(ADD, 0100);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(ADC, 0101);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(SBC, 0110);
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(RSC, 0111);
    // TST
    // TEQ
    // CMP
    // CMN
    // ORR
    PUSH_DATA_PROCESSING_INSTRUCTIONS_TO_TABLE(MOV, 1101);


    PUSH_SINGLE_STORE_AND_LOAD_INSTRUCTIONS_TO_TABLE_WB(LDR, 0, 0, 0, 1, 0101);
}

/////////////////// TABLE IMPLEMENTATION /////////////////// }



