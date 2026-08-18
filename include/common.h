#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// Various size constants.
extern const size_t k256B;
extern const size_t k512B;
extern const size_t k1KiB;
extern const size_t k2KiB;
extern const size_t k4KiB;
extern const size_t k8KiB;
extern const size_t k16KiB;
extern const size_t k32KiB;
extern const size_t k64KiB;
extern const size_t k128KiB;
extern const size_t k256KiB;
extern const size_t k512KiB;
extern const size_t k1MiB;
extern const size_t k2MiB;
extern const size_t k4MiB;
extern const size_t k8MiB;
extern const size_t k16MiB;
extern const size_t k32MiB;


uint32_t LSLShift(uint32_t value, uint8_t shift, uint32_t *cycleCount);

uint32_t LSRShift(uint32_t value, uint8_t shift, uint32_t *cycleCount);

uint32_t ASRShift(int32_t value, uint8_t shift, uint32_t *cycleCount);

uint32_t RORShift(uint32_t value, uint8_t shift, uint32_t *cycleCount);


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
    WRAM = 2,
    IWRAM  = 3,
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
#define BIOS_ROM_SIZE k16KiB
#define IWRAM_SIZE k32KiB
#define IO_SIZE 0x3FE
#define OAM_SIZE k1KiB
#define WRAM_SIZE k2KiB
#define PALETTE_RAM_SIZE k1KiB
#define VRAM_SIZE 0x17FFF
#define GAME_PAK_ROM0_SIZE k32MiB
#define GAME_PAK_ROM1_SIZE k32MiB
#define GAME_PAK_ROM2_SIZE k32MiB
#define GAME_PAK_SRAM_SIZE k64KiB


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


// void print_binary(uint32_t num) {
//     // Determine the number of bits in an unsigned int (typically 32)
//     int bits = sizeof(num) * 8; 
//
//     // Start from the Most Significant Bit (MSB) and move to the Least (LSB)
//     for (int i = bits - 1; i >= 0; i--) {
//         // Shift the bit to the 1st position and mask it
//         int bit = (num >> i) & 1;
//         printf("%d", bit);
//
//         // Optional: Add spaces every 4 bits for easier reading
//         if (i % 4 == 0) {
//             printf(" ");
//         }
//     }
//     printf("\n");
// }
