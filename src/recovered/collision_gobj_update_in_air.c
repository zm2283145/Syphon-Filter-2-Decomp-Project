#include "sf/recovered.h"

/* iCollisionGobjUpdateInAir: SYPHON.MAP name by position (SF2 prototype 0x800A40A0, 940 bytes, same callees).  SF2 (1156 bytes) adds a tail: on levels 5/6 a gobj of class 8 standing (dist < 65) on a steep-enough flagged face posts collision message 24/4 to the face's owner when that owner's type byte is 0.*/

/* iCollisionGobjUpdateInAir (SYPHON.MAP name by position: SF2 prototype 0x800A40A0, 940 bytes, calls
 * iCollisionGobjGetFaceBelow, ShadowCalculateProjectionMatrix and ShadowCalculateProjectionMatrixTranslation).
 * Updates a gobj's airborne/sliding state: finds the face below, records it (0x800922D0), tags the gobj when the face
 * is of class 3, stores the face's first vertex and normal in the collision work block and recomputes its projection
 * matrix, then sets the sliding flag (0x20000) on steep ground or clears it once the gobj is off the ground.
 * Field names and the callee name CollisionGobjSetFaceDepthInfo (0x800922D0, SF3-only) are authored guesses. */

void iCollisionGobjUpdateInAir(void *gobj_)
{
    typedef struct SfAirVec { int32_t x, y, z, pad; } SfAirVec;

    typedef struct SfAirShort { int16_t x, y, z; } SfAirShort;

    typedef struct SfAirFace {
        uint8_t pad_00[8];
        SfAirShort *normal_08;
        uint8_t pad_0c[2];
        int16_t normal_y_0e;
        uint8_t pad_10[4];
        int32_t class_14;
        SfAirShort *vertex_18;
    } SfAirFace;

    typedef struct SfAirDetector { uint8_t type_00; } SfAirDetector;

    typedef struct SfAirCollision {
        uint8_t pad_000[340];
        uint32_t flags_154;
        uint8_t *work_158;
        uint8_t pad_15c[4];
        SfAirDetector *detector_160;
    } SfAirCollision;

    typedef struct SfAirGobj {
        uint8_t pad_00[8];
        uint8_t *model_08;
        SfAirCollision *collision_0c;
        uint32_t *bits_10;
    } SfAirGobj;

    extern uint8_t iCollisionGobjGetFaceBelow(SfAirGobj *gobj, SfAirFace **face, int32_t *y, int32_t *dist);

    extern void CollisionGobjSetFaceDepthInfo(SfAirGobj *gobj, SfAirFace *face);

    extern uint16_t gSysInfo;
    extern int32_t ShadowCalculateProjectionMatrix(SfAirVec *normal, uint8_t *matrix);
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
    SfAirFace *face;
    int32_t y;
    int32_t dist;
    uint8_t onGround;
    int32_t valid;
    uint8_t *work;

#define gobj ((SfAirGobj *)gobj_)
    if (gobj == 0 || gobj->collision_0c == 0 || gobj->collision_0c->detector_160 == 0)
        return;
    if (gobj->collision_0c->detector_160->type_00 == 1) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    } else {
        if (gobj->collision_0c->flags_154 & 2)
            gobj->collision_0c->flags_154 &= ~0x80;
        if (gobj->collision_0c->flags_154 & 0x40000)
            gobj->collision_0c->flags_154 &= ~0x20000;
    }
    onGround = iCollisionGobjGetFaceBelow(gobj, &face, &y, &dist);
    CollisionGobjSetFaceDepthInfo(gobj, face);
    if (face && face->class_14 == 3)
        gobj->model_08[11] |= 0x80;
    else
        gobj->model_08[11] &= 0x7F;
    {
    SfAirVec end;
    SfAirVec normal;
    uint8_t *w;

    work = gobj->collision_0c->work_158;
    if (face && !BIT_ARRAY_TEST(gobj->bits_10, 36)) {
        SfAirShort *v = face->vertex_18;
        SfAirShort *n = face->normal_08;

        end.x = v->x;
        end.y = v->y;
        end.z = v->z;
        normal.x = n->x;
        normal.y = n->y;
        normal.z = n->z;
        valid = ShadowCalculateProjectionMatrix(&normal, work + 372);
        ShadowCalculateProjectionMatrixTranslation((uint8_t *)gobj, work + 372);
    } else {
        valid = 0;
        end.x = 0;
        end.y = 0;
        end.z = 0;
        normal.x = 0;
        normal.y = 0;
        normal.z = 0;
    }
    w = gobj->collision_0c->work_158;
    *(SfAirVec *)(w + 120) = end;
    *(SfAirVec *)(w + 136) = normal;
    }
    ((struct { uint32_t low : 1; uint32_t valid : 1; uint32_t high : 30; } *)(work + 64))->valid = valid;
    if (((onGround && dist < 65 && face->normal_y_0e < 2896) || (gobj->collision_0c->flags_154 & 2)) &&
        gobj->collision_0c->detector_160->type_00 != 1 && !(gobj->collision_0c->flags_154 & 0x40000)) {
        gobj->collision_0c->flags_154 &= ~0x80;
        gobj->collision_0c->flags_154 |= 0x20000;
    } else if ((!onGround || dist >= 65) && gobj->collision_0c->detector_160->type_00 != 1 &&
               !(gobj->collision_0c->flags_154 & 2)) {
        gobj->collision_0c->flags_154 |= 0x80;
        gobj->collision_0c->flags_154 &= ~0x20000;
    }
    if ((uint16_t)(gSysInfo - 5) < 2 && face && *(int32_t *)face && dist < 65 && face->normal_y_0e >= 2896 &&
        ((uint8_t *)gobj->bits_10)[12] == 8) {
        int32_t id = ((uint32_t)(*(uint16_t *)((uint8_t *)face + 18) << 18) >> 22) - 1;
        if (((uint8_t *)gGobjArray[id])[38] == 0)
            SysPostMessage(24, 4, *(int16_t *)((uint8_t *)gobj + 2), id, 0, 0, 0, 0);
    }
#undef BIT_ARRAY_TEST
}