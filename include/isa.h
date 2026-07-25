#pragma once

#include <stdint.h>

#include <arm7.h>
#include <isa.h>

typedef void (*_instructionFunc)(Cpu *cpu, uint32_t ins);
extern _instructionFunc instructionTable[4096];


#define INSTRUCTION_TABLE_KEY(INS) \
(((INS << 16) & 0xFF0) | ((INS << 4 ) & 0x00F))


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



/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// 

#define DEFINE_DATA_PROCESSING_INSTRUCTION_I(NAME, BODY) \
void _instruction_ ## NAME ## _I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t imm = (ins & 0xFF); \
    uint8_t shift_imm = ((ins >> 8) & 0xF); \
    uint32_t operand = _ror_shift(imm, shift_imm * 2); \
    if (shift_imm == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else \
        cpu->shifter_carry = (operand >> 31) & 0x1; \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_R(NAME, BODY) \
void _instruction_ ## NAME ## _R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint32_t operand = rm; \
    cpu->shifter_carry = cpu->cpsr.c; \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_I(NAME, BODY) \
void _instruction_ ## NAME ## _LSL_I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else {\
        operand = _lsl_shift(operand, shift_imm); \
        cpu->shifter_carry = (rm >> (32 - shift_imm)) & 0x1; \
    } \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSL_R(NAME, BODY) \
void _instruction_ ## NAME ## _LSL_R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = _lsl_shift(rm, rs); \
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
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_I(NAME, BODY) \
void _instruction_ ## NAME ## _LSR_I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) { \
        operand = 0; \
        cpu->shifter_carry = ((rm >> 31) & 0x1); \
    } \
    else {\
        operand = _lsr_shift(operand, shift_imm); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_LSR_R(NAME, BODY) \
void _instruction_ ## NAME ## _LSR_R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = _lsr_shift(rm, rs); \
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
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_I(NAME, BODY) \
void _instruction_ ## NAME ## _ASR_I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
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
        operand = _asr_shift(operand, shift_imm); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ASR_R(NAME, BODY) \
void _instruction_ ## NAME ## _ASR_R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if (rs < 32) { \
        operand = _asr_shift(rm, rs); \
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
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_I(NAME, BODY) \
void _instruction_ ## NAME ## _ROR_I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t shift_imm = ((ins >> 7) & 0x1F); \
    uint32_t operand = rm; \
    if (shift_imm == 0) { /* RXX */\
        uint32_t operand = (cpu->cpsr.c << 31) | (rm >> 1); \
        cpu->shifter_carry = rm & 1; \
    } else {\
        operand = _ror_shift(operand, shift_imm); \
        cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
    } \
    BODY \
}


#define DEFINE_DATA_PROCESSING_INSTRUCTION_ROR_R(NAME, BODY) \
void _instruction_ ## NAME ## _ROR_R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    uint32_t rm = readRegister(cpu, (ins & 0xF)); \
    uint8_t rs = readRegister(cpu, ((ins >> 8) & 0xF)); \
    uint32_t operand = rm; \
    if (rs == 0) \
        cpu->shifter_carry = cpu->cpsr.c; \
    else if ( (rs & 0x1F) == 0) { \
        cpu->shifter_carry = ((rm >> 31) & 0x1); \
    } else { \
        operand = _ror_shift(rm, (rs & 0x1F) ); \
        cpu->shifter_carry = (rm >> ((rs & 0x1F) - 1)) & 0x1; \
    } \
    BODY \
}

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

/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// 





