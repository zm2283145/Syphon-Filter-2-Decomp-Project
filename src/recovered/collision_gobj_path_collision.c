#include "sf/recovered.h"

/* iCollisionGobjBasicUpdate_PathCollision: SYPHON.MAP name by position (SF2 prototype, same 1212-byte size, three EGSMathFIXMul calls). */

/* iCollisionGobjBasicUpdate_PathCollision (SYPHON.MAP name by position: SF2 prototype, same 1212-byte size and three
 * EGSMathFIXMul calls). Keeps a gobj on a path leg (end points at +0x44/+0x54, length at +0x64, unit direction at
 * +0x68): projects the collision position onto the leg and pushes it back inside the leg's ends or towards the leg
 * line when it strays sideways; past an end on steep ground the leg and the gobj are flagged as standing. The push is
 * damped to 3/4 unless the leg's 0x80 flag (cleared on exit) asks for the full push. Field names are authored. */

void iCollisionGobjBasicUpdate_PathCollision(void *gobj_, void *coll_, void *leg_, int32_t *point)
{
    typedef struct SfPcVec { int32_t x, y, z, pad; } SfPcVec;

    typedef struct SfPcLeg {
        uint8_t pad_00[64];
        uint32_t flags_40;
        SfPcVec a_44;
        SfPcVec b_54;
        int32_t length_64;
        SfPcVec dir_68;
    } SfPcLeg;

    typedef struct SfPcCollision {
        uint8_t pad_000[80];
        SfPcVec pos_50;
        uint8_t pad_060[244];
        uint32_t flags_154;
        uint8_t *work_158;
    } SfPcCollision;

    typedef struct SfPcGobj {
        uint8_t pad_00[12];
        SfPcCollision *collision_0c;
    } SfPcGobj;

    extern SfPcVec mCollisionDetectorOffset;
    SfPcVec a;
    SfPcVec b;
    SfPcVec dir;
    SfPcVec end;
    SfPcVec normal;
    SfPcVec move;
    SfPcVec pos;
    SfPcVec p;
    SfPcVec rel;
    SfPcVec perp;
    int32_t dot[2];
    int32_t length;
    uint8_t *work;

#define gobj ((SfPcGobj *)gobj_)
#define coll ((SfPcCollision *)coll_)
#define leg ((SfPcLeg *)leg_)
    length = leg->length_64;
    dir = leg->dir_68;
    a = leg->a_44;
    b = leg->b_54;
    work = coll->work_158;
    end = *(SfPcVec *)(work + 120);
    normal = *(SfPcVec *)(work + 136);
    if (length != 0 || a.y == b.y) {
        move = mCollisionDetectorOffset;
        pos = gobj->collision_0c->pos_50;
        pos.x /= 4096;
        pos.y /= 4096;
        pos.z /= 4096;
        p.x = point[0] + pos.x;
        p.y = point[1] + pos.y;
        p.z = point[2] + pos.z;
        rel.x = p.x - a.x;
        rel.y = p.y - a.y;
        rel.z = p.z - a.z;
        if (a.x != b.x || a.y != b.y || a.z != b.z) {

            dot[0] = rel.x * dir.x + rel.z * dir.z;
            if (dot[0] <= 0) {
                if (dot[0] < -3) {
                    move.x = -(rel.x << 12);
                    move.z = -(rel.z << 12);
                    move.y = -((rel.y & (rel.y >> 31)) << 12);
                }
                if (normal.y < 2896 && a.y <= b.y) {
                    leg->flags_40 |= 4;
                    gobj->collision_0c->flags_154 |= 0x40000;
                }
            } else if (dot[0] >= length) {

                if (length + 3 < dot[0]) {
                    int32_t up;
                    int32_t mask;

                    move.x = (b.x - p.x) << 12;
                    up = b.y - p.y;
                    mask = -(up > 0);
                    move.y = (up & mask) << 12;
                    move.z = (b.z - p.z) << 12;
                }
                if (normal.y < 2896 && b.y <= a.y) {
                    leg->flags_40 |= 4;
                    gobj->collision_0c->flags_154 |= 0x40000;
                }
            } else {
                int32_t across;

                perp.x = dir.z;
                perp.y = 0;
                perp.z = -dir.x;
                {
                    int32_t v = rel.x * perp.x + rel.z * perp.z;

                    across = __builtin_abs(v);
                    dot[1] = v;
                }
                if (across >= 26209) {
                    move.x = EGSMathFIXMul(perp.x, -dot[1]);
                    move.y = EGSMathFIXMul(perp.y, -dot[1]);
                    move.z = EGSMathFIXMul(perp.z, -dot[1]);
                }
            }
        } else {
            move.x = -(rel.x << 12);
            move.y = 0;
            move.z = -(rel.z << 12);
        }
        if (!(leg->flags_40 & 0x80)) {
            move.x *= 3;
            move.y *= 3;
            move.z *= 3;
            move.x /= 4;
            move.y /= 4;
            move.z /= 4;
        }
        gobj->collision_0c->pos_50.x += move.x;
        gobj->collision_0c->pos_50.y += move.y;
        gobj->collision_0c->pos_50.z += move.z;
    }
    leg->flags_40 &= ~0x80;
}