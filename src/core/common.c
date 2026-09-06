#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <core/common.h>


uint32_t RORShift(uint32_t value, uint8_t shift, uint32_t *cycleCount) {
    shift &= 31; // keep it in the range 0–31

    if (shift == 0)
        return value;

    (*cycleCount)++;
    return (value >> shift) | (value << (32 - shift));
}

uint32_t LSLShift(uint32_t value, uint8_t shift, uint32_t *cycleCount) {
    if (shift == 0)
        return value;

    (*cycleCount)++;
    return value << shift;
}

uint32_t LSRShift(uint32_t value, uint8_t shift, uint32_t *cycleCount) {
    if (shift == 0)
        return value;

    (*cycleCount)++;
    return value >> shift;
}

uint32_t ASRShift(int32_t value, uint8_t shift, uint32_t *cycleCount) {
    if (value >= 0) {
        return value >> shift;
    }
    // Flip bits, shift logically, flip back to preserve sign extension
    (*cycleCount)++;
    return ~(~value >> shift);
}


// returns 0 on success -1 on failure
int init_memory_region(MemoryRegion *memRegion, uint32_t size, const char* name) {
    assert(memRegion != NULL);
    memRegion->mem = malloc(size);
    if (memRegion->mem == NULL) {
        perror("init_memory_region");
        return -1;
    }
    memRegion->size = size;
    snprintf(memRegion->name, sizeof(memRegion->name), "%s", name);

    return 0;
}

void free_memory_region(MemoryRegion *memRegion) {
    free(memRegion->mem);
}
