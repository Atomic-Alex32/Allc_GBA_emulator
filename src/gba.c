#include <fcntl.h>

#include <common.h>
#include <gba.h>

int Init_GBA(GBA *gba) {
    init_memory_region(&gba->bios, BIOS_ROM_SIZE, "bios");
    init_memory_region(&gba->iwram, IWRAM_SIZE, "iwram");
    init_memory_region(&gba->wram, WRAM_SIZE, "wram");
    init_memory_region(&gba->gamePakRom0, GAME_PAK_ROM0_SIZE, "game PAK rom");
    init_memory_region(&gba->gamePakRom1, GAME_PAK_ROM1_SIZE, "game PAK rom");
    init_memory_region(&gba->gamePakRom2, GAME_PAK_ROM2_SIZE, "game PAK rom");

    init_LCDController(&gba->lcdcontroller);

    init_Cpu(&gba->cpu);

    return 0;
}
 

int load_BiosRom(GBA *gba, const char* filepath) {
    FILE* biosFile = fopen(filepath, "r");
    if (!biosFile) {
        perror("load_BiosRom: fopen failed\n");
        return -1;
    }

    int read = fread(gba->bios.mem, 1, BIOS_ROM_SIZE, biosFile);
    if (read < BIOS_ROM_SIZE) {
        perror("load_BiosRom: fread failed\n");
        return -1;
    }
    
    fclose(biosFile);
    return 0;
}

void gba_run(GBA *gba);
