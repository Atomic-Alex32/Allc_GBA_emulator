#ifndef ARM7_H
#define ARM7_H

#include <stdint.h>
#include <stdbool.h>
#include <sys/types.h>

#include <arm_memory.h>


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


enum {
    ARM_SP = 13,
    ARM_LR = 14,
    ARM_PC = 15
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
typedef struct Cpu {
// general purpose registers
    uint32_t r[16];
    union PSR cpsr;

    PriviledgeMode priviledgeMode;
    ExecutionMode executionMode;

    bool shifter_carry;

// banked registers for each exception mode
    uint32_t bankedRegisters[5][7];
    union PSR spsr[5];

    Memory memory;

    uint32_t prefetchIns[2];
} Cpu;


void init_Cpu(Cpu *cpu);
int cpu_step(Cpu *cpu);
void increment_pc(Cpu *cpu);
uint32_t readRegister(Cpu *cpu, uint8_t rd);
int writeRegister(Cpu *cpu, uint8_t rd, uint32_t value);
uint32_t getSPSR(Cpu *cpu);
void setPriviledgeMode(Cpu *cpu);


#define ARM_INSTRUCTION_SIZE 4   // bytes
#define THUMB_INSTRUCTION_SIZE 2 // bytes














#endif
