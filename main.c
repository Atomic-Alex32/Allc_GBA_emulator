
#include <raylib.h>
#include <stdint.h>
#include <unistd.h>
#include <fcntl.h>

const char* rom_filepath = "./Roms/Pokemon - Platinum Version (USA) (Rev 1).nds";

int main(int argc, char *argv[])
{
  
  InitWindow(700, 700, "test");

  while (!WindowShouldClose()) {
    BeginDrawing();
      ClearBackground(WHITE);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
