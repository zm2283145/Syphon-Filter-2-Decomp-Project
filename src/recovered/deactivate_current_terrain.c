#include "sf/recovered.h"

/* DeactivateCurrentTerrain (SYPHON.MAP; port of SF3 main-b): deactivates the player's sector and its neighbours\n * and switches off the shadows of their objects (SF2: camera data at gPlayerInfo+0xE0, player 2 at +0x55C). */
void DeactivateCurrentTerrain(void)
{
#define CURRENT_SECTOR (*(int16_t *)(*gPlayerCamera[0] + 0x1A0))
    extern uint8_t gPlayerInfo[];
    extern uint8_t *gLevData;
    extern SfActivationList *objActivationList;
    extern void DeactivateSector(int32_t index);
    extern uint8_t **gPlayerCamera[] __asm__("gPlayerInfo+0xE0");
    int32_t k = 0;
    int32_t n = 0;
    int32_t sector;
    int32_t i;
    SfActivationList *list;
    uint8_t *gobj;
    uint8_t *adjacent = gLevData + 0x6C;

    if (CURRENT_SECTOR == -1)
        return;
    do {
        sector = (adjacent + CURRENT_SECTOR * 16 + k)[0x24];
        if (sector == 0xFF || n == 14)
            sector = CURRENT_SECTOR;
        if (sector != 0xFE) {
            list = &objActivationList[sector];
            DeactivateSector(sector);
            for (i = 0; i < list->count_00; i++) {
                gobj = *(uint8_t **)(list->objects_04[i] + 0x34);
                if (gobj && gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 0x55C) &&
                    **(int32_t **)(gobj + 8))
                    SHReq(*(int16_t *)(gobj + 2), 0);
            }
        }
        k++;
        n++;
    } while (sector != CURRENT_SECTOR);
}