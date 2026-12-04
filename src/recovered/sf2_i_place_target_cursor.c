#include "sf/recovered.h"

/* iPlaceTargetCursor: SYPHON.MAP name. Per-frame target cursor update: picks the cursor type (1 sniper/aim,
 * 2 sniper, 3 crossbow, 4 grenade), (re)creates it, tracks the aim point (+5304..+5312) and draws it. */
void iPlaceTargetCursor(uint8_t *iface)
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
    extern void iConstrainTargetPos(uint8_t *iface, int32_t *pos);
    extern void iDeleteTargetCursor(uint8_t *iface);
    extern int iAddTargetCursor(uint8_t *iface, int type);
    extern int iModifyTargetAnimateFactor(uint8_t *iface, int delta);
    extern void iGetTargetCursorPosition(uint8_t *gobj, int32_t *pos);
    extern int32_t *SniperGetTarget(uint8_t *player, int32_t *index);
    extern void EGSDisplayTransformWorldPointToScreen(int32_t *in, uint8_t *camera, int32_t *out);
    extern void iDrawTargetCursor(uint8_t *iface, int32_t *pos, int locked);
    extern void iDrawSniperCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawCrossbowCursor(uint8_t *iface, int32_t *pos, int locked, int sort);
    extern void iDrawGrenadeCursor(uint8_t *iface, int32_t *pos, uint8_t *model, int locked, int sort);
    extern void PlayerDetermineGrenadeInitialConditions(uint8_t *player, int32_t *vel, int32_t *start);
    extern void iDrawGrenadeArc(uint8_t *iface, int32_t *vel, int32_t *pos, int32_t *start);
    uint8_t *gobj = *(uint8_t **)(iface + 32);
    uint8_t *player = *(uint8_t **)gobj;
    uint8_t *camera = **(uint8_t ***)(gobj + 224);
    int32_t pos[3];
    int32_t target;
    int scoped;
    int type;
    int locked;
    int cur;
    int sort;

    scoped = 0;
    if (*(*(uint8_t **)(player + 32) + 1352) != 0) {
        int16_t *model = *(int16_t **)(player + 20);
        if (*model >= 0 && (!gMultiPlayerFlag || (*(uint32_t *)model & 0x800000)))
            scoped = 1;
    }
    type = 0;
    if ((uint8_t)SniperModeHasCursor((const SfSniperOwner *)player)) {
        uint8_t *obj = *(uint8_t **)(player + 16);
        if (obj[12] != 8 || (BIT_ARRAY_TEST(obj, 21) && (uint32_t)(*(int32_t *)(*(uint8_t **)(player + 32) + 204) - 22) >= 2))
            type = 1;
    }
    locked = 0;
    cur = *(int32_t *)(iface + 5316);
    target = -1;
    if ((scoped || type) && *(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0) {
        if (scoped) {
            type = 1;
        } else {
            switch (*(uint32_t *)(*(uint8_t **)(player + 32) + 204)) {
            case 17:
                type = 3;
                break;
            case 22:
            case 23:
                type = 4;
                break;
            default:
                type = 2;
                break;
            }
        }
        if (cur != type) {
            if (cur != 0)
                iDeleteTargetCursor(iface);
            if (!iAddTargetCursor(iface, type))
                type = 0;
            cur = type;
        }
        if (cur != 0) {
            iModifyTargetAnimateFactor(iface, 1);
            if (scoped) {
                iGetTargetCursorPosition(*(uint8_t **)(iface + 32), pos);
            } else {
                int32_t *p = SniperGetTarget(player, &target);
                pos[0] = p[0];
                pos[1] = p[1];
                pos[2] = p[2];
            }
            if (scoped && *(int32_t *)(iface + 84) > 0)
                iConstrainTargetPos(iface, pos);
            if ((uint32_t)(pos[0] - *(int32_t *)(iface + 5304) + 16) < 33 &&
                (uint32_t)(pos[1] - *(int32_t *)(iface + 5308) + 16) < 33 &&
                (uint32_t)(pos[2] - *(int32_t *)(iface + 5312) + 16) < 33) {
                if (*(int32_t *)(iface + 84) < 4)
                    locked = 1;
            } else {
                *(int32_t *)(iface + 5304) = pos[0];
                *(int32_t *)(iface + 5308) = pos[1];
                *(int32_t *)(iface + 5312) = pos[2];
                locked = 1;
            }
        }
    } else {
        if (iModifyTargetAnimateFactor(iface, -1) < 0)
            return;
        pos[0] = *(int32_t *)(iface + 5304);
        pos[1] = *(int32_t *)(iface + 5308);
        pos[2] = *(int32_t *)(iface + 5312);
        locked = 1;
    }
    if (cur != 4) {
        EGSDisplayTransformWorldPointToScreen(pos, camera, pos);
        pos[1] = -pos[1];
    }
    if (cur == 0)
        return;
    if (cur == 1) {
        iDrawTargetCursor(iface, pos, locked);
        return;
    }
    if (target >= 0)
        sort = (int16_t)EGSDisplayHMDSortOffset(**(uint8_t ***)(*(uint8_t **)(iface + 32) + 224), *(uint8_t **)((uint8_t *)gGobjArray[target] + 8));
    else
        sort = 0;
    switch (cur) {
    case 0:
    case 1:
        break;
    case 2:
        iDrawSniperCursor(iface, pos, locked, sort);
        break;
    case 3:
        iDrawCrossbowCursor(iface, pos, locked, sort);
        break;
    case 4:
        iDrawGrenadeCursor(iface, pos, *(uint8_t **)(player + 20) + 108, locked, sort);
        if (!(*(uint32_t *)(*(uint8_t **)(iface + 32) + 52) & 1)) {
            int32_t vel[4];
            int32_t start[4];

            PlayerDetermineGrenadeInitialConditions(player, vel, start);
            iDrawGrenadeArc(iface, vel, pos, start);
        } else {
            iDrawGrenadeArc(iface, 0, 0, 0);
        }
        break;
    }
#undef BIT_ARRAY_TEST
}
