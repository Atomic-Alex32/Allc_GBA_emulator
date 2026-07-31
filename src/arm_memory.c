#include <arm7.h>
#include <arm_memory.h>

#include <stdint.h>
#include <stdlib.h>


uint16_t _fetch16_instruction(Memory* self, Cpu *cpu) {
    uint32_t pc = readRegister(cpu, ARM_PC);
    uint16_t instruction =
        ((uint32_t)self->mem[pc]) |
        ((uint32_t)self->mem[pc]) << 8;
    increment_pc(cpu);
    return instruction;
}

uint32_t _fetch32_instruction(Memory* self, Cpu *cpu) {
    uint32_t pc = readRegister(cpu, ARM_PC);
    uint32_t instruction =
        ((uint32_t)self->mem[pc]) |
        ((uint32_t)self->mem[pc+1]) << 8 |
        ((uint32_t)self->mem[pc+2]) << 16 |
        ((uint32_t)self->mem[pc+3]) << 24;
    increment_pc(cpu);
    return instruction;
}


uint32_t _read32(Memory* self, uint32_t addr) {
    // cycles increment
    return ((uint32_t)self->mem[addr]) |
           ((uint32_t)self->mem[addr+1] << 8 )  |
           ((uint32_t)self->mem[addr+2] << 16)  |
           ((uint32_t)self->mem[addr+3] << 24) ;
}


uint16_t _read16(Memory* self, uint32_t addr) {
    // cycles increment
    return ((uint32_t)self->mem[addr]) |
           ((uint32_t)self->mem[addr]) << 8;
}


uint8_t _read8(Memory* self, uint32_t addr) {
    return self->mem[addr];
}


void _store32(Memory *memory, const uint32_t value, uint16_t addr) {
    memory->mem[addr] = (uint8_t)(value);
    memory->mem[addr+1] = (uint8_t)(value >> 8);
    memory->mem[addr+2] = (uint8_t)(value >> 16);
    memory->mem[addr+3] = (uint8_t)(value >> 24);
}


void init_memory(Memory *memory) {
    memory->mem = calloc(1024, 1);
    memory->size = 1024;

    memory->fetch16_instruction = _fetch16_instruction;
    memory->fetch32_instruction = _fetch32_instruction;

    memory->read32 = _read32;
    memory->read16 = _read16;
    memory->read8 = _read8;

    memory->store32 = _store32;
}




void _store16() {
    
}

void _store8(Memory* self, uint8_t value) {

}


