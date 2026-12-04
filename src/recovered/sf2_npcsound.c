#include "sf/recovered.h"

/* NPCSound: SYPHON.MAP name (SF2 0x800751E4, 720 bytes; SF3 740). Tells the active NPCs about a sound of 'type' and
 * loudness 'value' made by gobj 'id' at 'position' (NULL: the maker's frame position). NPCs whose hearing level
 * (anim word +36 bits 4-7) is not below the type ignore it when flag 0x200000 is set; type 4 is only heard from a
 * player with flag 0x100000. Loud sounds (>= 3200) and type 2 always reach the NPC; type 0 is ignored by enemies of
 * the maker; otherwise the NPC hears it when its distance (players: the NPC's own range +14, type 4 without flag
 * 0x80000: 3200) is below the loudness. The maker itself only reacts to type 3. */

void NPCSound(int32_t type, int32_t *position, int32_t value, int32_t id)
{
    extern uint8_t *gPlayer1Gobj __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj __asm__("sf_gPlayer2Info");
    extern int32_t npcGetActive(int32_t start, int32_t kind);
    extern void NPCSetHearSound(uint8_t *gobj, int32_t type);
    extern int32_t npcAreYouAnEnemy(uint8_t *gobj, uint8_t *other);
    typedef struct { int32_t vx, vy, vz, pad; } SfSoundVec;
    SfSoundVec tmp;
    int32_t dist;
    int32_t n;
    uint8_t *gobj;
    uint8_t *ai;

    n = npcGetActive(0, 5);
    while (n >= 0) {
        if (n != id) {
        gobj = (uint8_t *)(uintptr_t)gGobjArray[n];
        ai = *(uint8_t **)(gobj + 28);
        if ((*(uint32_t *)(ai + 4) & 0x200000) &&
            !(((*(uint32_t *)(*(uint8_t **)(ai + 8) + 36) >> 4) & 0xf) < (uint32_t)type))
            goto next;
        if (type == 4) {
            if (id != *(int16_t *)(gPlayer1Gobj + 2) && !(gMultiPlayerFlag && id == *(int16_t *)(gPlayer2Gobj + 2)))
                goto next;
            if (!(**(uint32_t **)(gobj + 20) & 0x100000))
                goto next;
        }
        if (value >= 3200 || type == 2) {
            NPCSetHearSound(gobj, type);
        } else {
            if (type == 0 && npcAreYouAnEnemy(gobj, (uint8_t *)(uintptr_t)gGobjArray[id]))
                goto next;
            if ((id == *(int16_t *)(gPlayer1Gobj + 2) || (gMultiPlayerFlag && id == *(int16_t *)(gPlayer2Gobj + 2))) &&
                (type == 4 || position == 0)) {
                dist = *(int16_t *)(ai + 14);
                if (type == 4 && !(**(uint32_t **)(gobj + 20) & 0x80000))
                    dist = 3200;
            } else {
                if (position == 0) {
                    uint8_t *frame = *(uint8_t **)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[id] + 8) + 12);

                    tmp.vx = *(int32_t *)(frame + 20);
                    tmp.vy = *(int32_t *)(frame + 24);
                    tmp.vz = *(int32_t *)(frame + 28);
                    tmp.vy = -tmp.vy;
                    position = (int32_t *)&tmp;
                }
                EGSGeometry_GetFuzzyDistancePoint2Point((const int32_t *)position, *(const int32_t **)(gobj + 12), &dist);
            }
            if (dist < value)
                NPCSetHearSound(gobj, type);
        }
        } else if (type == 3) {
            NPCSetHearSound((uint8_t *)(uintptr_t)gGobjArray[n], 3);
        }
    next:
        n = npcGetActive(-1, 5);
    }
}