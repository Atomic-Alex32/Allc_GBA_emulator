#pragma once

#include <core/common.h>

#include <memory.h>
#include <graphics/renderer.h>


typedef union {
    struct {
        uint16_t DISPCNT;
        uint16_t green_swap; // unused
        uint16_t DISPSTAT;
        uint16_t VCOUNT; // vertical counter. this doesn't ever go past 227
        uint16_t BGCNT[4];
        struct {
            uint16_t BGHOFS;
            uint16_t BGVOFS;
        } BGScrollOffset[4]; // used only in text modes
        struct {
            uint16_t BGdx;
            uint16_t BGdmx;
            uint16_t BGdy;
            uint16_t BGdmy;
            uint32_t BGReferencePointX;
            uint32_t BGReferencePointY;
        } BGRotationScaling[2]; // only bgs 2 and 3
        uint16_t WIN0HorizontalDimensions;
        uint16_t WIN1HorizontalDimensions;
        uint16_t WIN0VerticalDimensions;
        uint16_t WIN1VerticalDimensions;
        uint16_t WININ;
        uint16_t WINOUT;
        uint16_t MosaicSize;
        uint16_t padding;
        uint16_t BLDCNT;
        uint16_t BLDALPHA;
        uint16_t BLDY;
        uint32_t padding2;
    };
    uint8_t lcd_io[92];
} Lcd_IO;

enum LcdControllerState {
    DRAWING,
    OAM_SEARCH,
    VBLANK,
    HBLANK,
};

// or PPU
typedef struct LCDController {
    struct Renderer renderer;
    MemoryRegion vram;
    Lcd_IO lcd_io;
    uint8_t state;

    uint32_t cycles;
    bool block;
} LCDController;


void init_LCDController(LCDController *lcdcontroller);
void destroy_LCDController(LCDController *lcdcontroller);
void lcdcontroller_tick(LCDController *lcdcontroller);

void HDraw(LCDController *lcdcontroller);
void HBlank(LCDController *lcdcontroller);
void renderToScreen(LCDController *lcdcontroller);


