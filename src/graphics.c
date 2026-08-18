#include <graphics.h>

void init_LCDController(LCDController *lcdcontroller) {
    init_renderer(&lcdcontroller->renderer);
    init_memory_region(&lcdcontroller->vram, VRAM_SIZE, "VRAM");
    memset(&lcdcontroller->lcd_io, 0, sizeof(Lcd_IO));

}

void renderToScreen(LCDController *lcdcontroller) {
    switch ( (lcdcontroller->lcd_io.DISPCNT >> 29) & 0x7 ) {
        case 0:    
            break;
        case 1:    
            break;
        case 2:    
            break;
        case 3:     // bitmap modes below
            lcdcontroller->vram.mem[0] = 0;
            // lcdcontroller->renderer
            break;
        case 4:    
            break;
        case 5:    
            break;
        case 6:    
            break;
        case 7:    
            break;
    } 
}
