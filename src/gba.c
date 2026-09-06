#include <fcntl.h>
#include <assert.h>
#include <stdlib.h>

#include <core/common.h>
#include <gba.h>

int init_GBA(GBA *gba, const char* bios_path) {
    assert(init_memory_region(&gba->bios, BIOS_ROM_SIZE, "bios") == 0);
    // assert(init_memory_region(&gba->iwram, IWRAM_SIZE, "iwram") == 0);
    assert(init_memory_region(&gba->wram, WRAM_SIZE, "wram") == 0);
    assert(init_memory_region(&gba->gamePakRom0, GAME_PAK_ROM0_SIZE, "game PAK rom") == 0);
    assert(init_memory_region(&gba->gamePakRom1, GAME_PAK_ROM1_SIZE, "game PAK rom") == 0);
    assert(init_memory_region(&gba->gamePakRom2, GAME_PAK_ROM2_SIZE, "game PAK rom") == 0);

    init_LCDController(&gba->lcdcontroller);
    init_Cpu(&gba->cpu);

    if (load_BiosRom(gba, bios_path) != 0)
        return -1;

    return 0;
}
 
void destroy_GBA(GBA *gba) {
    free_memory_region(&gba->bios);
    // free_memory_region(&gba->iwram);
    free_memory_region(&gba->wram);
    free_memory_region(&gba->gamePakRom0);
    free_memory_region(&gba->gamePakRom1);
    free_memory_region(&gba->gamePakRom2);

    destroy_LCDController(&gba->lcdcontroller);
}

int load_BiosRom(GBA *gba, const char* filepath) {
    FILE* biosFile = fopen(filepath, "r");
    if (!biosFile) {
        perror("(load_BiosRom) fopen");
        fclose(biosFile);
        return -1;
    }

    int read = fread(gba->bios.mem, 1, BIOS_ROM_SIZE, biosFile);
    if (read < BIOS_ROM_SIZE) {
        perror("(load_BiosRom) fread");
        fclose(biosFile);
        return -1;
    }
    
    fclose(biosFile);
    return 0;
}

