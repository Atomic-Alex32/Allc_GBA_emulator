#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <common.h>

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


int init_memory_region(MemoryRegion *memRegion, uint32_t size, const char* name) {
    memRegion->mem = calloc(0, size);
    if (memRegion == NULL) {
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
