#include "sf/recovered.h"

/* WhichBoneIsHit (SYPHON.MAP name by position, SF2 prototype 0x80083D38 with the same size and references)
 * The file-scope helper types/declarations share the definition's first line because the matcher extracts each
 * function from the start of the line that holds its name. */
typedef struct { int32_t vx, vy, vz, pad; } SfBoneVector; extern int32_t rightHitMinCos; extern int32_t leftHitMinCos; extern int32_t frontHitMinCos; extern int32_t backHitMinCos; extern uint8_t mWhichBoneIsHitInit; extern int8_t mBoneHitTorso[]; extern int8_t mBoneHitRight[]; extern int8_t mBoneHitLeft[]; extern int8_t mBoneHitFrontBack[]; extern int32_t rand(void); int32_t WhichBoneIsHit(uint8_t *gobj, SfBoneVector *hitDir, int8_t **bones, int32_t *part)
{
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = (a).vx * (b).vx + (a).vy * (b).vy + (a).vz * (b).vz; *d_ /= 4096; })
    SfBoneVector dir;
    SfBoneVector side;
    SfBoneVector facing;
    int32_t dot;
    int32_t pick;
    uint32_t flags;
    int16_t *m;

    pick = rand();
    m = *(int16_t **)(gobj + 0xC);
    flags = 0;
    facing.vx = m[2];
    facing.vy = m[5];
    facing.vz = m[8];
    facing.vy = -facing.vy;
    pick &= 3;
    if (mWhichBoneIsHitInit) {
        rightHitMinCos = rcos(455);
        leftHitMinCos = rcos(455);
        frontHitMinCos = rcos(739);
        backHitMinCos = rcos(739);
        mWhichBoneIsHitInit = 0;
    }
    dir = *hitDir;
    dir.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    facing.vy = 0;
    GTEMath_VectorNormal((uint32_t *)&facing, (uint32_t *)&facing);
    side.vx = facing.vz;
    side.vy = 0;
    side.vz = -facing.vx;
    *part = 4;
    VECTOR_DOT(dir, side, &dot);
    if (dot >= leftHitMinCos) {
        flags = 2;
    } else if (dot <= -rightHitMinCos) {
        flags = 1;
    }
    VECTOR_DOT(dir, facing, &dot);
    if (dot >= backHitMinCos) {
        flags |= 8;
    } else if (dot <= -frontHitMinCos) {
        flags |= 4;
    }
    if (flags & 2) {
        *bones = mBoneHitRight;
        return (pick & 1) ? 5 : 6;
    }
    if (flags & 1) {
        *bones = mBoneHitLeft;
        return (pick & 1) ? 11 : 12;
    }
    if (flags & 0xC) {
        *bones = mBoneHitFrontBack;
        *part = 2;
        return (pick & 1) ? 14 : 13;
    }
    *bones = mBoneHitTorso;
    return mBoneHitTorso[pick];
#undef VECTOR_DOT
}