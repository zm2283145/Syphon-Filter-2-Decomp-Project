#include "sf/recovered.h"

/* NPCSetHearSound: SYPHON.MAP name (port of SF3's match, SF2 shape). Unless a sound hold is running (+57 of the AI
 * state), records the heard sound type (bits 4..7 of +36) and flags the AI (0x200000); a type-5 sound while the player
 * carries weapon 19 or 20 is instead recorded as type 4 with a 20-tick hold. */
void NPCSetHearSound(uint8_t *npc, int sound)
{
    typedef struct { uint32_t low : 4; uint32_t heard : 4; } NpcHearBits;
    extern struct { uint8_t *gobj; char pad[0x590]; } gPlayerInfo[];
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int8_t hold = *(int8_t *)(state + 57);
    int weapon;

    if (hold > 0)
        return;
    weapon = *(int32_t *)(*(uint8_t **)(gPlayerInfo[0].gobj + 32) + 204);
    if (sound == 5 && hold == 0 && (uint32_t)(weapon - 19) < 2) {
        *(int8_t *)(state + 57) = 20;
        ((NpcHearBits *)(state + 36))->heard = 4;
        return;
    }
    ((NpcHearBits *)(state + 36))->heard = sound;
    *(uint32_t *)(ai + 4) |= 0x200000;
}
