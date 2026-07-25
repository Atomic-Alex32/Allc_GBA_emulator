
#include <stdint.h>
#include <string.h>

#include <arm7.h>
#include <isa.h>

/* CPU Related functions */
void init_cpu(Cpu *cpu) {
    memset(cpu, 0, sizeof(Cpu));
}


uint32_t readRegister(Cpu *cpu, uint8_t rd) {
    if (rd > 15)
        return 0;

    if (rd <= 7 || rd == 15 || cpu->priviledgeMode == USR_MODE || cpu->priviledgeMode == SYS_MODE) 
        return cpu->r[rd];

    if (cpu->priviledgeMode == FIQ_MODE) {
        return cpu->bankedRegisters[FIQ_BANK][rd-8];

    } else {
        uint8_t bank;

        switch (cpu->priviledgeMode) {
            case IRQ_MODE: bank = IRQ_BANK; break; 
            case SVC_MODE: bank = SVC_BANK; break; 
            case ABT_MODE: bank = ABT_BANK; break; 
            case UND_MODE: bank = UND_BANK; break; 
            default:
                return 0;
        }

        if (rd == ARM_LR || rd == ARM_SP) 
            return cpu->bankedRegisters[bank][rd-8];
        else 
        return cpu->r[rd];
    }
}

/* 
 *
 * 
 */
int writeRegister(Cpu *cpu, uint8_t rd, uint32_t value) {
    if (rd > 15)
        return -1; // write failed

    if (rd <= 7 || rd == 15 || cpu->priviledgeMode == USR_MODE || cpu->priviledgeMode == SYS_MODE) {
        cpu->r[rd] = value;

    } else if (cpu->priviledgeMode == FIQ_MODE) {
        cpu->bankedRegisters[FIQ_BANK][rd-8] = value;

    } else {
        uint8_t bank;

        switch (cpu->priviledgeMode) {
            case IRQ_MODE: bank = IRQ_BANK; break; 
            case SVC_MODE: bank = SVC_BANK; break; 
            case ABT_MODE: bank = ABT_BANK; break; 
            case UND_MODE: bank = UND_BANK; break; 
            default:
                return -1;
        }

        if (rd == ARM_LR || rd == ARM_SP) 
            cpu->bankedRegisters[bank][rd-8] = value;
        else 
            cpu->r[rd-8] = value;

    }
    return 0;
}


uint32_t getSPSR(Cpu *cpu) {

    switch (cpu->priviledgeMode) {
        case FIQ_MODE: return cpu->spsr[FIQ_BANK].packed;
        case IRQ_MODE: return cpu->spsr[IRQ_BANK].packed;
        case SVC_MODE: return cpu->spsr[SVC_BANK].packed;
        case ABT_MODE: return cpu->spsr[ABT_BANK].packed;
        case UND_MODE: return cpu->spsr[UND_BANK].packed;
        default:
            return cpu->cpsr.packed;
    }
}


void increment_pc(Cpu *cpu) { 
    if (cpu->executionMode == THUMB_MODE) cpu->r[ARM_PC] += ARM_INSTRUCTION_SIZE; 
    else if (cpu->executionMode == ARM_MODE) cpu->r[ARM_PC] += THUMB_INSTRUCTION_SIZE; 
    // failed.
    return;
}


uint32_t fetch32_next_instruction(Cpu *cpu, uint8_t *memory) {
    uint32_t pc = readRegister(cpu, ARM_PC);
    return (uint32_t)memory[pc] | 
           ((uint32_t)memory[pc + 1] << 8) |
           ((uint32_t)memory[pc + 2] << 16) |
           ((uint32_t)memory[pc + 3] << 24);
}


uint16_t fetch16_next_instruction(Cpu *cpu, uint8_t *memory) {
    uint32_t pc = readRegister(cpu, ARM_PC);

    return (uint16_t)memory[pc] | 
           ((uint16_t)memory[pc + 1] << 8);
}




// returns the number of cycles the cpu went through during fetch/decode/execution
int cpu_step(Cpu *cpu) {
    if (cpu->executionMode == THUMB_MODE) {
// thumb mode fetch/decode/execution
    } else { // ARM 
        uint32_t instruction = readRegister(cpu, ARM_PC);
        _instructionFunc instructionFunction = instructionTable[INSTRUCTION_TABLE_KEY(instruction)];
        instructionFunction(cpu, instruction);
    }
    return 0; // must return the number of cycles executed by the cpu in this step!
}














