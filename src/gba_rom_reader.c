#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

#include <gba.h>


typedef struct {
    uint32_t rom_entry_point; // Stores a single Arm 32 instruction
    uint8_t  nintendo_logo[156];
    uint8_t  game_title[12];
    uint8_t  game_code[4];
    uint8_t  maker_code[2];
    uint8_t  fixed_value;
    uint8_t  main_unit_code;
    uint8_t  device_type;
    uint8_t  reserved[7];
    uint8_t  software_version;
    uint8_t  complement_check;
    uint8_t  reserved2[2];
// additional multiboot header entries
    uint32_t ram_entry_point;
    uint8_t  boot_mode;
    uint8_t  slave_id;
    uint8_t  unused[26];
    uint32_t joybus_entry_pt;
} GbaRomHeader;

#define COPY_HEADER_MEMBER(MEMBER, ITER) \
memcpy(&MEMBER, ITER, sizeof(MEMBER)); \
ITER += sizeof(MEMBER);

void read_Rom_Header(GBA *gba, GbaRomHeader *romData) {
    uint8_t *iterator = gba->gamePakRom0.mem;

    COPY_HEADER_MEMBER(romData->rom_entry_point, iterator)
    COPY_HEADER_MEMBER(romData->nintendo_logo, iterator)
    COPY_HEADER_MEMBER(romData->game_title, iterator)
    COPY_HEADER_MEMBER(romData->game_code, iterator)
    COPY_HEADER_MEMBER(romData->maker_code, iterator)
    COPY_HEADER_MEMBER(romData->fixed_value, iterator)
    COPY_HEADER_MEMBER(romData->main_unit_code, iterator)
    COPY_HEADER_MEMBER(romData->device_type, iterator)
    COPY_HEADER_MEMBER(romData->reserved, iterator)
    COPY_HEADER_MEMBER(romData->software_version, iterator)
    COPY_HEADER_MEMBER(romData->complement_check, iterator)
    COPY_HEADER_MEMBER(romData->reserved2, iterator)
    COPY_HEADER_MEMBER(romData->ram_entry_point, iterator)
    COPY_HEADER_MEMBER(romData->boot_mode, iterator)
    COPY_HEADER_MEMBER(romData->slave_id, iterator)
    COPY_HEADER_MEMBER(romData->unused, iterator)
    COPY_HEADER_MEMBER(romData->joybus_entry_pt, iterator)
}                                 
