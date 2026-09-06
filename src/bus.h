#pragma once

#include <stdint.h>

#include <core/common.h>
#include <gba.h>

/*
 * routes memory access requests to the appropriate places in the GBA struct
 */
typedef struct Bus {
    GBA *gba;

    uint8_t memoryWaitStatesNonseq16[16];
    uint8_t memoryWaitStatesNonseq32[16];
    uint8_t memoryWaitStatesSeq16[16];
    uint8_t memoryWaitStatesSeq32[16];
} Bus;

extern Bus bus;

// the waitstates upon initialization
static const char GBA_BASE_WAITSTATES[16] = { 0, 0, 2, 0, 0, 0, 0, 0, 4, 4, 4, 4, 4, 4, 4 };
static const char GBA_BASE_WAITSTATES_32[16] = { 0, 0, 5, 0, 0, 1, 1, 0, 7, 7, 9, 9, 13, 13, 9 };
static const char GBA_BASE_WAITSTATES_SEQ[16] = { 0, 0, 2, 0, 0, 0, 0, 0, 2, 2, 4, 4, 8, 8, 4 };
static const char GBA_BASE_WAITSTATES_SEQ_32[16] = { 0, 0, 5, 0, 0, 1, 1, 0, 5, 5, 9, 9, 17, 17, 9 };


#define READ32LE(PTR, ADDR) \
value = ((uint32_t)PTR[ADDR]) | \
        ((uint32_t)PTR[ADDR+1] << 8 )  | \
        ((uint32_t)PTR[ADDR+2] << 16)  | \
        ((uint32_t)PTR[ADDR+3] << 24) ;

#define READ16LE(PTR, ADDR) \
    value = ((uint16_t)PTR[ADDR]) | \
            ((uint16_t)PTR[ADDR+1]) << 8; \

#define READ8(PTR, ADDR) \
    value = ((uint8_t)PTR[ADDR]);

#define STR32LE(PTR, ADDR, VALUE) \
    PTR[ADDR] = (uint8_t)(VALUE); \
    PTR[ADDR+1] = (uint8_t)(VALUE >> 8); \
    PTR[ADDR+2] = (uint8_t)(VALUE >> 16); \
    PTR[ADDR+3] = (uint8_t)(VALUE >> 24);

#define STR16LE(PTR, ADDR, VALUE) \
    PTR[ADDR] = (uint8_t)(VALUE); \
    PTR[ADDR+1] = (uint8_t)(VALUE >> 8);

#define STR8(PTR, ADDR, VALUE) \
    PTR[ADDR] = (uint8_t)(VALUE);

uint32_t FetchInstructionARM(Cpu *cpu, uint32_t addr, uint32_t *cyclesCount);
uint16_t FetchInstructionTHUMB(Cpu *cpu, uint32_t addr, uint32_t *cyclesCount);

uint32_t Read32(uint32_t addr, uint32_t *cyclesCount);
uint16_t Read16(uint32_t addr, uint32_t *cyclesCount);
uint8_t  Read8(uint32_t addr, uint32_t *cyclesCount);

void Store32(const uint32_t value, uint32_t addr, uint32_t *cyclesCount);
void Store16(const uint16_t value, uint32_t addr, uint32_t *cyclesCount);
void Store8(const uint8_t value, uint32_t addr, uint32_t *cyclesCount);

void init_bus(GBA *gba);
