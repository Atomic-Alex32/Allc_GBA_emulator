#pragma once

#include <stddef.h>
#include <stdint.h>

// Various size constants.
const size_t k256B = 256;
const size_t k512B = 2 * k256B;
const size_t k1KiB = 2 * k512B;
const size_t k2KiB = 2 * k1KiB;
const size_t k4KiB = 2 * k2KiB;
const size_t k8KiB = 2 * k4KiB;
const size_t k16KiB = 2 * k8KiB;
const size_t k32KiB = 2 * k16KiB;
const size_t k64KiB = 2 * k32KiB;
const size_t k128KiB = 2 * k64KiB;
const size_t k256KiB = 2 * k128KiB;
const size_t k512KiB = 2 * k256KiB;
const size_t k1MiB = 2 * k512KiB;
const size_t k2MiB = 2 * k1MiB;
const size_t k4MiB = 2 * k2MiB;
const size_t k8MiB = 2 * k4MiB;
const size_t k16MiB = 2 * k8MiB;
const size_t k32MiB = 2 * k16MiB;


uint32_t _lsl_shift(uint32_t value, uint8_t shift_imm);

uint32_t _lsr_shift(uint32_t value, uint8_t shift);

uint32_t _asr_shift(int32_t value, uint8_t shift);

uint32_t _ror_shift(uint32_t value, uint8_t shift);


typedef struct {
    char name[8];
    uint8_t *mem;
    uint32_t size;
} MemoryRegion;

int init_memory_region(MemoryRegion *memRegion, uint32_t size, const char* name);
void free_memory_region(MemoryRegion *memRegion);

// Memory map base addresses
enum {
    BIOS_BASE = 0x0,
    WRAM_ON_BOARD_BASE = 0x2000000,
    WRAM_ON_CHIP_BASE = 0x3000000,
    IO_REG_BASE = 0x4000000,
    PALETTE_RAM_BASE = 0x5000000,
    VRAM_BASE = 0x6000000,
    OAM_BASE = 0x7000000,
    GAME_PAK_FLASH_BASE_0 = 0x8000000,
    GAME_PAK_FLASH_BASE_1 = 0xA000000,
    GAME_PAK_FLASH_BASE_2 = 0xC000000,
    GAME_PAK_SRAM_BASE = 0x0E000000,
};

// memory regions
enum {
    BIOS_ROM = 0,
    UNUSED = 1,
    WRAM_256 = 2,
    WRAM_32  = 3,
    IO = 4,
    PALETTE_RAM = 5,
    VRAM  = 6,
    OAM = 7,
    GAME_PAK_ROM0 = 8,
    GAME_PAK_ROM1 = 10,
    GAME_PAK_ROM2 = 12,
    GAME_PAK_SRAM = 14,
    UNDEFINED_REG = 16,
};

// memory region sizes
enum {
    BIOS_ROM_SIZE = k16KiB,
    WRAM_32_SIZE = k32KiB,
    IO_SIZE = 0x3FE,
    OAM_SIZE = k1KiB,
    WRAM_256_SIZE = k2KiB,
    PALETTE_RAM_SIZE = k1KiB,
    VRAM_SIZE = 0x17FFF,
    GAME_PAK_ROM0_SIZE = k32MiB,
    GAME_PAK_ROM1_SIZE = k32MiB,
    GAME_PAK_ROM2_SIZE = k32MiB,
    GAME_PAK_SRAM_SIZE = k64KiB,
};


// LCD i/o register addr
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

