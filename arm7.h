#ifndef ARM7_H
#define ARM7_H

#include <cstring>
#include <iso646.h>
#include <stdint.h>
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


typedef struct {
    void *bank;
    size_t size;
} RegBank32;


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

    union {

        struct {
            uint32_t r[17];
        };
        struct {
            uint32_t reg[13];
            // special registers used for program state
            uint32_t sp;
            uint32_t lr;
            uint32_t pc;
            uint32_t cpsr;
        };
    }; // general purpose registers
    struct {
        uint32_t fiq_r[5];
        uint32_t sp;
        uint32_t lr;
        uint32_t spsr;
    } FiqBank;
    struct {
        uint32_t sp;
        uint32_t lr;
        uint32_t spsr;
    } SupervisorBank;
    struct {
        uint32_t sp;
        uint32_t lr;
        uint32_t spsr;
    } AbortBank;
    struct {
        uint32_t sp;
        uint32_t lr;
        uint32_t spsr;
    } InterruptBank;
    struct {
        uint32_t sp;
        uint32_t lr;
        uint32_t spsr;
    } UndefinedBank;

} arm7_cpu;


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
        SDTdecode stddecode;
    };

} DecodeInstruction;

void init_arm7_cpu(arm7_cpu *cpu) {
    memset(cpu, 0, sizeof(arm7_cpu));
    cpsr
}

#define ARM_INSTRUCTION_SIZE 4   // bytes
#define THUMB_INSTRUCTION_SIZE 2 // bytes

void increment_pc(arm7_cpu *cpu) { cpu->pc += ARM_INSTRUCTION_SIZE; }

/* each instruction has 32 bits, with the first 4 bits being conditional
 * bits, which control whether or not the instruction runs depending
 * on a condition (15 different conditional options available). The next
 * 4 bytes are the opcode bytes specifying which type of instruction it is.
 *
 *
 * */
uint8_t memory[4096];

uint32_t fetch32_next_instruction(arm7_cpu *cpu, uint8_t *memory) {
    return (uint32_t)memory[cpu->pc] | ((uint32_t)memory[cpu->pc + 1] << 8) |
    ((uint32_t)memory[cpu->pc + 2] << 16) |
    ((uint32_t)memory[cpu->pc + 3] << 24);
}

// rotates the value by a rotation amount
static inline uint32_t ror32(uint32_t value, unsigned int amount) {
    amount &= 31; // keep it in the range 0–31

    if (amount == 0)
        return value;

    return (value >> amount) | (value << (32 - amount));
}

uint32_t decode_arm_imm(uint8_t immed_8, uint8_t immed_rotate) {
    return ror32((uint32_t)immed_8, immed_rotate * 2);
}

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



DecodeInstruction decode_next_instruction(arm7_cpu *cpu, uint8_t *memory) {

    uint32_t instruction = fetch32_next_instruction(cpu, memory);

    DecodeInstruction d = {0};

    d.cond = BIT_RANGE(instruction, 28, 0xF);

    if (CLASS_SOFTWARE_INTERUPT_TEST(instruction)) {
        d.instructionClass = CLASS_SOFTWARE_INTERRUPT;

    } else if (CLASS_BRANCH_TEST(instruction) ) {
        d.instructionClass = CLASS_BRANCH;

    } else if (CLASS_COPROCESSOR_TEST(instruction) ) {
        d.instructionClass = CLASS_COPROCESSOR;

    } else if (CLASS_SINGLE_DATA_TRANSFER_TEST(instruction)) {
        d.instructionClass = CLASS_SINGLE_DATA_TRANSFER;
        d.rd = BIT_RANGE(instruction, 12, 0xF);
        d.rn = BIT_RANGE(instruction, 16, 0xF);

    } else if (CLASS_BLOCK_DATA_TRANSFER_TEST(instruction) ) {
        d.instructionClass = CLASS_BLOCK_DATA_TRANSFER;

    } else if (CLASS_DATA_PROCESSING_TEST(instruction) ) { // data-processing OR multiply


        if (CLASS_MULTIPLY_TEST(instruction)) { // check if multipy instruction
            d.instructionClass = CLASS_MULTIPLY; 
// MUL, MULS, MLA, MLAS, UMULL, UMULLS, UMLAL, UMLALS, SMULL, SMULLS, SMLAL, SMLALS instructions
            d.rd = BIT_RANGE(instruction, 16, 0xF);
            d.rn = BIT_RANGE(instruction, 12, 0xF);
            d.multdecode.rm = BIT_RANGE(instruction, 0, 0xF);
            d.multdecode.rs = BIT_RANGE(instruction, 8, 0xF);


        } else { // check for addressing modes
            d.instructionClass = CLASS_DATA_PROCESSING;
            d.rd = BIT_RANGE(instruction, 12, 0xF);
            d.rn = BIT_RANGE(instruction, 16, 0xF);

            if ((d.dpdecode.immediate = BIT_RANGE(instruction, 25, 1)) ==
                1) { // first check for immediate mode
                d.dpdecode.shiftType = ROR_IMM;
                d.dpdecode.immed_8 = BIT_RANGE(instruction, 0, 0xFF);
                d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF);
            } else { // it is a register based shifter operand

                if (BIT_RANGE(instruction, 4, 0xFF) == 0) {
                    d.dpdecode.shiftType = NO_SHIFT;

                } else if (BIT_RANGE(instruction, 4, 0x7) == 0b000) {
                    d.dpdecode.shiftType = LSL_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (BIT_RANGE(instruction, 4, 0xF) == 0x1) {
                    d.dpdecode.shiftType = LSL_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); 

                } else if (BIT_RANGE(instruction, 4, 0x7) == 0b010) {
                    d.dpdecode.shiftType = LSR_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (BIT_RANGE(instruction, 4, 0xF) == 0x3) {
                    d.dpdecode.shiftType = LSR_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); // Rs

                } else if (BIT_RANGE(instruction, 4, 0x7) == 0b100) {
                    d.dpdecode.shiftType = ASR_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (BIT_RANGE(instruction, 4, 0xF) == 0b0101) {
                    d.dpdecode.shiftType = ASR_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); 
                    
                } else if (BIT_RANGE(instruction, 4, 0x7) == 0b110) { // This addressing mode can also be ROR_EXD
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 
                    if (d.dpdecode.shift_number == 0) {
                        d.dpdecode.shiftType = ROR_EXD;
                        // carry bit must be set when reading the instruction.
                    } else {
                        d.dpdecode.shiftType = ROR_IMM; 

                    }

                } else if (BIT_RANGE(instruction, 4, 0xF) == 0b0111) {
                    d.dpdecode.shiftType = ROR_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); 
                }
                    


                d.dpdecode.rm = BIT_RANGE(instruction, 0, 0xF); // shift_operand register
            }
        }

    } else {
        // undefined instruction

        d.instructionClass = CLASS_UNKNOWN;
    }

    return d;
}

#endif
