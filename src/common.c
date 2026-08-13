#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <common.h>



uint32_t _ror_shift(uint32_t value, uint8_t shift) {
    shift &= 31; // keep it in the range 0–31

    if (shift == 0)
        return value;

    return (value >> shift) | (value << (32 - shift));
}

uint32_t _lsl_shift(uint32_t value, uint8_t shift) {
    return value << shift;
}

uint32_t _lsr_shift(uint32_t value, uint8_t shift) {
    return value >> shift;
}

uint32_t _asr_shift(int32_t value, uint8_t shift) {
    if (value >= 0) {
        return value >> shift;
    }
    // Flip bits, shift logically, flip back to preserve sign extension
    return ~(~value >> shift);
}


int init_memory_region(MemoryRegion *memRegion, uint32_t size, const char* name) {
    memRegion->mem = calloc(0, size);
    if (memRegion == NULL) {
        perror("init_memory_region failed\n");
        return -1;
    }
    memRegion->size = size;
    snprintf(memRegion->name, sizeof(memRegion->name), "%s", name);

    return 0;
}

void free_memory_region(MemoryRegion *memRegion) {
    free(memRegion->mem);
}
