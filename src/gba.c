#include <common.h>
#include <gba.h>

int init_gba(GBA *gba) {
    init_memory_region(&gba->wram_on_board, (32 * 1024), "wram_32");
    init_memory_region(&gba->wram_on_chip, (256 * 1024), "wram_256");

    init_LCDController(&gba->lcdcontroller);

    return 0;
}
