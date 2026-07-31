#pragma once

#include <stdint.h>

struct Cpu;

// const int GBA_MEM_SIZE = 1024 * 400; // not the real gba size

typedef struct Memory Memory;

struct Memory {
    uint8_t *mem;
    uint32_t size;

    uint32_t (*fetch32_instruction)(Memory* self, struct Cpu *cpu);
    uint16_t (*fetch16_instruction)(Memory* self, struct Cpu *cpu);

    uint32_t (*read32)(Memory* self, uint32_t addr);
    uint16_t (*read16)(Memory* self, uint32_t addr);
    uint8_t (*read8)(Memory* self, uint32_t addr);

    void (*store32)(Memory *memory, const uint32_t value, uint16_t addr);
};

void init_memory(Memory *memory);


// functions that will be 
