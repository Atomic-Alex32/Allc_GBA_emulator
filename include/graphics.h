#pragma once

#include <arm_memory.h>
#include <renderer.h>

#define VRAM_SIZE (96*1024)

enum LcdControllerState {
    DRAWING,
    OAM_SEARCH,
    VBLANK,
    HBLANK,
};

// or PPU
typedef struct LCDController {
    struct Renderer renderer;
    uint8_t vram[VRAM_SIZE];
} LCDController;


void init_LCDController(LCDController *lcdcontroller) {
    init_renderer(&lcdcontroller->renderer);
}


void DrawScanline(Memory *mem);
void HBlank(Memory *mem);


