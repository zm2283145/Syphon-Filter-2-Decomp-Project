#include "sf/recovered.h"

/* TargetSetThreatLevel: SYPHON.MAP name (ported from the SF3 main-a match) (508 bytes in both games). Recomputes a gobj's threat level
 * (target record +20, word +232): 0 without a target (also clearing target flag 0x20000) or when unarmed (players:
 * weapon at +204 of their info, others: object-info weapon bits; class 24 always counts as armed), 1 for a type-2 gobj
 * whose AI mode bits (+12 & 0x30) are not 32, else the target distance term (+62 << 12) / 100 clamped to 1..4096.
 * When the target is a player whose info flag +516 is set, the old 0xC000 bits are kept. */
void TargetSetThreatLevel(int32_t id)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gMultiPlayerFlag;
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *tgt = *(uint8_t **)(gobj + 20);
    int32_t level;
    int32_t weapon;
    int32_t t;

    if (*(int16_t *)tgt < 0) {
        *(uint32_t *)tgt &= ~0x20000;
        level = 0;
    } else {
        if (gameObjectsInfo[id * 76 + 42] != 24) {
            if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info)
                weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
            else
                weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3F;
            if (weapon == 0) {
                level = 0;
                goto clamp;
            }
        }
        if (gobj[38] == 2 && (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 12) & 0x30) != 32) {
            level = 1;
        } else {
            level = (*(int16_t *)(tgt + 62) << 12) / 100;
            if (level <= 0)
                level = 1;
        }
    }
clamp:
    if (level > 4096)
        level = 4096;
    t = **(int16_t **)(gobj + 20);
    if (t >= 0 && (t == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && t == *(int16_t *)(sf_gPlayer2Info + 2)))
        && *(int32_t *)(*(uint8_t **)(gGobjArray[t] + 32) + 516))
        level |= *(uint32_t *)(tgt + 232) & 0xC000;
    *(uint32_t *)(tgt + 232) = level;
}