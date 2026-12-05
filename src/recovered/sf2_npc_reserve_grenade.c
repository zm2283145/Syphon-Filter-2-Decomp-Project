#include "sf/recovered.h"

uint8_t *npcReserveGrenade(uint8_t *npc)
{
    extern int16_t npcGrenadeThrowerID[4];
    extern uint8_t *gNPCGrenadeGobj[3];
    extern uint8_t *npcFindGrenade(uint8_t *npc);
    extern SfAddress *gGobjArray_far[];
    /* _far aliases: incomplete array types keep retail's absolute LUI addressing. */
    extern int16_t npcGrenadeThrowerID_far[];
    uint8_t *grenade;
    uint8_t *slot;
    uint8_t *other;
    uint8_t *gobj;
    int i;

    grenade = npcFindGrenade(npc);
    if (grenade == 0) {
        for (i = 0; i < 3; i++) {
            slot = gNPCGrenadeGobj[i];
            if (npcGrenadeThrowerID[slot[0x25]] < 0 && slot[0] != 0) {
                grenade = slot;
                break;
            }
        }
        if (grenade == 0) {
            for (i = 0; i < 3; i++) {
                int16_t id;

                other = gNPCGrenadeGobj[i];
                id = npcGrenadeThrowerID[other[0x25]];
                if (id < 0) {
                    grenade = other;
                    break;
                }
                gobj = (uint8_t *)gGobjArray_far[0][id];
                if (!(**(uint32_t **)(gobj + 0x1c) & 0x80) || *(int16_t *)(*(uint8_t **)(gobj + 0x18) + 8) <= 0) {
                    grenade = other;
                    break;
                }
            }
        }
        if (grenade != 0) {
            npcGrenadeThrowerID_far[grenade[0x25]] = *(int16_t *)(npc + 2);
            grenade[0] = 1;
        }
    }
    return grenade;
}