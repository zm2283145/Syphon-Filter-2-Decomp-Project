#include "sf/recovered.h"

/* GameCameraCollide (SF2 0x800B4BE4, 2884 bytes; SYPHON.MAP name): two-pass camera ray collision. Pass 0 sweeps a point
 * from origin along ray (move = ray << 12) and accumulates the face relocations; pass 1 re-tests a sphere at the target
 * (radius 48/56 or derived from the face normal against dir, f2c from the normal against the unit ray) and adds the
 * midpoint of the extreme relocations. Faces whose game object is dying are skipped, back-facing two-sided faces are
 * flipped around the test. Same shape as SF1's matched func_80021230 (gamecam.c): pass-1 stores radius, then the
 * sweep vector, then f28/f2c. Struct and field names are local guesses (offset-named where unknown). */

/* GameCameraCollide: two-pass camera ray / sphere collision against the camera face lists */
static inline int32_t SfGccBitTest(uint32_t *bits, int32_t index) { uint32_t tag = (uint32_t)bits & 3; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = index >> 5; uint32_t mask = 1 << (index & 0x1f); return bits[word] & mask; } } static inline int32_t SfGccMaxAbs3(int32_t x, int32_t y, int32_t z) { int32_t a = __builtin_abs(x); int32_t c = __builtin_abs(y); int32_t b = __builtin_abs(z); if (a < b) { a = b; } return c >= a ? c : a; } uint8_t GameCameraCollide(uint8_t *cam, int32_t *origin, int32_t *ray, int32_t *dir, int32_t *target, uint8_t *collision)
{
    /* FORCED: int32_t offset[2] receives the whole 16-byte params vector in the type!=0 arm (retail's own overflowing write; a SfGccVec offset grows the frame by 8, 148 lines), and the dot product is kept as the member after the difference vector in one local struct so it lives in the frame (sw 288(sp)); a plain int32_t dot gives 49 lines */
    typedef struct SfGccVec { int32_t x, y, z, pad; } SfGccVec;
    typedef struct SfGccSVec { int16_t x, y, z, pad; } SfGccSVec;
    typedef struct SfGccFace {
        int32_t w0;
        uint8_t *p4;
        SfGccSVec *normal;
        uint8_t pad0c[2];
        int16_t ny;
        uint8_t pad10[2];
        uint16_t flags;
        int32_t type;
        SfGccSVec *v[4];
    } SfGccFace;
    typedef struct SfGccNode { uint8_t pad00[4]; struct SfGccNode *next; SfGccFace face; } SfGccNode;
    typedef struct SfGccInfo {
        SfGccVec pos;
        int32_t radius;
        SfGccVec move;
        SfGccFace *face;
        int32_t f28;
        int32_t f2c;
        int32_t f30;
        int32_t f34;
        uint32_t flags;
        uint8_t pad3c[24];
        SfGccVec reloc;
        uint8_t pad64[36];
    } SfGccInfo;
    typedef struct SfGccSub { int32_t w0; uint8_t pad04[36]; SfGccNode *list; } SfGccSub;
    typedef struct SfGccObj { uint8_t pad00[156]; SfGccSub *sub; uint8_t pada0[304]; SfGccNode *list; } SfGccObj;
    typedef struct SfGccParams { uint8_t pad00[1948]; int32_t type; uint8_t pad7a0[4]; SfGccVec offset; } SfGccParams;
    typedef struct SfGccCam { SfGccObj *obj; uint8_t pad04[160]; SfGccParams *params; uint8_t pada8[140]; int32_t mode; } SfGccCam;
    typedef struct SfGccGobj { uint8_t pad00[38]; uint8_t state; } SfGccGobj;
    extern SfGccGobj **sfGccGobjs __asm__("gGobjArray");
    extern SfGccVec iCollisionZeroVector;
    extern void iCollisionSetUpBox(int32_t *pos, int32_t radius, int32_t y_min, int32_t y_max, int32_t *move, int32_t pad_xz, int32_t pad_y, int32_t *box);
    extern void iFaceCollisionFirstPass_Camera(int32_t *box, SfGccNode *list);
    extern void iCollisionGetIntersectSphere2Face(SfGccInfo *info);
#define C ((SfGccCam *)cam)
    SfGccVec n;
    SfGccInfo info;
    int32_t box[8];
    int32_t offset[2]; /* FORCED: two words, but the type!=0 arm copies the whole 16-byte params vector into it (retail's own overflowing write) */
    SfGccVec accum;
    SfGccVec hi;
    SfGccVec lo;
    struct { SfGccVec v; int32_t dot; } diff; /* FORCED: the dot product lives in the frame right after the difference vector (sw 288(sp)); a plain int32_t dot is kept in a register (49 lines) */
    SfGccObj *obj;
    SfGccObj *owner;
    uint8_t result;
    int32_t mode;
    uint8_t flat;
    SfGccParams *params;
    uint32_t pass;
    uint32_t inner;
    SfGccNode *list;
    SfGccNode *node;
    SfGccFace *face;
    SfGccSVec *nrm;
    SfGccSVec **vtx;
    uint8_t flip;
    uint16_t fl;
    int32_t gidx;
    int32_t m;
    int32_t t;

    obj = C->obj;
    mode = C->mode;
    *collision = 0;
    GTEMath_VectorNormal((uint32_t *)ray, (uint32_t *)&n);
    params = C->params;
    result = 0;
    owner = C->obj;
    if (!params->type) {
        offset[0] = params->offset.x;
    } else {
        *(SfGccVec *)offset = params->offset;
    }
    flat = 0;
    if (offset[0] == 0) {
        flat = owner->sub->w0 == 0;
    }
    for (pass = 0; pass < 2; pass++) {
        accum = iCollisionZeroVector;
        hi = iCollisionZeroVector;
        lo = iCollisionZeroVector;
        if (pass == 0) {
            info.pos = *(SfGccVec *)origin;
            info.radius = 0;
            info.move.x = ray[0] << 12;
            info.move.y = ray[1] << 12;
            info.move.z = ray[2] << 12;
            info.f30 = 0x8000;
            info.f28 = 0;
            info.f2c = 0;
            info.f34 = 0;
            info.flags &= ~2;
            info.flags &= ~4;
            target[0] = origin[0] + ray[0];
            target[1] = origin[1] + ray[1];
            target[2] = origin[2] + ray[2];
            m = SfGccMaxAbs3(info.f2c, info.f28, info.f30);
            iCollisionSetUpBox(&info.pos.x, info.radius, info.pos.y - info.radius, info.pos.y + info.radius, &info.move.x, m, m, box);
        } else {
            info.pos = *(SfGccVec *)target;
            info.radius = 48; /* pass-1 stores in this order: move first, then f28/f2c - the 0x8000 constant then shares the 0x20000 life (v1) and sw 88 stays below the move stores */
            info.move.x = 0;
            info.move.y = 0;
            info.move.z = 0;
            info.f28 = 0x8000;
            info.f2c = 0x20000;
            info.f30 = 0x8000;
            info.f34 = 0;
            info.flags |= 6;
            m = SfGccMaxAbs3(info.f2c, info.f28, info.f30);
            iCollisionSetUpBox(&info.pos.x, info.radius, info.pos.y - info.radius, info.pos.y + info.radius, &info.move.x, m, m, box);
        }
        info.flags &= ~1;
        for (inner = 0; inner < 2; inner++) {
            if (inner == 0) {
                list = obj->list;
            } else {
                list = obj->sub->list;
            }
            iFaceCollisionFirstPass_Camera(box, list);
            for (node = list; node != 0; node = node->next) {
                info.face = &node->face;
                fl = info.face->flags;
                gidx = ((uint32_t)fl << 18 >> 22) - 1;
                if (gidx >= 0 && (uint8_t)(sfGccGobjs[gidx]->state - 1) < 2 && mode != 15) {
                    continue;
                }
                if (!(fl & 2)) {
                    continue;
                }
                flip = 0;
                face = info.face;
                nrm = face->normal;
                vtx = face->v;
                if ((gidx < 0 || face->w0 != 0) && !SfGccBitTest((uint32_t *)&face->flags, 15)
                    && (*(face->p4 + (face->type == 4 ? -2 : -13)) & 0x20)) {
                    flip = 1;
                }
                if (flip) {
                    diff.v.x = origin[0] - vtx[0]->x;
                    diff.v.y = origin[1] - vtx[0]->y;
                    diff.v.z = origin[2] - vtx[0]->z;
                    diff.dot = nrm->x * diff.v.x + nrm->y * diff.v.y + nrm->z * diff.v.z;
                    if (diff.dot < 0) {
                        nrm->x = -nrm->x;
                        nrm->y = -nrm->y;
                        nrm->z = -nrm->z;
                        iCollisionSwap(&vtx[0], &vtx[2], 4);
                    } else {
                        flip = 0;
                    }
                }
                if (pass == 1) {
                    diff.dot = info.face->normal->x * dir[0] + info.face->normal->y * dir[1] + info.face->normal->z * dir[2];
                    diff.dot = diff.dot / 4096;
                    if (flat) {
                        info.radius = 56;
                    } else if (diff.dot >= 1638) {
                        info.radius = (diff.dot - 4096) * 48 / -2458;
                    } else if (diff.dot >= -1059) {
                        info.radius = 48;
                    } else {
                        info.radius = (diff.dot + 1060) * 72 / -3036 + 48;
                    }
                    diff.dot = info.face->normal->x * n.x + info.face->normal->y * n.y + info.face->normal->z * n.z;
                    diff.dot = -(diff.dot / 4096);
                    t = -4096;
                    if (t < diff.dot) {
                        t = diff.dot;
                    }
                    info.f2c = (t + 409) * 3723 / 4096 * 32;
                }
                iCollisionGetIntersectSphere2Face(&info);
                if (flip) {
                    nrm->x = -nrm->x;
                    nrm->y = -nrm->y;
                    nrm->z = -nrm->z;
                    iCollisionSwap(&vtx[0], &vtx[2], 4);
                }
                if (info.flags & 8) {
                    result = 1;
                    if (pass == 0) {
                        info.move.x += info.reloc.x;
                        info.move.y += info.reloc.y;
                        info.move.z += info.reloc.z;
                        accum.x += info.reloc.x;
                        accum.y += info.reloc.y;
                        accum.z += info.reloc.z;
                    } else {
                        if (info.reloc.x > hi.x) {
                            hi.x = info.reloc.x;
                        }
                        if (info.reloc.x < lo.x) {
                            lo.x = info.reloc.x;
                        }
                        if (info.reloc.y > hi.y) {
                            hi.y = info.reloc.y;
                        }
                        if (info.reloc.y < lo.y) {
                            lo.y = info.reloc.y;
                        }
                        if (info.reloc.z > hi.z) {
                            hi.z = info.reloc.z;
                        }
                        if (info.reloc.z < lo.z) {
                            lo.z = info.reloc.z;
                        }
                        if (info.face->ny < -2047 || info.face->ny > 2047) {
                            *collision = result;
                        }
                    }
                }
            }
            iFaceCollisionClearOutTempProximityBits((uint8_t *)list);
        }
        if (pass == 1) {
            accum.x = hi.x + lo.x;
            accum.y = hi.y + lo.y;
            accum.z = hi.z + lo.z;
        }
        accum.x /= 4096;
        accum.y /= 4096;
        accum.z /= 4096;
        target[0] += accum.x;
        target[1] += accum.y;
        target[2] += accum.z;
    }
    return result;
#undef C
}
