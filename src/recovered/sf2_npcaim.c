#include "sf/recovered.h"

/* NPCAim: SYPHON.MAP name. Points an NPC's aim animation: in scripted-aim mode (+4 bit 19) at its path point or aim
 * object, otherwise (when gobj bit 8 is set) at its target - the player position, the LOS override point
 * (mLosOverride) or the target's model/bone position - via AnimateGobjRequestAim. */
void NPCAim(uint8_t *gobj)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    extern uint8_t *pathInfo;
    extern int16_t aimID;
    extern int32_t mLosOverride[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern void LevelGetPathInfo(int16_t id, int32_t *count, uint8_t **points);
    extern void AnimateGobjRequestAim(uint8_t *gobj, int32_t *pos, int a, int b, int c, int d, int type);
    uint8_t *ai = *(uint8_t **)(gobj + 28);
    int target = **(int16_t **)(gobj + 20);
    int32_t pos[3];
    int32_t count[2];
    int32_t tpos[3];

    if ((*(uint32_t *)(ai + 4) & 0x80000) && !(*(uint32_t *)(ai + 12) & 0x30)) {
        if (*(int16_t *)(ai + 16) < 0) {
            if ((*(uint32_t *)ai & 0x100) && ai[20] != 255) {
                LevelGetPathInfo(*(int16_t *)(gobj + 2), count, &pathInfo);
                pos[0] = *(int16_t *)(pathInfo + ai[20] * 12 + 0);
                pos[1] = *(int16_t *)(pathInfo + ai[20] * 12 + 2);
                pos[2] = *(int16_t *)(pathInfo + ai[20] * 12 + 4);
            } else {
                *(uint32_t *)(ai + 4) &= ~0x80000;
                return;
            }
        } else {
            uint8_t *other = (uint8_t *)gGobjArray[*(int16_t *)(ai + 16)];
            uint8_t *model = *(uint8_t **)(other + 8);

            if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && !(model[8] & 0x10) && *(int32_t *)(other + 12)) {
                int32_t *m = **(int32_t ***)(model + 24);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1] - 8;
            } else {
                int32_t *m = *(int32_t **)(*(uint8_t **)(other + 8) + 12);
                pos[0] = m[5];
                pos[1] = m[6];
                pos[2] = m[7];
                pos[1] = -pos[1];
            }
        }
        AnimateGobjRequestAim(gobj, pos, 0, 0, 1, 0, 3);
        return;
    }
    if (target < 0)
        return;
    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 8)) {
        int type = 7;
        int none = 0;
        int32_t *aim;
        int weapon;
        uint8_t *tg = (uint8_t *)gGobjArray[target];

        if ((**(uint32_t **)(gobj + 20) & 0x20000)
            || !(target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))) {
            if ((target == *(int16_t *)(gPlayerInfo[0] + 2) || (gMultiPlayerFlag && target == *(int16_t *)(sf_gPlayer2Info[0] + 2)))
                && mLosOverride[3] >= 0
                && (*(uint8_t **)(gobj + 28) == 0 || (*(uint32_t *)(*(uint8_t **)(gobj + 28) + 12) & 0x30) || mLosOverride[3] > 0)) {
                tpos[0] = mLosOverride[0];
                tpos[1] = mLosOverride[1];
                tpos[2] = mLosOverride[2];
            } else {
                uint8_t *model = *(uint8_t **)(tg + 8);

                if ((*(uint32_t *)(*(uint8_t **)(model + 16) + 40) & 0x400000) && !(model[8] & 0x10) && *(int32_t *)(tg + 12)) {
                    int32_t *m = **(int32_t ***)(model + 24);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1] - 8;
                } else {
                    int32_t *m = *(int32_t **)(*(uint8_t **)(tg + 8) + 12);
                    tpos[0] = m[5];
                    tpos[1] = m[6];
                    tpos[2] = m[7];
                    tpos[1] = -tpos[1];
                }
            }
            aim = tpos;
        } else {
            if (!(*(uint32_t *)(ai + 4) & 0x1000))
                none = 1;
            aim = *(int32_t **)(*(uint8_t **)(gobj + 28) + 8);
        }
        if (gobj == gPlayerInfo[0] || gobj == sf_gPlayer2Info[0])
            weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        else
            weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36) & 0x3f;
        if (weapon == 0)
            type = 3;
        if (!none)
            AnimateGobjRequestAim(gobj, aim, 0, 0, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
        else
            AnimateGobjRequestAim(gobj, 0, 0, 1, gobj[2] & 1, *(int16_t *)(gobj + 2) != aimID, type);
    }
#undef BIT_ARRAY_TEST
}
