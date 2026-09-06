
#include <assert.h>
#include <bus.h>
#include <graphics/graphics.h>

void init_LCDController(LCDController *lcdcontroller) {
    init_renderer(&lcdcontroller->renderer);
    assert(init_memory_region(&lcdcontroller->vram, VRAM_SIZE, "VRAM") == 0);
    lcdcontroller->cycles = 0;
    memset(&lcdcontroller->lcd_io, 0, sizeof(Lcd_IO));
}

void destroy_LCDController(LCDController *lcdcontroller) {
    destroy_renderer(&lcdcontroller->renderer);
    free_memory_region(&lcdcontroller->vram);
}

void lcdcontroller_tick(LCDController *lcdcontroller) {
    lcdcontroller->cycles++; 

    switch (lcdcontroller->state) {
        case DRAWING:
            if (lcdcontroller->cycles >= 960) {
                HDraw(lcdcontroller);
                lcdcontroller->state = HBLANK;
                lcdcontroller->cycles -= 960;
            }
        break;
        case HBLANK:
            if (lcdcontroller->cycles >= 4*68) {
                HDraw(lcdcontroller);
                if (lcdcontroller->lcd_io.VCOUNT >= 160)
                    lcdcontroller->state = VBLANK;
                else 
                    lcdcontroller->state = DRAWING;
                lcdcontroller->cycles -= 4*68;
            }
        break;
        case VBLANK:
            if (lcdcontroller->cycles >= 1232) {
                lcdcontroller->lcd_io.VCOUNT++;
                if (lcdcontroller->lcd_io.VCOUNT >= 227) {
                    lcdcontroller->state = DRAWING;
                    lcdcontroller->lcd_io.VCOUNT = 0;
                }
                lcdcontroller->cycles -= 1232;
            }
        break;
        // case OAM_SEARCH:
        //     if (lcdcontroller->cycles >= 4*68) {
        //         HDraw(lcdcontroller);
        //         if (lcdcontroller->lcd_io.VCOUNT >= 160) {
        //             lcdcontroller->state = VBLANK;
        //         }
        //         lcdcontroller->state = DRAWING;
        //         lcdcontroller->cycles -= 4*68;
        //     }
        // break;
    }

}

/*
 * Copies vram pixel data to the renderer for ONE SCANLINE in the associated BG mode
 */
void HDraw(LCDController *lcdcontroller) {

    uint8_t vcount = lcdcontroller->lcd_io.VCOUNT;

    switch ( (lcdcontroller->lcd_io.DISPCNT >> 29) & 0x7 ) {
        case 0:    
            break;
        case 1:    
            break;
        case 2:    
            break;
        case 3:     // bitmap modes below
/*
 * In bitmap mode 3, we interpret 2 bytes as one color rgba (5 bits per color and 1 alpha)
 * We have to read through the vram and set the value of pixelData 
 * for the current scanline (vcount)
 */
            uint16_t value;
            for (int i = 0; i < 240; i++) {
                READ16LE(lcdcontroller->vram.mem, i);
                lcdcontroller->renderer.pixelData[(vcount*240)+i] = value;
            }
            lcdcontroller->renderer.updateDisplay(&lcdcontroller->renderer);
            lcdcontroller->renderer.renderScreen(&lcdcontroller->renderer);
            break;
        case 4:    
            break;
        case 5:    
            break;
        case 6:    
        case 7:    
            break;
    } 

    lcdcontroller->lcd_io.VCOUNT++;

}
