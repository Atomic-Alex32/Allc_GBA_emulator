
#include <stdint.h>
#include <string.h>
#include <stdio.h>

#include <arm7.h>
#include <isa.h>
#include <bus.h>


/* CPU Related functions */
void init_Cpu(Cpu *cpu) {
    memset(cpu, 0, sizeof(Cpu));
    cpu->cycles = 1;
    cpu->priviledgeMode = SYS_MODE;
    cpu->executionMode = ARM_MODE;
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
    if (cpu->executionMode == THUMB_MODE) cpu->r[ARM_PC] += THUMB_INSTRUCTION_SIZE; // ARM mode
    else cpu->r[ARM_PC] += ARM_INSTRUCTION_SIZE; // ARM mode
    // failed.
    return;
}





// ticks the cpu just once
void cpu_tick(Cpu *cpu) {
    cpu->cycles--;

    if (cpu->cycles <= 0) {
        if (cpu->executionMode == THUMB_MODE) {
            if (cpu->prefetch) {
                cpu->prefetchIns[0] = FetchInstructionTHUMB(cpu, cpu->r[ARM_PC]+2, &cpu->cycles);
                cpu->prefetchIns[1] = FetchInstructionTHUMB(cpu, cpu->r[ARM_PC]+4, &cpu->cycles);
            }
            // thumb mode fetch/decode/execution
        } else { // ARM mode
            if (cpu->prefetch) {
                cpu->prefetchIns[0] = FetchInstructionARM(cpu, cpu->r[ARM_PC]+4, &cpu->cycles);
                cpu->prefetchIns[1] = FetchInstructionARM(cpu, cpu->r[ARM_PC]+8, &cpu->cycles);
                cpu->prefetch = false;
            }
            uint32_t instruction = cpu->prefetchIns[0];
            instructionFunc instructionFunction = instructionTable[get_instruction_table_key(instruction)];
            if (!instructionFunction) {
                fprintf(stderr, "Undefined instruction | Opcode: %b\n", instruction);
            }
            instructionFunction(cpu, instruction);
        }
    }
}






