#include "sf/recovered.h"

/* iCollisionGobjBasicUpdate_PathMovement: SYPHON.MAP name by position (SF2 prototype 0x8008DB58, same 1040-byte size). */

/* iCollisionGobjBasicUpdate_PathMovement (SYPHON.MAP name by position: SF2 prototype 0x8008DB58, same 1040-byte size,
 * same EGSMathFIXMul pattern). Clears the gobj's path contact flags, then (when active) measures the collision
 * position against the current path leg plane (end point and normal kept in the work block at +0x78/+0x88): the
 * distance goes to *dist; when it is under 19649 the gobj is pushed back along the normal, flagged as touching
 * (0x100000 | 2) and as standing (0x40000) or sliding (0x1000000) by the normal's slope, and a gobj facing into the
 * leg is also marked standing. Field names are authored. */

void iCollisionGobjBasicUpdate_PathMovement(void *gobj_, void *coll_, uint8_t active, int32_t *point, int32_t *dist)
{
    typedef struct SfPmVec { int32_t x, y, z, pad; } SfPmVec;

    typedef struct SfPmCollision {
        uint8_t pad_000[80];
        SfPmVec pos_50;
        uint8_t pad_060[244];
        uint32_t flags_154;
        uint8_t *work_158;
    } SfPmCollision;

    typedef struct SfPmInfo { uint8_t pad_00[8]; int16_t speed_08; } SfPmInfo;

    typedef struct SfPmGobj {
        uint8_t pad_00[8];
        uint8_t *model_08;
        SfPmCollision *collision_0c;
        uint8_t pad_10[8];
        SfPmInfo *info_18;
    } SfPmGobj;
#define gobj ((SfPmGobj *)gobj_)
#define coll ((SfPmCollision *)coll_)

    extern SfPmVec mCollisionDetectorOffset;
    SfPmVec end;
    SfPmVec normal;
    SfPmVec pos;
    SfPmVec move;
    SfPmVec delta;
    int32_t plane[2];
    SfPmVec axis;
    int32_t facing[2];
    uint32_t flags;
    uint8_t wasStanding;
    uint8_t wasTouching;
    int32_t d;

    flags = gobj->collision_0c->flags_154;
    gobj->collision_0c->flags_154 = flags & ~0x100000;
    gobj->collision_0c->flags_154 &= ~0x80;
    gobj->collision_0c->flags_154 &= ~2;
    gobj->collision_0c->flags_154 &= ~0x40000;
    gobj->collision_0c->flags_154 &= ~0x1000000;
    wasStanding = (flags >> 18) & 1;
    wasTouching = (flags >> 1) & 1;
    if (active) {
    uint8_t *work;

    move = mCollisionDetectorOffset;
    work = coll->work_158;
    end = *(SfPmVec *)(work + 120);
    normal = *(SfPmVec *)(work + 136);
    pos = gobj->collision_0c->pos_50;
    delta.x = point[0] - end.x;
    delta.y = point[1] - end.y;
    delta.z = point[2] - end.z;
    delta.x <<= 12;
    delta.y <<= 12;
    delta.z <<= 12;
    delta.x += pos.x;
    delta.y += pos.y;
    delta.z += pos.z;
    *dist = EGSMathFIXMul(delta.x, normal.x) + EGSMathFIXMul(delta.y, normal.y) + EGSMathFIXMul(delta.z, normal.z);
    if (*dist < 19649) {
        d = -(EGSMathFIXMul(pos.x, normal.x) + EGSMathFIXMul(pos.y, normal.y) + EGSMathFIXMul(pos.z, normal.z));
        gobj->collision_0c->flags_154 |= 0x100000;
        gobj->collision_0c->flags_154 |= 2;
        plane[0] = d;
        if (normal.y >= 2896) {
            gobj->collision_0c->flags_154 |= 0x40000;
        } else {
            gobj->collision_0c->flags_154 |= 0x1000000;
        }
        move.x = EGSMathFIXMul(normal.x, -*dist);
        move.y = EGSMathFIXMul(normal.y, -*dist);
        move.z = EGSMathFIXMul(normal.z, -*dist);
        if (!(gobj->collision_0c->flags_154 & 0x40000) && (wasStanding || !wasTouching) && gobj->info_18->speed_08 > 0) {
            int16_t *m = *(int16_t **)(gobj->model_08 + 12);

            axis.x = m[2];
            axis.y = m[5];
            axis.z = m[8];
            axis.y = -axis.y;
            facing[0] = axis.x * normal.x + axis.z * normal.z;
            if (facing[0] < 0) {
                gobj->collision_0c->flags_154 |= 0x40000;
            }
        }
    }
    gobj->collision_0c->pos_50.x += move.x;
    gobj->collision_0c->pos_50.y += move.y;
    gobj->collision_0c->pos_50.z += move.z;
    } else {
        *dist = 0x7FFFFFFF;
    }
}