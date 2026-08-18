#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

#include <gba_rom_reader.h>
#include <gba.h>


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
