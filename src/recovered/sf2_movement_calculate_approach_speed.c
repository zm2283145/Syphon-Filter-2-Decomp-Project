#include "sf/recovered.h"

#include "sf/recovered.h"

/* MovementCalculateApproachSpeed: SYPHON.MAP name. Closing speed of 'gobj' toward 'target': the relative velocity
 * projected on the unit vector from gobj to target. With 'useTracker' set and a player target, the player's camera
 * tracker supplies the target position (y negated) and velocity. */
int MovementCalculateApproachSpeed(uint8_t *gobj, uint8_t *target, uint32_t useTracker)
{
    typedef struct { int x; int y; int z; int w; } Vec4;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info;
    Vec4 dir;
    Vec4 rel;
    Vec4 pos;
    Vec4 tpos;
    Vec4 tvel;
    struct { int v; int pad; } speed;
    uint8_t *tracker;
    uint8_t *m;

    if ((uint8_t)useTracker && (target == gPlayerInfo[0] || target == sf_gPlayer2Info)) {
        tracker = *(uint8_t **)(*(uint8_t **)(target + 32) + 224);
    } else {
        tracker = 0;
    }
    pos = *(Vec4 *)*(uint8_t **)(gobj + 12);
    if (!tracker) {
        tpos = *(Vec4 *)*(uint8_t **)(target + 12);
    } else {
        m = **(uint8_t ***)tracker;
        tpos.x = *(int *)(m + 20);
        tpos.y = *(int *)(m + 24);
        tpos.z = *(int *)(m + 28);
        tpos.y = -tpos.y;
    }
    dir.x = tpos.x - pos.x;
    dir.y = tpos.y - pos.y;
    dir.z = tpos.z - pos.z;
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    pos = *(Vec4 *)(*(uint8_t **)(gobj + 12) + 32);
    if (!tracker) {
        tvel = *(Vec4 *)(*(uint8_t **)(target + 12) + 32);
    } else {
        tvel = *(Vec4 *)(tracker + 32);
    }
    rel.x = pos.x - tvel.x;
    rel.y = pos.y - tvel.y;
    rel.z = pos.z - tvel.z;
    speed.v = EGSMathFIXMul(rel.x, dir.x) + EGSMathFIXMul(rel.y, dir.y) + EGSMathFIXMul(rel.z, dir.z);
    return speed.v;
}


