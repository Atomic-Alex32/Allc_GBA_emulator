#pragma once

#include <graphics.h>
#include <common.h>
#include <arm7.h>



typedef struct {
    LCDController lcdcontroller; 
    Cpu cpu;

    MemoryRegion bios;
    MemoryRegion iwram;
    MemoryRegion wram;
    MemoryRegion gamePakRom0;
    MemoryRegion gamePakRom1;
    MemoryRegion gamePakRom2;
} GBA;

int init_GBA(GBA *gba);
int load_BiosRom(GBA *gba, const char* filepath);
