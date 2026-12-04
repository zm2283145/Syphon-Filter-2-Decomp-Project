#include "sf/recovered.h"

/* UseAddUseString: SYPHON.MAP name by position (SF2 0x800A8D44 between iUseSetUseString and UseRemoveUseString; ported from SF3 with the SF2 player struct size 0x55C (player 2 = gPlayerInfo[0x157]) and use-string list at +0x3C0). Picks the player-1/player-2/NPC use-string list; during a scripted camera the object is parked in the pending slots (with its hotbox from HotboxIDMatchToObjectID), otherwise it is appended (max 8) and shown via iUseSetUseString(id, obj, string, index). */

void UseAddUseString(int32_t id, uint8_t *obj, int32_t string)
{
    extern void iUseSetUseString(int32_t id, uint8_t *obj, int32_t string, int32_t index);

    extern void HotboxIDMatchToObjectID(int32_t object, int32_t *hotbox);
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_use_string_list_npc[];
    extern int32_t mScriptedCamInUse_far[];
    uint8_t *list;
    int32_t i, count;
    int32_t object = *(int16_t *)(obj + 2);

    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            list = sf_use_string_list_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                list += 0xAB8;
        } else
            list = sf_use_string_list_npc;
    } else
        list = (uint8_t *)gPlayerInfo + 0x3C0;
    if (mScriptedCamInUse_far[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (((int16_t *)(list + 0x34))[i] == -1) {
                int32_t hotbox;

                ((int16_t *)(list + 0x34))[i] = object;
                HotboxIDMatchToObjectID(object, &hotbox);
                ((int16_t *)(list + 0x44))[i] = hotbox;
                return;
            }
            if (((int16_t *)(list + 0x34))[i] == object)
                return;
        }
        return;
    }
    count = *(int32_t *)list;
    for (i = 0; i < count; i++) {
        if (((int16_t *)(list + 0x24))[i] == object)
            return;
    }
    if (count < 8) {
        ((int16_t *)(list + 0x24))[count] = object;
        ((int16_t *)(list + 0x54))[count] = string;
        iUseSetUseString(id, obj, string, count);
        (*(int32_t *)list)++;
    }
}
