#include "sf/recovered.h"

/* iCollisionGobjUpdateFallState (SYPHON.MAP; LevelGetDeathLandDistance). Clears the landing flags (0x100 hard
 * landing, 0x200, 0x400, 0x80000) of the collision object and sets them again from the old flags, the drop from the
 * last ground height (+0x158 -> +0x170) and the level's death-landing distance; finally remembers the current
 * height as the last ground height while airborne/grabbing. Returns 1. Field and local names are authored. */

int32_t iCollisionGobjUpdateFallState(uint8_t *gobj)
{
#define FS_COLL(g) (*(uint8_t **)((g) + 0xC))
#define FS_FLAGS(g) (*(uint32_t *)(FS_COLL(g) + 0x154))
#define FS_GRABBING(g) ((g) && FS_COLL(g) && *(uint8_t **)(FS_COLL(g) + 0x160) && **(uint8_t **)(FS_COLL(g) + 0x160) == 1)
    typedef struct { int32_t vx, vy, vz, pad; } FsVector;
    FsVector velocity;
    FsVector position;
    int32_t deathDistance;
    uint32_t old;
    uint8_t wasHard, b17, b19;
    int32_t lastY;
    int32_t drop;

    deathDistance = LevelGetDeathLandDistance();
    old = FS_FLAGS(gobj);
    FS_FLAGS(gobj) = old & ~0x100;
    FS_FLAGS(gobj) &= ~0x200;
    FS_FLAGS(gobj) &= ~0x400;
    FS_FLAGS(gobj) &= ~0x80000;
    velocity = *(FsVector *)(FS_COLL(gobj) + 0x20);
    {
        uint8_t *coll = FS_COLL(gobj);
        lastY = *(int32_t *)(*(uint8_t **)(coll + 0x158) + 0x170);
        wasHard = (old >> 8) & 1;
        b17 = (old >> 17) & 1;
        b19 = (old >> 19) & 1;
        position.vx = *(int16_t *)(coll + 0x108);
        position.vy = *(int16_t *)(coll + 0x10A);
        position.vz = *(int16_t *)(coll + 0x10C);
    }
    if (FS_GRABBING(gobj) || *(int32_t *)(FS_COLL(gobj) + 0x184) != 0 || lastY == (int32_t)0x80000001) {
        drop = 0;
    } else {
        drop = lastY - position.vy;
    }
    if (wasHard || (deathDistance < drop && b19 && !b17)) {
        if (FS_FLAGS(gobj) & 2) {
            FS_FLAGS(gobj) |= 0x200;
        } else {
            FS_FLAGS(gobj) |= 0x80000;
            if (drop > 704) FS_FLAGS(gobj) |= 0x100;
        }
    } else if (b19 || velocity.vy < -73626) {
        if ((FS_FLAGS(gobj) & 0x40000) || FS_GRABBING(gobj)) {
            if (drop > 288) FS_FLAGS(gobj) |= 0x400;
        } else {
            FS_FLAGS(gobj) |= 0x80000;
        }
    }
    if ((FS_FLAGS(gobj) & 2) || FS_GRABBING(gobj) || *(int32_t *)(FS_COLL(gobj) + 0x184) != 0 || lastY == (int32_t)0x80000001) {
        *(int32_t *)(*(uint8_t **)(FS_COLL(gobj) + 0x158) + 0x170) = position.vy;
    }
    return 1;
#undef FS_COLL
#undef FS_FLAGS
#undef FS_GRABBING
}