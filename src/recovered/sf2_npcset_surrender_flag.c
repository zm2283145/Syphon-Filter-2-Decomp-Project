#include "sf/recovered.h"

/* NPCSetSurrenderFlag: SYPHON.MAP name (port of SF3's match, SF2 shape without the health check). Sets the NPC's
 * surrender flag (0x100000 in its AI flags; surrendering first when it is active, flag 0x80), or clears it - an active
 * NPC then gets its weapon's CAS class back (gWeaponInfo[weapon & 0x3f] word +12 bits 27..29) and action 87. */
void NPCSetSurrenderFlag(int id, int surrender)
{
    typedef struct { uint16_t pad[18]; uint16_t weapon; uint8_t rest[38]; } NpcObjectInfo76;
    typedef struct { int32_t pad0[3]; uint32_t low : 27; uint32_t casClass : 3; uint32_t high : 2; uint8_t rest[20]; } WeaponInfo36;
    extern WeaponInfo36 gWeaponInfo[];
    extern void NPCSurrender(uint8_t *npc);
    extern void PlayerCASInit(uint8_t *gobj, int casClass);
    extern void CASRequestAction(int id, int action);
    extern uint8_t **gGobjArray_l[] __asm__("gGobjArray");
    extern NpcObjectInfo76 *gameObjectsInfo_l[] __asm__("gameObjectsInfo");
    uint8_t *npc = gGobjArray_l[0][id];
    uint32_t *ai = *(uint32_t **)(npc + 28);

    if (surrender) {
        if (ai[0] & 0x80) {
            ai[0] &= ~0x100000;
            NPCSurrender(npc);
        }
        ai[0] |= 0x100000;
    } else if (ai[0] & 0x100000) {
        if (ai[0] & 0x80) {
            PlayerCASInit(npc, gWeaponInfo[gameObjectsInfo_l[0][*(int16_t *)(npc + 2)].weapon & 0x3f].casClass);
            CASRequestAction(*(int16_t *)(npc + 2), 87);
        }
        ai[0] &= ~0x100000;
    }
}
