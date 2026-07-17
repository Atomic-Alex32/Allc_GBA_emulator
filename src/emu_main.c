#include <stdbool.h>
#include <stdint.h>

#include <arm7.h>

typedef struct {
    bool paused;
    uint64_t ticks;
} emu_context;



void emu_run(int argc, char *argv[]) {
    arm7_cpu cpu;
    init_arm7_cpu(&cpu);

    while () {

    }
}
