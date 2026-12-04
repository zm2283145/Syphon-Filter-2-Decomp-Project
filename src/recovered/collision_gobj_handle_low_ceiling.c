#include "sf/recovered.h"

/* iCollisionGobjHandleLowCeiling (SYPHON.MAP; iCollisionGobjGetLowCeilingBox). When the collision object is in
 * low-ceiling mode (flag 0x10000000 at +0x154, gobj type byte != 9) the next position (position + velocity/4096)
 * is measured against the low-ceiling box plane; if it is within half the box height minus 19 units the velocity
 * is pushed along the (outward) plane normal. Field and local names are authored. */

void iCollisionGobjHandleLowCeiling(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } LcVector;
    typedef struct {
        uint8_t pad_00[0x40];
        int32_t position[3];
        uint8_t pad_4c[4];
        int32_t velocity[3];
        uint8_t pad_5c[0xF8];
        uint32_t flags_154;
    } LcCollision;
    typedef struct {
        uint8_t pad_00[4];
        LcVector origin;
        uint8_t pad_14[0xC];
        int16_t normal[3];
        uint8_t pad_26[0x16];
        int32_t height_3c;
    } LcBox;
    LcVector point;
    LcVector normal;
    LcVector origin;
    LcVector delta;
    LcVector push;
    LcVector step;
    LcBox *box;
    int32_t dist;
    int32_t half;

    if (!(((LcCollision *)*(uint8_t **)(gobj + 0xC))->flags_154 & 0x10000000)) return;
    if ((*(uint8_t **)(gobj + 0x10))[0xC] == 9) return;
    step.vx = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[0] / 4096;
    step.vy = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[1] / 4096;
    step.vz = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[2] / 4096;
    point.vx = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[0] + step.vx;
    point.vy = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[1] + step.vy;
    point.vz = ((LcCollision *)*(uint8_t **)(gobj + 0xC))->position[2] + step.vz;
    iCollisionGobjGetLowCeilingBox(gobj, (void **)&box);
    normal.vx = box->normal[0];
    normal.vy = box->normal[1];
    normal.vz = box->normal[2];
    origin = box->origin;
    half = box->height_3c / 2;
    delta.vx = point.vx - origin.vx;
    delta.vy = point.vy - origin.vy;
    delta.vz = point.vz - origin.vz;
    { int32_t *dp = &dist; *dp = delta.vx * normal.vx + delta.vy * normal.vy + delta.vz * normal.vz; }
    if (dist < 0) {
        normal.vx = -normal.vx;
        normal.vy = -normal.vy;
        normal.vz = -normal.vz;
        dist = -dist;
    }
    half -= 19;
    if (dist < half << 12) {
        push.vx = normal.vx * (half / 2);
        push.vy = normal.vy * (half / 2);
        push.vz = normal.vz * (half / 2);
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[0] += push.vx;
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[1] += push.vy;
        ((LcCollision *)*(uint8_t **)(gobj + 0xC))->velocity[2] += push.vz;
    }
}