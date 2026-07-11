
#include <raylib.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstddef>

#include "gba_logo_render.h"

#pragma pack(push, 1)

typedef struct Rom_HeaderData {
  char game_title[12];
  uint8_t game_code[4];
  uint8_t maker_code[2];
  uint8_t unit_code;
  uint8_t device_code;

  uint8_t card_size;
  uint8_t card_info[10];
  uint8_t flags;

  uint32_t arm9_src;
  uint32_t arm9_exc_addr;
  uint32_t arm8_copy_to_addrs;
  uint32_t arm9_bin_size;

  uint32_t arm7_src;
  uint32_t arm7_exc_addr;
  uint32_t arm7_copy_to_addrs;
  uint32_t arm7_bin_size;

  uint32_t filename_table_offset;
  uint32_t filename_table_size;
  uint32_t fat_offset;
  uint32_t fat_size;

  uint32_t arm9_overlay_src;
  uint32_t arm9_overlay_size;

  uint32_t arm7_overlay_src;
  uint32_t arm7_overlay_size;

  uint32_t reg_flags_for_read;
  uint32_t reg_flags_for_init;

  uint32_t icon_and_titles; // icon and titles offset
  uint8_t crc16[2]; // secure area checksum
  uint8_t rom_timeout[2]; // secure area delay
  
  uint32_t arm9_unk_addr; // auto load list hook ram address
  uint32_t arm7_unk_addr; // auto load list hook ram address


  uint64_t unencrypted_magic_num; // secure are disable
  uint32_t rom_size; // total used ROM size
  uint32_t header_size; // ROM header size (4000h)

  uint8_t unknown[56]; // unknown don't touch
  uint16_t gba_logo[78]; // compressed bitmap
  uint8_t logo_crc16[2]; // logo checksum
} Rom_HeaderData;

#pragma pack(pop)



typedef struct Err_Code {
  char msg[16];
  int code;
}Err_Code;

int read_and_check(int rom_fd, void *romMember, size_t readSize) {
  int bytesRead = read(rom_fd, romMember, readSize);
  if (bytesRead < 0 || bytesRead != readSize) {
    perror("read_and_check failed\n");
    return -1;
  }
  return 0;
}

int read_Rom_Header(Rom_HeaderData *romData, const char* filePath) {

  int rom_fd;
  if ((rom_fd = open(filePath, O_RDONLY)) == -1) {
    return -1;
  }

  read_and_check(rom_fd, romData, sizeof(Rom_HeaderData));

  return 0;
}

#define PRINT_ROM_HEADER_DATA_S(Rom_HeaderDataStruct, member) \
printf("## " #member ": %s\n", Rom_HeaderDataStruct.member); \

#define PRINT_ROM_HEADER_DATA_I(Rom_HeaderDataStruct, member) \
printf("## " #member ": %i\n", Rom_HeaderDataStruct.member); \

const char* rom_filepath = "./Roms/Pokemon - Platinum Version (USA) (Rev 1).nds";

int main(int argc, char *argv[])
{
  Rom_HeaderData pokemonRomData;
  read_Rom_Header(&pokemonRomData, rom_filepath);

  printf("ROM title: %s\n", pokemonRomData.game_title);
  PRINT_ROM_HEADER_DATA_S(pokemonRomData, game_title);
  PRINT_ROM_HEADER_DATA_I(pokemonRomData, arm9_bin_size);
  PRINT_ROM_HEADER_DATA_I(pokemonRomData, arm9_exc_addr);
  PRINT_ROM_HEADER_DATA_I(pokemonRomData, arm7_bin_size);

  setup_gba_logo(pokemonRomData.gba_logo);
  
  InitWindow(700, 700, "test");

  while (!WindowShouldClose()) {
    BeginDrawing();
      ClearBackground(WHITE);
      draw_pixels();
    EndDrawing();
  }

  CloseWindow();
  printf("%zu\n", offsetof(Rom_HeaderData, gba_logo));
  return 0;
}
