#include "sf/recovered.h"

/* CobjHandleHotBoxXZ: SYPHON.MAP name (SF2 port of the SF3 main-b source; SF2 player record stride 0x55C, sector
   pointer at +0xE0). Reports whether the player's current sector flag byte (+317) for the hotbox's sector is set;
   always returns 1. */

int32_t CobjHandleHotBoxXZ(uint8_t **cobj, uint8_t *player, uint8_t *inside)
{
    struct SfPlayerHotboxView {
        uint8_t pad_000[0xE0];
        uint8_t **sector_e0;
        uint8_t pad_0e4[0x55C - 0xE4];
    };
    extern struct SfPlayerHotboxView gPlayerHotboxInfo[] __asm__("gPlayerInfo");
    uint8_t *box = *(uint8_t **)(*(uint8_t **)(*cobj + 16) + 32);

    if (box == (uint8_t *)-1) {
        *inside = 0;
    } else {
        *inside = (*gPlayerHotboxInfo[*(int32_t *)(player + 32)].sector_e0 + *(int16_t *)(box + 2))[317] != 0;
    }
    return 1;
}