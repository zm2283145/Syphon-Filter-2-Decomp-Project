#include "sf/recovered.h"

/* NPCPeekStart: SYPHON.MAP name. Starts a peek action at the NPC's current path point: picks the peek animation
 * (135, or 136 when the point's action bits are clear), turns the NPC towards the point, requests the animation,
 * sets the walk flags, copies the weapon's class byte (gWeaponInfo +12) into the AI state, flags the NPC and requests
 * CAS action 43. */
void NPCPeekStart(uint8_t *npc)
{
    extern uint8_t *pathInfo;
    extern void MovementGobjSetOrientationXZ_l(uint8_t *gobj, int32_t *dir, int flag) __asm__("MovementGobjSetOrientationXZ");
    extern uint8_t gWeaponInfo[];
    uint8_t *ai = *(uint8_t **)(npc + 28);
    uint8_t *state = *(uint8_t **)(ai + 8);
    int32_t *delta;
    int anim;

    if (!(*(uint16_t *)(pathInfo + ai[20] * 12 + 6) & 0xf))
        anim = 136;
    else
        anim = 135;
    *(*(uint8_t **)(npc + 12) + 258) = 4;
    delta = (int32_t *)(state + 16);
    NPCDeltaToPathPoint(pathInfo, npc, ai[20], (uint32_t *)delta);
    MovementGobjSetOrientationXZ_l(npc, delta, 0);
    CASRequestAction(*(short *)(npc + 2), anim);
    *(int32_t *)(state + 36) |= 0x1f0000;
    state[58] = gWeaponInfo[(*(uint16_t *)(gameObjectsInfo + *(short *)(npc + 2) * 76 + 36) & 0x3f) * 36 + 12];
    *(int32_t *)(ai + 4) |= 0x20000001;
    CASRequestAction(*(short *)(npc + 2), 43);
}