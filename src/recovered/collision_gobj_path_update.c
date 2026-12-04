#include "sf/recovered.h"

/* iCollisionGobjBasicUpdate_Path: SYPHON.MAP name by position (SF2 prototype 0x8008E424, same 912-byte size). */

/* iCollisionGobjBasicUpdate_Path (SYPHON.MAP name by position: SF2 prototype 0x8008E424, same 912-byte size; it sits
 * between iCollisionGobjBasicUpdate_PathCollision and CollisionGobjBasicUpdate_PathHuman). One path-collision step:
 * refreshes the leg when flagged (0x40), runs the path physics, velocity, plane movement and (for type-3 gobjs) leg
 * collision, moves the gobj, stores the leg height under the gobj at coll+0x106 (clamped to -32767) and, when asked,
 * the projection translation and the low end of a steep leg, then updates the fall state, airborne state and rotation.
 * Field names are authored. */

void iCollisionGobjBasicUpdate_Path(void *gobj_, void *coll_, int32_t *point, int32_t arg, uint8_t project)
{
    typedef struct SfPuVec { int32_t x, y, z, pad; } SfPuVec;

    typedef struct SfPuLeg {
        uint8_t pad_00[64];
        uint32_t flags_40;
        SfPuVec a_44;
        SfPuVec b_54;
        uint8_t pad_64[296];
        int32_t floor_18c;
    } SfPuLeg;

    typedef struct SfPuCollision {
        SfPuVec pos_00;
        uint8_t pad_010[242];
        uint8_t type_102;
        uint8_t pad_103[3];
        int16_t floor_106;
        uint8_t pad_108[76];
        SfPuLeg *work_154_unused;
        uint8_t *work_158;
        uint8_t pad_15c[40];
        int32_t busy_184;
    } SfPuCollision;

    typedef struct SfPuGobj {
        uint8_t pad_00[12];
        SfPuCollision *collision_0c;
    } SfPuGobj;

    extern void iCollisionGobjBasicUpdate_PathLegUpdate();

    extern void iCollisionGobjBasicUpdate_PathPhysics(SfPuGobj *gobj, SfPuCollision *coll, SfPuLeg *leg, int32_t arg);

    extern void MovementGobjUpdateVelocity(SfPuGobj *gobj, int32_t a, int32_t b);

    extern void iCollisionGobjBasicUpdate_PathMovement(SfPuGobj *gobj, SfPuCollision *coll, uint8_t active, int32_t *point,
                                                       int32_t *dist);

    extern void iCollisionGobjBasicUpdate_PathCollision(SfPuGobj *gobj, SfPuCollision *coll, SfPuLeg *leg, int32_t *point);

    extern void MovementGobjUpdatePosition(SfPuGobj *gobj, int32_t a, int32_t b);

    extern void iCollisionGobjUpdateFallState(SfPuGobj *gobj);

    extern void iCollisionGobjBasicUpdateInAir(SfPuGobj *gobj, int32_t dist);

    extern void iCollisionGobjUpdateRotation(SfPuGobj *gobj);
    int32_t dist;
    uint8_t active;
    uint8_t type;
    SfPuLeg *leg;
    int32_t y;
#define gobj ((SfPuGobj *)gobj_)
#define coll ((SfPuCollision *)coll_)

    type = gobj->collision_0c->type_102;
    active = 0;
    if (gobj->collision_0c->busy_184 == 0)
        active = type != 0;
    leg = (SfPuLeg *)coll->work_158;
    if (leg->flags_40 & 0x40)
        iCollisionGobjBasicUpdate_PathLegUpdate(gobj, coll, leg, active, point);
    iCollisionGobjBasicUpdate_PathPhysics(gobj, coll, leg, arg);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    iCollisionGobjBasicUpdate_PathMovement(gobj, coll, active, point, &dist);
    leg->flags_40 &= ~4;
    if (active && type == 3)
        iCollisionGobjBasicUpdate_PathCollision(gobj, coll, leg, point);
    MovementGobjUpdatePosition(gobj, 1, 0);
    {
    SfPuVec a;
    SfPuVec b;
    SfPuVec end;
    SfPuVec normal;
    SfPuVec pos;
    SfPuVec delta;
    uint8_t *work;

    a = leg->a_44;
    b = leg->b_54;
    work = coll->work_158;
    end = *(SfPuVec *)(work + 120);
    normal = *(SfPuVec *)(work + 136);
    pos = gobj->collision_0c->pos_00;
    delta.x = b.x - a.x;
    delta.y = b.y - a.y;
    delta.z = b.z - a.z;
    if (delta.x == 0 && delta.z == 0) {
        y = a.y;
        if (b.y < y)
            y = b.y;
    } else {
        if (__builtin_abs(delta.x) > __builtin_abs(delta.z))
            y = a.y + delta.y * (pos.x - a.x) / delta.x;
        else
            y = a.y + delta.y * (pos.z - a.z) / delta.z;
    }
    if (y < -32767)
        y = -32767;
    gobj->collision_0c->floor_106 = y;
    if (project) {
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, (uint8_t *)leg + 372);
        if (normal.y < 2896) {
            y = a.y;
            if (b.y < y)
                y = b.y;
            leg->floor_18c = y;
        }
    }
    }
    iCollisionGobjUpdateFallState(gobj);
    iCollisionGobjBasicUpdateInAir(gobj, dist);
    iCollisionGobjUpdateRotation(gobj);
}