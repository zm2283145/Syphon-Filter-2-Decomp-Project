#include "sf/recovered.h"

/* UseRemoveUseString (SYPHON.MAP name): removes an object's use string from the player-1/player-2/NPC list and the
 * matching use-item entry. Ported from SF3 integrator use_remove_use_string.c with the SF2 player layout (struct size
 * 0x55C, player 2 = gPlayerInfo[0x157], use-string list +0x3C0, use-item list +0x424). */

void UseRemoveUseString(int32_t id, int32_t obj)
{
    extern void TextRemoveString(int32_t string);

    extern void iUseUpdateStringData(uint8_t *list, int32_t index);

    extern void iPickupUpdateData(uint8_t *list, int32_t index);
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t gPlayerUseStringList[] __asm__("gPlayerInfo+0x3C0");
    extern uint8_t gPlayerUseItemList[] __asm__("gPlayerInfo+0x424");
    extern uint8_t gameObjectsInfo_far[] __asm__("gameObjectsInfo");
    int32_t player;
    int32_t i;
    uint8_t *list;
    int32_t count;

    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                player = 1;
            else
                player = -1;
        } else {
            player = -1;
        }
    } else {
        player = 0;
    }
    list = (uint8_t *)(player * 0x55C + (uint32_t)gPlayerUseStringList);
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == obj) {
            if (((int32_t *)(list + 4))[i] != -1)
                TextRemoveString(((int32_t *)(list + 4))[i]);
            iUseUpdateStringData(list, i);
            break;
        }
    }
    if (*(uint8_t *)(*(uint8_t **)gameObjectsInfo_far + obj * 76 + 42) == 72) {
        uint8_t *items = (uint8_t *)(player * 0x55C + (uint32_t)gPlayerUseItemList);
        count = *(int32_t *)items;
        for (i = 0; i < count; i++) {
            if (obj == ((int16_t *)(items + 4))[i])
                iPickupUpdateData(items, i);
        }
    }
}

