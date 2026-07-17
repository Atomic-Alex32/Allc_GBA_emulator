#ifndef ARM7_H
#define ARM7_H

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>



typedef enum ProcessorMode : uint8_t {
// priviledge modes
  USR = 0,
  SYS,
// exception handler modes. These are also priviledged, meaning they have full access to resources and can change modes at will.
  FIQ,
  IRQ,
  SVC,

  ABT,
  UND,
} ProcessorMode;


typedef enum {
 USR_MODE = 0b10000,
 FIQ_MODE = 0b10001,
 IRQ_MODE = 0b10010,
 SVC_MODE = 0b10011,
 ABT_MODE = 0b10111,
 UND_MODE = 0b11011,
 SYS_MODE = 0b11111,
} PriviledgeMode;


typedef enum {
    THUMB_MODE,
    ARM_MODE,
} ExecutionMode;




union PSR { // special processor state register
    struct {
		unsigned priv : 5;
		unsigned t : 1;
		unsigned f : 1;
		unsigned i : 1;
		unsigned unused : 20;
		unsigned v : 1;
		unsigned c : 1;
		unsigned z : 1;
		unsigned n : 1;
	};

	struct {
		uint8_t control;
		uint8_t extension;
		uint8_t status;
		uint8_t flags;
    };

    uint32_t packed;
};


enum {
    FIQ_BANK = 0,
    IRQ_BANK = 1,
    SVC_BANK = 2,
    ABT_BANK = 3,
    UND_BANK = 4,
};

/* The CPU abstraction
 *
 * Contains a total of 17 registers at any given time. 13 are 
 * general purpose registers, the other 4 are special registe
 * -rs. 16 of the registers can be directly accessed, but the 
 * cpsr (carry register) is accessed in different ways I wo-
 * n't explain here. Some of the 16 available are banked re-
 * gisters, meaning that they are swapped out depending on 
 * the processor mode the CPU is currently in.
 *
 * */
typedef struct arm7_cpu {
// general purpose registers
    uint32_t r[16];
    union PSR cpsr;

    PriviledgeMode priviledgeMode;

// banked registers for each exception mode
    uint32_t bankedRegisters[5][7];
    union PSR spsr[5];
    
} arm7_cpu;


#define ARM_SP 13
#define ARM_LR 14
#define ARM_PC 15

uint32_t get_register(arm7_cpu *cpu, uint8_t rd);


typedef enum {
    CLASS_UNKNOWN,

    CLASS_DATA_PROCESSING,
    CLASS_MULTIPLY,
    CLASS_SINGLE_DATA_TRANSFER,
    CLASS_BLOCK_DATA_TRANSFER,
    CLASS_BRANCH,
    CLASS_COPROCESSOR,
    CLASS_SOFTWARE_INTERRUPT
} InstructionClass;


typedef enum {
    LSL_IMM = 0,
    LSR_IMM,
    LSL_REG,
    LSR_REG,
    ASR_IMM,
    ASR_REG,
    ROR_IMM,
    ROR_REG,
    ROR_EXD,

    NO_SHIFT,
} ShiftType;


union ArmOperand {
    struct {
        uint8_t rm;
        uint8_t shiftOp;
        union {
            uint8_t shift_reg;
            uint8_t shift_imm;
            uint8_t psrbits;
        };

    };
    uint32_t immediate;
};

typedef struct {
    union {
        uint8_t immed_8;
        uint8_t rm;
    };
    uint8_t shift_number;
    ShiftType shiftType;
    bool immediate;
} DPdecode;

typedef struct {
    uint8_t rm, rs; // first value to be multipled, other holds the value to be multipled with rm
} MULTdecode;


typedef struct {
    ShiftType shiftType;
    uint8_t shift_number;
    uint8_t rm;
    bool immediate;
} SDTdecode;


typedef struct {
    uint8_t cond;
    InstructionClass instructionClass;
    uint8_t opcode;
    uint8_t rn;
    uint8_t rd;
    bool s_bit;

    union {
        DPdecode dpdecode;
        MULTdecode multdecode;
        SDTdecode sdtdecode;
    };

} ARMInstruction;


void init_arm7_cpu(arm7_cpu *cpu);


#define ARM_INSTRUCTION_SIZE 4   // bytes
#define THUMB_INSTRUCTION_SIZE 2 // bytes

void increment_pc(arm7_cpu *cpu);


uint32_t fetch32_next_instruction(arm7_cpu *cpu, uint8_t *memory);


// rotates the value by a rotation amount
static inline uint32_t ror32(uint32_t value, unsigned int amount);

uint32_t decode_arm_imm(uint8_t immed_8, uint8_t immed_rotate);

// source to extract bit range, bit number (inclusive), amount of bits to
// extract (in binary)
#define BIT_RANGE(src, N, S) ((src >> N) & S)

// instruction class tests
#define CLASS_SOFTWARE_INTERUPT_TEST(instr) (BIT_RANGE(instr, 24, 0xF) == 0xF)
#define CLASS_BRANCH_TEST(instr) (BIT_RANGE(instruction, 25, 0x7) & 0b101)
#define CLASS_COPROCESSOR_TEST(instr) (BIT_RANGE(instruction, 24, 0xF) & 0b1110)
#define CLASS_SINGLE_DATA_TRANSFER_TEST(instr) (BIT_RANGE(instruction, 26, 0b11) & 0b01)
#define CLASS_BLOCK_DATA_TRANSFER_TEST(instr) (BIT_RANGE(instruction, 25, 0x7) & 0b100)
#define CLASS_DATA_PROCESSING_TEST(instr) (BIT_RANGE(instruction, 26, 0b11) == 0b00)
#define CLASS_MULTIPLY_TEST(instr) ((BIT_RANGE(instruction, 24, 0xF) & 0) && BIT_RANGE(instruction, 4, 0xF) & 0b1001)

// addresing mode tests
#define ADDRMODE_NO_SHIFT_TEST(instr) (BIT_RANGE(instruction, 4, 0xFF) == 0)
#define ADDRMODE_LSL_IMM_TEST(instr) (BIT_RANGE(instruction, 4, 0x7) == 0b000)
#define ADDRMODE_LSL_REG_TEST(instr) (BIT_RANGE(instruction, 4, 0xF) == 0x1)
#define ADDRMODE_LSR_IMM_TEST(instr) (BIT_RANGE(instruction, 4, 0x7) == 0b010)
#define ADDRMODE_LSR_REG_TEST(instr) (BIT_RANGE(instruction, 4, 0xF) == 0x3)
#define ADDRMODE_ASR_IMM_TEST(instr) (BIT_RANGE(instruction, 4, 0x7) == 0b100)
#define ADDRMODE_ASR_REG_TEST(instr) (BIT_RANGE(instruction, 4, 0xF) == 0b0101)
#define ADDRMODE_ROR_IMM_OR_EXD_TEST(instr) (BIT_RANGE(instruction, 4, 0x7) == 0b110)
#define ADDRMODE_ROR_REG_TEST(instr) (BIT_RANGE(instruction, 4, 0xF) == 0b0111)


ARMInstruction decode_next_instruction(arm7_cpu *cpu, uint32_t instruction);


#endif
