#include <arm7.h>
#include <bus.h>

/*
 * routes memory access requests to the appropriate places in the GBA struct
 */

Bus bus;

uint32_t Read32(uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("read32 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;
    uint32_t value;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            if (shifted_addr >= BIOS_ROM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ32LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->lcdcontroller.vram.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            READ32LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Read32: invalid region accessed\n");
            break;
    }
    
    *cyclesCount += wait;
    return value;
}

uint32_t FetchInstructionARM(Cpu *cpu, uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("read32 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;
    uint32_t value = 0;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            if (shifted_addr >= BIOS_ROM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ32LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq32[region];
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->lcdcontroller.vram.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq16[region];
            break;
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            READ32LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq32[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Read32: invalid region accessed\n");
            break;
    }
    increment_pc(cpu);
    
    *cyclesCount += wait;
    return value;
}


uint16_t FetchInstructionTHUMB(Cpu *cpu, uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("read16 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;
    uint16_t value;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            if (shifted_addr >= BIOS_ROM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq16[region];
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->lcdcontroller.vram.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq16[region];
            break;
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            READ16LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesSeq16[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Read16: invalid region accessed\n");
            break;
    }
    increment_pc(cpu);
    
    *cyclesCount += wait;
    return value;
}



uint16_t Read16(uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("read16 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;
    int16_t value;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            if (shifted_addr >= BIOS_ROM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq16[region];
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            READ16LE(bus.gba->lcdcontroller.vram.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq16[region];
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            READ32LE(bus.gba->bios.mem, shifted_addr);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Read32: invalid region accessed\n");
            break;
    }
    
    *cyclesCount += wait;
    return value;
}




void Store32(const uint32_t value, uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("read32 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            perror("Store32: Cannot write to rom\n");
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            STR32LE(bus.gba->lcdcontroller.vram.mem, shifted_addr, value);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            STR32LE(bus.gba->bios.mem, shifted_addr, value);
            wait += bus.memoryWaitStatesNonseq32[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Store32: invalid region accessed\n");
            break;
    }
    
    *cyclesCount += wait;
}


void Store16(const uint16_t value, uint32_t addr, uint32_t *cyclesCount) {
    if (addr >= 0x10000000) {
        perror("Store16 error: upper 4 bits of the address bus are unused\n");
    }
    int wait = 0;

    uint8_t region = (addr >> 24) & 0x0F;
    if (region == 9 || region == 11 || region == 13)
        region = 8;
    uint32_t shifted_addr = addr - (region << 24);

    switch (region) {
        case BIOS_ROM: 
            perror("Store16: Cannot write to bios rom\n");
            break;
        case IWRAM: 
            break;
        case WRAM: 
            break;
        case IO: 
            break;
        case PALETTE_RAM: 
            break;
        case VRAM: 
            if (shifted_addr >= VRAM_SIZE) 
                perror("Unsuccessful bios rom read: out of bounds\n");
            STR16LE(bus.gba->lcdcontroller.vram.mem, shifted_addr, value);
            wait += bus.memoryWaitStatesNonseq16[region];
            break;
        case OAM: 
            break;
        case GAME_PAK_ROM0: 
        case GAME_PAK_ROM1: 
        case GAME_PAK_ROM2: 
            STR16LE(bus.gba->bios.mem, shifted_addr, value);
            wait += bus.memoryWaitStatesNonseq16[region];
            break;
        case GAME_PAK_SRAM: 
            break;
        default:
            perror("failed Store16: invalid region accessed\n");
            break;
    }
    
    *cyclesCount += wait;
}

void init_bus(GBA *gba) {
    bus.gba = gba;
}


