#ifndef GBA_LOGO_RENDER_H
#define GBA_LOGO_RENDER_H

#include <stdbool.h>
#include <stdint.h>

#define pixelRows 12
#define pixelsInRow 104

extern bool pixels[12][104];

void setup_gba_logo(uint16_t gba_logo[78]);
void draw_pixels();


#endif
