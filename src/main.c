#define _GNU_SOURCE
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <getopt.h>
#include <errno.h>

#include <main.h>
#include <gba.h>

struct Config Settings; // global settings to be read from the config file.





int emu_main(int argc, char *argv[])
{
    int opt;
    char *configFilePath = "";
    char *biosfilepath = "";
    char *rom_path = "";

    if (argc <= 1) {
        printf("Usage: %s [--bios <filename>] [--help]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct option long_options[] = {
        {"bios",    required_argument, 0, 'f'},
        {"rom",    required_argument, 0, 'r'},
        {"help",    no_argument,       0, 'h'},
        {0,         0,                 0,  0 } // Terminate array
    };

    while ((opt = getopt_long(argc, argv, "f:vh", long_options, NULL)) != -1) {
        switch (opt) {
            case 'f':
                biosfilepath = optarg;
                break;
            case 'r':
                rom_path = optarg;
                break;
            case 'h':
            case '?':
                printf("Usage: %s [--bios <filename>] [--help]\n", argv[0]);
                exit(opt == 'h' ? EXIT_SUCCESS : EXIT_FAILURE);
        }
    }

#ifdef __linux__
    configFilePath = getenv("XDG_DATA_HOME");
    if (configFilePath == NULL) {
        configFilePath = "~/.local/share/";
    }
#endif /* ifdef __linux__ */

    printf("configFilePath: %s\n", configFilePath);
    printf("biosfilepath: %s\n", biosfilepath);

    GBA gba;
    init_GBA(&gba, biosfilepath);

    if (load_ROMCartridge(&gba, rom_path) != 0) // load rom cartridge into ram
        return -1;
/*
 * here, set the values of the cpu to run in the rom cart and make sure the screen is turned on and the appropriate IO is set.
 * */

    emu_loop(&gba);

    destroy_GBA(&gba);

    return 0;



}

int load_bios(GBA *gba, const char *bios_path) {
    FILE *biosFile = fopen(bios_path, "r");
    if (!biosFile) {
        fprintf(stderr, "Error opening file %s: %s\n", bios_path, strerror(errno));
        return -1;
    }
    int bytesRead = fread(gba->bios.mem, 1, BIOS_ROM_SIZE, biosFile);
    if (bytesRead < BIOS_ROM_SIZE) {
        fprintf(stderr, "load_bios: did not read the correct number of bytes");
        return -1;
    }

    fclose(biosFile);
    return -1;
}

int load_ROMCartridge(GBA *gba, const char *rom_path) {
    FILE *romFile = fopen(rom_path, "r");
    if (!romFile) {
        fprintf(stderr, "Error opening file %s: %s\n", rom_path, strerror(errno));
        return -1;
    }
    int bytesRead = fread(gba->gamePakRom0.mem, 1, GAME_PAK_ROM0_SIZE, romFile);
    if (bytesRead < GAME_PAK_ROM0_SIZE) {
        fprintf(stderr, "load_rom: did not read the correct number of bytes");
        return -1;
    }

    fclose(romFile);
    return -1;
}

void emu_loop(GBA *gba) {
    while (true) {
        // check if display is enabled to tick the lcdcontroller
        if (gba->lcdcontroller.lcd_io.DISPCNT != 0) {
            lcdcontroller_tick(&gba->lcdcontroller);
        }

        cpu_tick(&gba->cpu);
    }
}

