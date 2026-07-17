#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>

#include "gba_rom_reader.h"


int read_and_check(int rom_fd, void *romMember, size_t readSize) {
  int bytesRead = read(rom_fd, romMember, readSize);
  if (bytesRead < 0 || bytesRead != readSize) {
    perror("read_and_check failed\n");
    return -1;
  }
  return 0;
}



int read_Rom_Header(GbaRomHeader *romData, const char* filePath) {

  int rom_fd;
  if ((rom_fd = open(filePath, O_RDONLY)) == -1) {
    return -1;
  }

  READ_AND_CHECK(rom_fd, romData->rom_entry_point);
  READ_AND_CHECK(rom_fd, romData->nintendo_logo);
  READ_AND_CHECK(rom_fd, romData->game_title);
  READ_AND_CHECK(rom_fd, romData->game_code);
  READ_AND_CHECK(rom_fd, romData->maker_code);
  READ_AND_CHECK(rom_fd, romData->fixed_value);
  READ_AND_CHECK(rom_fd, romData->main_unit_code);
  READ_AND_CHECK(rom_fd, romData->device_type);
  READ_AND_CHECK(rom_fd, romData->reserved);
  READ_AND_CHECK(rom_fd, romData->software_version);
  READ_AND_CHECK(rom_fd, romData->complement_check);
  READ_AND_CHECK(rom_fd, romData->reserved2);
  READ_AND_CHECK(rom_fd, romData->ram_entry_point);
  READ_AND_CHECK(rom_fd, romData->boot_mode);
  READ_AND_CHECK(rom_fd, romData->slave_id);
  READ_AND_CHECK(rom_fd, romData->unused);
  READ_AND_CHECK(rom_fd, romData->joybus_entry_pt);
                                  
  return 0;                       
                                  
}                                 
