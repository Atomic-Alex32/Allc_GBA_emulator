#include "gba_logo_render.h"
#include <stdbool.h>
#include <stdint.h>
#include <raylib.h>
#include <stdio.h>

bool pixels[12][104] = {0}; // 12 rows by 104 columns


void setup_gba_logo(uint16_t gba_logo[78]) {

  for (int i = 0; i < 10; i++)
    printf("%04X\n", gba_logo[i]);

  const int tileRows = 3;
  const int tilesInRow = 26;

  for (int i = 0; i < tileRows; i++) {

    for (int j = 0; j < tilesInRow; j++) {

      int px = i * 4;
      int py = j * 4;
      int iter = (i * tilesInRow) + j;
      uint16_t tile = gba_logo[iter]; // != 0
      pixels[px][py + 0]     = (tile & 0b1000000000000000) != 0;
      pixels[px][py + 1]     = (tile & 0b0100000000000000) != 0;
      pixels[px][py + 2]     = (tile & 0b0010000000000000) != 0;
      pixels[px][py + 3]     = (tile & 0b0001000000000000) != 0;

      pixels[px + 1][py + 0] = (tile & 0b0000100000000000) != 0;
      pixels[px + 1][py + 1] = (tile & 0b0000010000000000) != 0;
      pixels[px + 1][py + 2] = (tile & 0b0000001000000000) != 0;
      pixels[px + 1][py + 3] = (tile & 0b0000000100000000) != 0;

      pixels[px + 2][py + 0] = (tile & 0b0000000010000000) != 0;
      pixels[px + 2][py + 1] = (tile & 0b0000000001000000) != 0;
      pixels[px + 2][py + 2] = (tile & 0b0000000000100000) != 0;
      pixels[px + 2][py + 3] = (tile & 0b0000000000010000) != 0;

      pixels[px + 3][py + 0] = (tile & 0b0000000000001000) != 0;
      pixels[px + 3][py + 1] = (tile & 0b0000000000000100) != 0;
      pixels[px + 3][py + 2] = (tile & 0b0000000000000010) != 0;
      pixels[px + 3][py + 3] = (tile & 0b0000000000000001) != 0;
    }
  }

}

const int pixelSize = 10;

void draw_pixels() {
  for (int i = 0; i < pixelRows; i++) {
    for (int j = 0; j < pixelsInRow; j++) {
      if (pixels[i][j] == true) {
	DrawRectangle(j*pixelSize, i*pixelSize, pixelSize, pixelSize, BLACK);
      }
    }
  }
}
