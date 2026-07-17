
#include <stdint.h>
#include <string.h>

#include <arm7.h>

void init_arm7_cpu(arm7_cpu *cpu) {
    memset(cpu, 0, sizeof(arm7_cpu));
}


uint32_t get_register(arm7_cpu *cpu, uint8_t rd) {
    if (rd > 15)
        return NULL;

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
                return NULL;
        }

        if (rd == ARM_LR || rd == ARM_SP) 
            return cpu->bankedRegisters[bank][rd-8];
        else 
        return cpu->r[rd];
    }
}


void increment_pc(arm7_cpu *cpu) { cpu->r[ARM_PC] += ARM_INSTRUCTION_SIZE; }


uint32_t fetch32_next_instruction(arm7_cpu *cpu, uint8_t *memory) {
    uint32_t pc = get_register(cpu, ARM_PC);
    return (uint32_t)memory[pc] | 
           ((uint32_t)memory[pc + 1] << 8) |
           ((uint32_t)memory[pc + 2] << 16) |
           ((uint32_t)memory[pc + 3] << 24);
}


uint16_t fetch16_next_instruction(arm7_cpu *cpu, uint8_t *memory) {
    uint32_t pc = get_register(cpu, ARM_PC);

    return (uint16_t)memory[pc] | 
           ((uint16_t)memory[pc + 1] << 8);
}


static inline uint32_t ror32(uint32_t value, unsigned int amount) {
    amount &= 31; // keep it in the range 0–31

    if (amount == 0)
        return value;

    return (value >> amount) | (value << (32 - amount));
}


uint32_t decode_arm_imm(uint8_t immed_8, uint8_t immed_rotate) {
    return ror32((uint32_t)immed_8, immed_rotate * 2);
}



ARMInstruction decode_next_instruction(arm7_cpu *cpu, uint32_t instruction) {

    ARMInstruction d = {0};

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
        d.s_bit = BIT_RANGE(instruction, 20, 0x1);

        if (CLASS_MULTIPLY_TEST(instruction)) { // check if multipy instruction
            d.instructionClass = CLASS_MULTIPLY; 
// MUL, MULS, MLA, MLAS, UMULL, UMULLS, UMLAL, UMLALS, SMULL, SMULLS, SMLAL, SMLALS instructions
            d.rn = BIT_RANGE(instruction, 12, 0xF);
            d.rd = BIT_RANGE(instruction, 16, 0xF);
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

                if (ADDRMODE_NO_SHIFT_TEST(instruction)) {
                    d.dpdecode.shiftType = NO_SHIFT;

                } else if (ADDRMODE_LSL_IMM_TEST(instruction)) {
                    d.dpdecode.shiftType = LSL_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (ADDRMODE_LSL_REG_TEST(instruction)) {
                    d.dpdecode.shiftType = LSL_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); 

                } else if (ADDRMODE_LSL_IMM_TEST(instruction)) {
                    d.dpdecode.shiftType = LSR_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (ADDRMODE_LSL_REG_TEST(instruction)) {
                    d.dpdecode.shiftType = LSR_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); // Rs

                } else if (ADDRMODE_ASR_IMM_TEST(instruction)) {
                    d.dpdecode.shiftType = ASR_IMM; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 

                } else if (ADDRMODE_ASR_REG_TEST(instruction)) {
                    d.dpdecode.shiftType = ASR_REG; 
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 8, 0xF); 
                    
                } else if (ADDRMODE_ROR_IMM_OR_EXD_TEST(instruction)) { // This addressing mode can also be ROR_EXD
                    d.dpdecode.shift_number = BIT_RANGE(instruction, 7, 0x1F); 
                    if (d.dpdecode.shift_number == 0) {
                        d.dpdecode.shiftType = ROR_EXD;
                        // carry bit must be set when reading the instruction.
                    } else {
                        d.dpdecode.shiftType = ROR_IMM; 

                    }

                } else if (ADDRMODE_ROR_REG_TEST(instruction)) {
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



void execute_instruction(arm7_cpu *cpu, ARMInstruction instruction) {


    if (instruction.instructionClass == CLASS_DATA_PROCESSING) {

        uint32_t shifter_operand;
        bool carry_out;

        if (instruction.dpdecode.immediate)
            shifter_operand = ror32(instruction.dpdecode.immed_8, instruction.dpdecode.shift_number);
        else {
            uint32_t rm = get_register(cpu, instruction.dpdecode.rm);

            switch (instruction.dpdecode.shiftType) {
                case NO_SHIFT:
                    shifter_operand = rm;
                    carry_out = cpu->cpsr.c;
                    break;
                case LSL_IMM:
                    carry_out = (rm >> (instruction.stddecode.shift_number)) & 1;
                    shifter_operand = rm << instruction.stddecode.shift_number;
                    break;
                case LSL_REG:
                    carry_out = (rm >> (instruction.stddecode.shift_number)) & 1;
                    uint32_t rs = get_register(cpu, instruction.dpdecode.shift_number);
                    shifter_operand = rm << rs; 
                    break;
            }

        }


        switch (instruction.opcode) {
            case 0x0: // and
                break;
            case 0x1: // eor
                break;
            case 0x2: // sub
                break;
            case 0x3: // rsb
                break;
            case 0x4: // add
                break;
            case 0x5: // adc
                break;
            case 0x7: // sbc
                break;
            case 0x8: // tst
                break;
            case 0x9: // teq
                break;
            case 0xA: // cmp
                break;
            case 0xB: // CMN
                break;
            case 0xC: // Orr
                break;
            case 0xD: // mov
                break;
            case 0xE: // bic
                break;
            case 0xF: // mvn
                break;
        }
    }


}
