#pragma once

#include <stdint.h>

#include <arm7.h>
#include <isa.h>
#include <core/common.h>


#define DP_S_BIT(INS) ((INS >> 20) & 0x1) // the s bit in a data processing instruction
#define DP_RD_REG(INS) ((INS >> 12) & 0xF) // the destination register in a data processing instruction
#define DP_RN_REG(INS) ((INS >> 16) & 0xF) // the first operand register in a data processing instruction
#define LDSTR_RN_REG(INS) ((INS >> 16) & 0xF) 
#define LDSTR_RD_REG(INS) ((INS >> 12) & 0xF) 

typedef signed int sint32_t;

/////////////////// TABLE IMPLEMENTATION /////////////////// {

typedef void (*instructionFunc)(Cpu *cpu, uint32_t ins);
extern instructionFunc instructionTable[4096];


void init_instruction_table();


static inline uint16_t get_instruction_table_key(const uint32_t instruction) {
    return ((instruction >> 16) & 0xFF0) | ((instruction >> 4) & 0x00F);
}

void register_instruction(uint16_t mask, uint16_t value, instructionFunc fn);

/////////////////// TABLE IMPLEMENTATION /////////////////// }


enum { // condition code mneumonics
    EQ = 0x0, // z set
    NE = 0x1,
    CS = 0x2,
    CC = 0x3,
    MI = 0x4,
    PL = 0x5,
    VS = 0x6,
    VC = 0x7,
    HI = 0x8,
    LS = 0x9,
    GE = 0xA,
    LT = 0xB,
    GT = 0xC,
    LE = 0xD,
    AL = 0xE,
    UNDEFINED = 0xF,
};


bool check_conditional(Cpu *cpu, uint8_t cond);

#define ARM_PREFETCH \
do { \
cpu->prefetchIns[0] = cpu->prefetchIns[1]; \
cpu->prefetchIns[1] = FetchInstructionARM(cpu, cpu->r[ARM_PC]+8, &cycleCount); \
} while(0);

#define DEFINE_ARM_INSTRUCTION(NAME, BODY) \
void _instruction_ ## NAME (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    uint32_t cycleCount = 0; \
    if (!check_conditional(cpu, cond)) {\
        cpu->cycles += 1; \
        return; \
    } \
    BODY \
    cpu->cycles += cycleCount; \
}


/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// {



#define DEFINE_DATA_PROCESSING_INSTRUCTION_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _I, \
    ARM_PREFETCH \
    uint32_t imm = (ins & 0xFF); \
    uint8_t shift_imm = ((ins >> 8) & 0xF); \
    uint32_t operand = RORShift(imm, shift_imm * 2, &cycleCount); \
    if (shift_imm == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else \
        cpu->shifter_carry = (operand >> 31) & 0x1; \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint32_t operand = rm; \
    cpu->shifter_carry = cpu->cpsr.c; \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _LSL_I, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else {\
        operand = LSLShift(operand, shift_imm, &cycleCount); \
        cpu->shifter_carry = (rm >> (32 - shift_imm)) & 0x1; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _LSL_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = LSLShift(rm, rs, &cycleCount); \
        cpu->shifter_carry = (rm >> (32 - rs)) & 0x1; \
    } \
    else if (rs == 32) { \
        operand = 0; \
        cpu->shifter_carry = (rm & 0x1); \
    } \
    else { \
        operand = 0; \
        cpu->shifter_carry = 0; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _LSR_I, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) { \
        operand = 0; \
        cpu->shifter_carry = ((rm >> 31) & 0x1); \
    } \
    else {\
        operand = LSRShift(operand, shift_imm, &cycleCount); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _LSR_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = LSRShift(rm, rs, &cycleCount); \
        cpu->shifter_carry = (rm >> (rs - 1)) & 0x1; \
    } \
    else if (rs == 32) { \
        operand = 0; \
        cpu->shifter_carry = ((rm >> 31) & 0x1); \
    } \
    else { \
        operand = 0; \
        cpu->shifter_carry = 0; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _ASR_I, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) { \
        if ( ((rm >> 31) & 0x1) == 0 ) { \
            operand = 0; \
            cpu->shifter_carry = ((rm >> 31) & 0x1); \
        } else { \
            operand = 0xFFFFFFFF; \
            cpu->shifter_carry = ((rm >> 31) & 0x1); \
        }\
    } else {\
        operand = ASRShift(operand, shift_imm, &cycleCount); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _ASR_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = ASRShift(rm, rs, &cycleCount); \
        cpu->shifter_carry = (rm >> (rs - 1)) & 0x1; \
    } \
    else { \
        if ( ((rm >> 31) & 0x1) == 0x0) { \
            operand = 0; \
            cpu->shifter_carry = ((rm >> 31) & 0x1); \
        } else { \
            operand = 0xFFFFFFFF; \
            cpu->shifter_carry = ((rm >> 31) & 0x1); \
        }\
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _ROR_I, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) { /* RXX */\
        operand = (cpu->cpsr.c << 31) | (rm >> 1); \
        cpu->shifter_carry = rm & 1; \
    } else { \
        operand = RORShift(operand, shift_imm, &cycleCount); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
)


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _ROR_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if ( (rs & 0x1F) == 0) { \
        cpu->shifter_carry = ((rm >> 31) & 0x1); \
    } else { \
        operand = RORShift(rm, (rs & 0x1F), &cycleCount); \
        cpu->shifter_carry = (rm >> ((rs & 0x1F) - 1)) & 0x1; \
    } \
    BODY \
)

#define DEFINE_DATA_PROCESSING_INSTRUCTION(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_I(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_R(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_I(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_R(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_I(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_R(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_I(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_R(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_I(NAME, BODY) \
DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_R(NAME, BODY)

/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// }

/* Load instructions load a single value from memory and write it to a general-purpose register.
Store instructions read a value from a general-purpose register and store it to memory. */
/////////////////// SINGLE LOAD AND STORE INSTRUCTIONS DEFINITION /////////////////// 

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _I, \
    ARM_PREFETCH \
    uint32_t index = (ins & 0xFFF); \
\
    bool u = (ins >> 23) & 0x1; \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    if (u == 1) \
        address = rn_val + index; \
    else \
        address = rn_val - index; \
    BODY \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## _R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
\
    uint8_t shift_type = (ins >> 5) & 0x3; \
    uint32_t index = rm; \
    switch (shift_type) { \
/* LSL */ \
        case 0b00: \
            if (shift_imm == 0) \
                cpu->shifter_carry = cpu->cpsr.c; \
            else { \
                index = LSLShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (32 - shift_imm)) & 0x1; \
            } \
            break; \
/* LSR */ \
        case 0b01: \
            if (shift_imm == 0) { \
                index = 0; \
                cpu->shifter_carry = ((rm >> 31) & 0x1); \
            } \
            else {\
                index = LSRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ASR */ \
        case 0b10: \
            if (shift_imm == 0) { \
                if ( ((rm >> 31) & 0x1) == 0 ) { \
                    index = 0; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                } else { \
                    index = 0xFFFFFFFF; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                }\
            } else {\
                index = ASRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = RORShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
    } \
    bool u = (ins >> 23) & 0x1; \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    if (u == 1) \
        address = rn_val + index; \
    else \
        address = rn_val - index; \
    BODY \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## PREIND_I, \
    ARM_PREFETCH \
    uint32_t offset_12 = (ins & 0xFFF); \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    bool u = (ins >> 23) & 0x1; \
    if (u == 1) \
        address = rn_val + offset_12; \
    else \
        address = rn_val - offset_12; \
    writeRegister(cpu, rn, address); \
    BODY \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## PREIND_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
\
    uint8_t shift_type = (ins >> 5) & 0x3; \
    uint32_t index = rm; \
    switch (shift_type) { \
/* LSL */ \
        case 0b00: \
            if (shift_imm == 0) \
                cpu->shifter_carry = cpu->cpsr.c; \
            else { \
                index = LSLShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (32 - shift_imm)) & 0x1; \
            } \
            break; \
/* LSR */ \
        case 0b01: \
            if (shift_imm == 0) { \
                index = 0; \
                cpu->shifter_carry = ((rm >> 31) & 0x1); \
            } \
            else {\
                index = LSRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ASR */ \
        case 0b10: \
            if (shift_imm == 0) { \
                if ( ((rm >> 31) & 0x1) == 0 ) { \
                    index = 0; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                } else { \
                    index = 0xFFFFFFFF; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                }\
            } else {\
                index = ASRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = RORShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
    } \
    bool u = (ins >> 23) & 0x1; \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    if (u == 1) \
        address = rn_val + index; \
    else \
        address = rn_val - index; \
    writeRegister(cpu, rn, address); \
    BODY \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_I(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## POSTIND_I, \
    ARM_PREFETCH \
\
    uint32_t offset_12 = (ins & 0xFFF); \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    address = rn_val; \
    BODY \
\
    bool u = (ins >> 23) & 0x1; \
    if (u == 1) \
        address = rn_val + offset_12; \
    else \
        address = rn_val - offset_12; \
    writeRegister(cpu, rn, address); \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_R(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME ## POSTIND_R, \
    ARM_PREFETCH \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
\
    uint8_t shift_type = (ins >> 5) & 0x3; \
    uint32_t index = rm; \
\
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address = rn_val; \
    switch (shift_type) { \
/* LSL */ \
        case 0b00: \
            if (shift_imm == 0) \
                cpu->shifter_carry = cpu->cpsr.c; \
            else { \
                index = LSLShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (32 - shift_imm)) & 0x1; \
            } \
            break; \
/* LSR */ \
        case 0b01: \
            if (shift_imm == 0) { \
                index = 0; \
                cpu->shifter_carry = ((rm >> 31) & 0x1); \
            } \
            else {\
                index = LSRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ASR */ \
        case 0b10: \
            if (shift_imm == 0) { \
                if ( ((rm >> 31) & 0x1) == 0 ) { \
                    index = 0; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                } else { \
                    index = 0xFFFFFFFF; \
                    cpu->shifter_carry = ((rm >> 31) & 0x1); \
                }\
            } else {\
                index = ASRShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = RORShift(index, shift_imm, &cycleCount); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
    } \
    BODY \
    bool u = (ins >> 23) & 0x1; \
    if (u == 1) \
        address = rn_val + index; \
    else \
        address = rn_val - index; \
    writeRegister(cpu, rn, address); \
)

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_I(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_R(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_I(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_R(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_I(NAME, BODY) \
DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_R(NAME, BODY)

/////////////////// SINGLE LOAD AND STORE INSTRUCTIONS DEFINITION ///////////////////  }


/////////////////// BRANCH INSTRUCTIONS DEFINITION ///////////////////  {

#define DEFINE_BRANCH_LINK_INSTRUCTION(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME, \
    ARM_PREFETCH \
    int32_t imm_24 = ins & 0x00FFFFFF; \
    bool link = (ins >> 24) & 0x1; \
    imm_24 = (imm_24 << 8) >> 6; \
    BODY \
    cpu->prefetchIns[1] = FetchInstructionARM(cpu, cpu->r[ARM_PC]+4, &cpu->cycles); \
)


#define DEFINE_BRANCH_EXCHANGE_INSTRUCTION(NAME, BODY) \
DEFINE_ARM_INSTRUCTION(NAME, \
    ARM_PREFETCH \
\
BODY \
)

/////////////////// BRANCH INSTRUCTIONS DEFINITION ///////////////////  }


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


// UBWL 4 bits used
#define PUSH_SINGLE_STORE_AND_LOAD_INSTRUCTIONS_TO_TABLE_WB(INSNAME, U, B, W, L, OPCODEMASK) \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0000, \
    0b0101 ##U##B##0##L## 0000, \
    _instruction_ ## INSNAME ## _I \
); \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0001, \
    0b0111 ##U##B##0##L## 0000, \
    _instruction_ ## INSNAME ## _R \
); \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0001, \
    0b0101 ##U##B##1##L## 0000, \
    _instruction_ ## INSNAME ## PREIND_I \
); \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0001, \
    0b0111 ##U##B##1##L## 0000, \
    _instruction_ ## INSNAME ## PREIND_R \
); \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0001, \
    0b0100 ##U##B##0##L## 0000, \
    _instruction_ ## INSNAME ## POSTIND_I \
); \
register_instruction( \
    0b1111 ## OPCODEMASK ## 0001, \
    0b0110 ##U##B##0##L## 0000, \
    _instruction_ ## INSNAME ## POSTIND_R \
); 




