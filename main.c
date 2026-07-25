
#include <fcntl.h>
#include <raylib.h>
#include <stdint.h>
#include <unistd.h>

#include <arm7.h>
#include <arm_memory.h>


struct GBA {
    Cpu cpu;
    ARMMemory mem;

};

int main(int argc, char *argv[]) {

  InitWindow(700, 700, "test");

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(WHITE);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
