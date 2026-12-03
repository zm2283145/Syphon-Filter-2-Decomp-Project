#include "sf/recovered.h"

/* DamageKillAllPeople: SYPHON.MAP name; ported from SF3 main-b. gcc-2.7.2-psx. */

void DamageKillAllPeople(int32_t attacker, int16_t type)
{
    extern int32_t gLevelGameObjCount;
    extern uint8_t NPCEndActivationFlag;
    extern void DamageDestroyImmediately(int32_t attacker, int32_t index);
    extern void DamageGOBJDestroy(uint8_t *gobj, uint8_t *attacker, int16_t type);
    uint8_t *source = 0;
    int32_t i;
    uint8_t *object;
    uint8_t kind;
    if (attacker >= 0) source = (uint8_t *)(uintptr_t)gGobjArray[attacker];
    for (i = 0; i < gLevelGameObjCount; i++) {
        object = (uint8_t *)(uintptr_t)gGobjArray[i];
        if (object) {
            kind = object[0x26];
            if (kind == 1 || kind == 2) {
                if (kind == 2 && (*(uint32_t *)(*(uint8_t **)(object + 0x1C) + 12) & 0xF00) == 0xF00)
                    DamageDestroyImmediately(attacker, i);
                else
                    DamageGOBJDestroy(object, source, type);
            }
        }
    }
    NPCEndActivationFlag = 1;
}
