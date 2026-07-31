#pragma once

#include <stdint.h>

#include <arm7.h>
#include <isa.h>
#include <common.h>


#define DP_S_BIT(INS) ((INS >> 20) & 0x1) // the s bit in a data processing instruction
#define DP_RD_REG(INS) ((INS >> 12) & 0xF) // the destination register in a data processing instruction
#define DP_RN_REG(INS) ((INS >> 16) & 0xF) // the first operand register in a data processing instruction
#define LDSTR_RN_REG(INS) ((INS >> 16) & 0xF) 
#define LDSTR_RD_REG(INS) ((INS >> 12) & 0xF) 

typedef signed int sint32_t;

/////////////////// TABLE IMPLEMENTATION /////////////////// {

typedef void (*_instructionFunc)(Cpu *cpu, uint32_t ins);
extern _instructionFunc instructionTable[4096];


void init_instruction_table();


static inline uint16_t get_instruction_table_key(const uint32_t instruction) {
    return ((instruction >> 16) & 0xFF0) | ((instruction >> 4) & 0x00F);
}

void register_instruction(uint16_t mask, uint16_t value, _instructionFunc fn);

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
        operand = (cpu->cpsr.c << 31) | (rm >> 1); \
        cpu->shifter_carry = rm & 1; \
    } else { \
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

/////////////////// DATA PROCESSING INSTRUCTIONS DEFINITION /////////////////// {

/* Load instructions load a single value from memory and write it to a general-purpose register.
Store instructions read a value from a general-purpose register and store it to memory. */
/////////////////// SINGLE LOAD AND STORE INSTRUCTIONS DEFINITION /////////////////// 

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_I(NAME, BODY) \
void _instruction_ ## NAME ## _I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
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
}

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_R(NAME, BODY) \
void _instruction_ ## NAME ## _R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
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
                index = _lsl_shift(index, shift_imm); \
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
                index = _lsr_shift(index, shift_imm); \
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
                index = _asr_shift(index, shift_imm); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = _ror_shift(index, shift_imm); \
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
}

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_I(NAME, BODY) \
void _instruction_ ## NAME ## PREIND_I (Cpu *cpu, uint32_t ins) { \
    uint32_t offset_12 = (ins & 0xFFF); \
\
    bool u = (ins >> 23) & 0x1; \
    uint8_t rn = LDSTR_RN_REG(ins); \
    uint32_t rn_val = readRegister(cpu, rn); \
    uint32_t address; \
    if (u == 1) \
        address = rn_val + offset_12; \
    else \
        address = rn_val - offset_12; \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    writeRegister(cpu, rn, address); \
    BODY \
}

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_PREIND_R(NAME, BODY) \
void _instruction_ ## NAME ## PREIND_R (Cpu *cpu, uint32_t ins) { \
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
                index = _lsl_shift(index, shift_imm); \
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
                index = _lsr_shift(index, shift_imm); \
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
                index = _asr_shift(index, shift_imm); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = _ror_shift(index, shift_imm); \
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
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    writeRegister(cpu, rn, address); \
    BODY \
}

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_I(NAME, BODY) \
void _instruction_ ## NAME ## POSTIND_I (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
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
}

#define DEFINE_SINGLE_LOAD_AND_STORE_INSTRUCTION_POSTIND_R(NAME, BODY) \
void _instruction_ ## NAME ## POSTIND_R (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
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
                index = _lsl_shift(index, shift_imm); \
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
                index = _lsr_shift(index, shift_imm); \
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
                index = _asr_shift(index, shift_imm); \
                cpu->shifter_carry = (rm >> (shift_imm - 1)) & 0x1; \
            } \
            break; \
/* ROR or RXX */ \
        case 0b11: \
            if (shift_imm == 0) { /* RXX */\
                index = (cpu->cpsr.c << 31) | (rm >> 1); \
                cpu->shifter_carry = rm & 1; \
            } else { \
                index = _ror_shift(index, shift_imm); \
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
}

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
void _instruction_ ## NAME (Cpu *cpu, uint32_t ins) { \
    uint8_t cond = ((ins >> 28) & 0xF); \
    if (!check_conditional(cpu, cond)) \
        return; \
    sint32_t signed_imm_24 = ins & 0xFFFFFF; \
    BODY \
}


#define DEFINE_BRANCH_EXCHANGE_INSTRUCTION(NAME, BODY) \
void _instruction_ ## NAME ## (Cpu *cpu, uint32_t ins) { \
}

/////////////////// BRANCH INSTRUCTIONS DEFINITION ///////////////////  }


void uselessfunction(Cpu *cpu, uint32_t ins) {}



