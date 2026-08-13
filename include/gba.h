#pragma once

#include <graphics.h>
#include <common.h>



typedef struct {
    MemoryRegion bios;
        
    LCDController lcdcontroller; 

    MemoryRegion iwram;
    MemoryRegion wram_on_board;
    MemoryRegion wram_on_chip;
} GBA;

int init_gba(GBA *gba);
