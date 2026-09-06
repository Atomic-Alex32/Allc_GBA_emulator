#pragma once

#include <gba.h>

struct Config {
    char biosfilepath[128];
};

extern struct Config Settings;


int emu_main(int argc, char *argv[]);
int load_bios(GBA *gba, const char *bios_path);
int load_ROMCartridge(GBA *gba, const char *rom_path);
void emu_loop(GBA *gba);
