#ifndef ROM_HEADER_H
#define ROM_HEADER_H

#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>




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

#endif
