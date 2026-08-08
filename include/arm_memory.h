#pragma once

#include <stdint.h>

struct Cpu;

// const int GBA_MEM_SIZE = 1024 * 400; // not the real gba size

// Memory map base addresses
enum {
    BIOS_BASE = 0x0,
    WRAM_ON_BOARD_BASE = 0x02000000,
    WRAM_ON_CHIP_BASE = 0x03000000,
    IO_REG_BASE = 0x04000000,
    PALETTE_RAM_BASE = 0x05000000,
    VRAM_BASE = 0x06000000,
    OAM_BASE = 0x07000000,
    GAME_PAK_FLASH_BASE_0 = 0x08000000,
    GAME_PAK_FLASH_BASE_1 = 0x0A000000,
    GAME_PAK_FLASH_BASE_2 = 0x0C000000,
    GAME_PAK_SRAM_BASE = 0x0E000000,
};

// i/o register addr
enum {
    DISPCNT = 0x04000000,
    DISPSTAT = 0x04000004,
    VCOUNT = 0x04000006, // vertical counter (ly)
    BG0CNT= 0x04000008,
    BG1CNT= 0x0400000A,
    BG2CNT= 0x0400000C,
    BG3CNT= 0x0400000E,

    BG0HOFS= 0x04000010,
    BG0VOFS = 0x04000012,
    BG1HOFS = 0x04000014,
    BG1VOFS = 0x04000016,
    BG2HOFS = 0x04000018,
    BG2VOFS = 0x0400001A,
    BG3HOFS = 0x0400001C,
    BG3VOFS = 0x0400001E,
};

// memory regions
enum {
    BIOS_ROM = 0,
    WRAM_32  = 1,
    IO = 2,
    OAM = 3,
    WRAM_256 = 4,
    PALETTE_RAM = 5,
    VRAM  = 6,
    GAME_PAK_ROM = 7,
    GAME_PAK_FLASH = 8,
    GAME_PAK_SRAM = 9,
};


typedef struct Memory Memory;

struct Memory {
    uint8_t memory_region;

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
