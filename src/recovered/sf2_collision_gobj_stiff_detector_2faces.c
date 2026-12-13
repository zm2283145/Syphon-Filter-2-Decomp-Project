#include "sf/recovered.h"

/* CollisionGobjStiffDetector2Faces (SF2 retail MAIN 0x800B5C30, 3624 bytes; SYPHON.MAP name, prototype 0x800B4098). Fresh C from the retail disassembly; SF1's UnfilteredSyphon collision.c func_8006CB88 (the SF1 two-sphere detector) was read for orientation only. */

/* CollisionGobjStiffDetector2Faces: Two-sphere (low/high) face collision for a stiff detector: works out the crouch case (radius 2), the low/high sphere centres, the step-up rise (stepUp, plus the detector's upward speed unless the gobj is stiff), the clamped box pads, sets up the box (iCollisionSetUpBox) and the human first pass, then runs three passes over the two face lists (pass 0 = flagged faces, pass 1 = faces of other objects with their position as the adjustment), intersecting the high sphere with floor-type faces and the low sphere with wall-type faces (iCollisionGetIntersectSphere2Face), adding hits with iCollisionAddFaceToList and collecting ground/steep/wall bits and push-outs; finally sets the gobj flags, sends the messages and tallies the position adjustments into the detector. KEYS: one max helper (iCollisionMax) for every max; 'r = 0; if (r < v) r = v' max/min-with-zero helpers (cse reuses the zero stiff register); crouch test as an inline helper with early returns; the face flip bit OR'd in from an inline helper; 'climb = vy << 2; climb /= 4096; climb = SfSd2Pos(climb);' (the division of a variable into itself gives retail's copy pattern). */
static inline int32_t SfSd2BitTest(uint32_t *bits, int32_t index) { uint32_t tag = (uint32_t)bits & 3; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = index >> 5; uint32_t mask = 1 << (index & 0x1f); return bits[word] & mask; } } typedef struct SfSd2Vec { int32_t x, y, z, pad; } SfSd2Vec; typedef struct SfSd2Face { int32_t w0; uint8_t *p4; uint8_t *normal; uint8_t pad0c[2]; int16_t ny; uint8_t pad10[2]; uint16_t flags; int32_t type; } SfSd2Face; typedef struct SfSd2Node { uint8_t pad00[4]; struct SfSd2Node *next; SfSd2Face face; } SfSd2Node; typedef struct SfSd2Info { SfSd2Vec pos; int32_t radius; SfSd2Vec move; SfSd2Face *face; int32_t f28; int32_t f2c; int32_t f30; int32_t f34; uint32_t flags; int32_t f3c; int32_t f40; uint8_t pad44[32]; SfSd2Vec push; uint8_t pad74[20]; } SfSd2Info; typedef struct SfSd2Obj { uint8_t pad00[16]; SfSd2Vec pos; uint8_t pad20[4]; int32_t w24; uint8_t pad28[300]; uint32_t flags; int32_t w158; uint8_t pad15c[4]; int32_t w160; } SfSd2Obj; typedef struct SfSd2Kind { uint8_t pad00[12]; uint8_t type; } SfSd2Kind; typedef struct SfSd2Gobj { uint8_t pad00[12]; SfSd2Obj *obj; SfSd2Kind *kind; } SfSd2Gobj; typedef struct SfSd2Det { uint8_t pad00[20]; int16_t radius; int16_t height; uint8_t pad18[280]; SfSd2Vec pos; SfSd2Vec move; SfSd2Vec pos2; int32_t vy; } SfSd2Det; static inline int32_t SfSd2Flip(SfSd2Face *face, int32_t gidx) { int32_t r = 0; if ((gidx < 0 || face->w0 != 0) && !SfSd2BitTest((uint32_t *)&face->flags, 15) && (*(face->p4 + (face->type == 4 ? -2 : -13)) & 0x20)) { r = 1; } return r; } static inline int32_t SfSd2Pos(int32_t v) { int32_t r = 0; if (r < v) { r = v; } return r; } static inline int32_t SfSd2Neg(int32_t v) { int32_t r = 0; if (v < r) { r = v; } return r; } static inline int32_t SfSd2Crouch(SfSd2Gobj *gobj) { int32_t r = 0; SfSd2Obj *o; if (gobj->kind->type != 4 && (!SfSd2BitTest((uint32_t *)gobj->kind, 23) || SfSd2BitTest((uint32_t *)gobj->kind, 16))) { return r; } o = gobj->obj; if ((o->flags & 0x80) && o->w24 < 21037) { return r; } if (SfSd2BitTest((uint32_t *)gobj->kind, 1) && gobj->kind->type != 6 && gobj != 0 && o != 0 && o->w158 != 0) { r = 1; } return r; } void CollisionGobjStiffDetector2Faces(uint8_t *gobj, uint8_t *det, int32_t f34, uint8_t **objects, int32_t *count)
{
    /* FORCED: two single-use locals that only reorder: 'stepUp' (radius10 / 4096 + 83, otherwise fold reassociates the +83) and 'top' (height + 48 in the non-tall arm, otherwise fold computes radius + 48 first) */
    extern SfSd2Vec iCollisionZeroVector;
    extern int16_t gSysInfo;
    extern void iCollisionSetUpBox(SfSd2Vec *pos, int32_t radius, int32_t y_min, int32_t y_max, SfSd2Vec *move, int32_t pad_xz, int32_t pad_y, int32_t *box);
    extern uint8_t *sf_func_800B6A58(uint8_t *gobj);
    extern void iFaceCollisionFirstPass_Human(int32_t *box, uint8_t *list, int32_t y_max, int32_t y_min);
    extern void iCollisionGetIntersectSphere2Face(SfSd2Info *info);
    extern uint8_t iCollisionAddFaceToList(uint8_t **objects, int32_t *count, SfSd2Info *info, uint8_t *gobj);
    extern void iCollisionSendMessages(uint8_t **objects, int32_t *count, uint8_t *gobj);
    extern void sf_func_800B8A64(uint8_t **objects, int32_t *count);
    extern void iCollisionTallyUpPositionAdjustments(uint8_t **objects, int32_t *count, SfSd2Vec *out);
#define G ((SfSd2Gobj *)gobj)
#define D ((SfSd2Det *)det)
    SfSd2Vec pos;
    SfSd2Vec low;
    SfSd2Vec high;
    SfSd2Vec move;
    SfSd2Vec lowCentre;
    SfSd2Vec highCentre;
    SfSd2Vec step;
    int32_t box[8];
    SfSd2Info info;
    SfSd2Vec adjust;
    SfSd2Node *lists[2];
    uint8_t stiff;
    uint8_t *faces;
    int32_t lowPad;
    int32_t highPad;
    int32_t highRadius;
    int32_t stepPad;
    int32_t radius10;
    int32_t last;
    uint8_t tall;
    int32_t radius;
    int32_t lowRadius;
    int32_t height;
    int32_t rise;
    int32_t padLow;
    int32_t padHigh;
    int32_t up;
    int32_t down;
    int32_t yTop;
    int32_t yBottom;
    uint8_t hits;
    uint32_t pass;
    uint32_t i;
    SfSd2Node *node;
    SfSd2Face *face;
    uint16_t fl;
    int32_t gidx;
    int32_t ny;

    stiff = SfSd2BitTest((uint32_t *)G->kind, 36) != 0;
    hits = 0;
    tall = 0;
    if (G->kind->type == 9 || SfSd2BitTest((uint32_t *)G->kind, 10) || stiff) {
        tall = 1;
    }
    *count = 0;
    faces = sf_func_800B6A58(gobj);
    if (!SfSd2Crouch(G)) {
        radius = D->radius;
        pos = D->pos;
    } else {
        radius = 2;
        pos = D->pos;
        pos.y -= D->radius - radius;
    }
    height = D->height;
    if (!tall) {
        /* FORCED: single-use local (see the note at the top of the body). */
        int32_t top = height + 48;
        height = top + radius;
    } else {
        height += 48;
        height = iCollisionMax(radius + 96, height);
    }
    low = high = pos;
    low.y -= radius;
    high.y = iCollisionMax(low.y + height, pos.y + radius);
    move = D->move;
    lowRadius = radius;
    lowCentre = low;
    lowCentre.y += lowRadius;
    highCentre = high;
    highCentre.y -= lowRadius;
    highRadius = lowRadius;
    radius10 = lowRadius << 10;
    lowPad = lowRadius * (!stiff ? 1228 : -819);
    padLow = iCollisionMax(0x10000, iCollisionMax(__builtin_abs(lowPad), 26208));
    highPad = lowRadius * (!stiff ? 1228 : -819);
    padHigh = iCollisionMax(0x10000, iCollisionMax(__builtin_abs(highPad), 26208));
    {
        /* FORCED: single-use local (see the note at the top of the body). */
        int32_t stepUp = radius10 / 4096 + 83;
        rise = low.y + stepUp - lowCentre.y;
    }
    if (stiff) {
        rise = 0;
    } else {
        int32_t climb = D->vy << 2;

        climb /= 4096;
        climb = SfSd2Pos(climb);
        rise += climb;
    }
    step = lowCentre;
    step.y += rise;
    if (step.y > highCentre.y) {
        step.y = highCentre.y;
    }
    stepPad = lowPad + (rise << 12);
    yTop = step.y + (SfSd2Pos(move.y) + padLow) / 4096;
    yBottom = highCentre.y + (SfSd2Neg(move.y) - padHigh) / 4096;
    iCollisionSetUpBox(&pos, iCollisionMax(highRadius, lowRadius), low.y, high.y, &move, iCollisionMax(padLow, padHigh), iCollisionMax(padLow, padHigh), box);
    info.f28 = stiff ? 26208 : 0x10000;
    info.f30 = 26208;
    info.f34 = f34;
    info.flags |= 6;
    iFaceCollisionFirstPass_Human(box, faces, yTop, yBottom);
    adjust = iCollisionZeroVector;
    lists[0] = (SfSd2Node *)faces;
    lists[1] = (SfSd2Node *)faces;
    for (pass = 0; pass < 3; pass++) {
        for (i = 0; i < 2; i++) {
            last = -1;
            gidx = -1;
            for (node = lists[i]; node != 0; node = node->next) {
                fl = node->face.flags;
                face = &node->face;
                if (pass == 0) {
                    if (!SfSd2BitTest((uint32_t *)&node->face.flags, 15)) {
                        break;
                    }
                } else if (pass == 1) {
                    gidx = ((uint32_t)fl << 18 >> 22) - 1;
                    if (gidx < 0) {
                        break;
                    }
                    if (gidx != last) {
                        adjust.x = 0;
                        adjust.y = 0;
                        adjust.z = 0;
                        if (gidx >= 0) {
                            SfSd2Gobj *g = (SfSd2Gobj *)gGobjArray[gidx];
                            SfSd2Obj *o = g->obj;
                            if (o != 0 && (g == 0 || o->w160 == 0)) {
                                adjust = o->pos;
                            }
                        }
                    }
                    last = gidx;
                }
                if (!(fl & 2)) {
                    continue;
                }
                ny = face->ny;
                info.flags &= ~8;
                info.flags = (info.flags & ~1) | SfSd2Flip(face, gidx);
                if (i == 1) {
                    if (fl & 8) {
                        info.face = face;
                        if (ny >= 712 || ((info.flags & 1) && ny < -711) || stiff) {
                            info.pos = lowCentre;
                            info.f30 = 26208;
                            info.f2c = stepPad;
                        } else {
                            info.pos = step;
                            info.f2c = lowPad;
                            info.f30 = radius10;
                        }
                        info.move = D->move;
                        info.move.x -= adjust.x;
                        info.radius = highRadius;
                        info.move.y -= adjust.y;
                        info.move.z -= adjust.z;
                        iCollisionGetIntersectSphere2Face(&info);
                    }
                } else if ((fl & 4) && (ny < 2048 || (info.flags & 1))) {
                    info.face = face;
                    info.pos = highCentre;
                    info.move = D->move;
                    info.f2c = highPad;
                    info.f30 = radius10;
                    if (ny < -2895 || ((info.flags & 1) && ny >= 2896)) {
                        info.radius = radius10 / 4096;
                    } else {
                        info.radius = lowRadius;
                    }
                    info.move.x -= adjust.x;
                    info.move.y -= adjust.y;
                    info.move.z -= adjust.z;
                    iCollisionGetIntersectSphere2Face(&info);
                }
                if ((info.flags & 9) == 9) {
                    if (info.flags & 0x10) {
                        ny = -ny;
                    }
                    if (i == 1) {
                        if (ny < -2047) {
                            info.flags &= ~8;
                        }
                    } else if (ny >= 2048) {
                        info.flags &= ~8;
                    }
                }
                if ((info.flags & 8) && (info.f28 >= info.f3c - (info.radius << 12) || (info.flags & 0x20))
                    && iCollisionAddFaceToList(objects, count, &info, gobj) && (info.flags & 0x20)) {
                    if (ny >= 2048) {
                        if (i == 1) {
                            hits |= 1;
                            if (ny >= 2896) {
                                hits |= 2;
                            } else {
                                hits |= 4;
                            }
                        }
                    } else if (ny >= -2048) {
                        hits |= 8;
                    }
                    if (info.f40 > 0) {
                        D->move.x += info.push.x;
                        D->move.y += info.push.y;
                        D->move.z += info.push.z;
                        D->pos2.x += info.push.x;
                        D->pos2.y += info.push.y;
                        D->pos2.z += info.push.z;
                    }
                }
            }
            adjust.x = 0;
            adjust.y = 0;
            adjust.z = 0;
            lists[i] = node;
        }
    }
    iFaceCollisionClearOutTempProximityBits(faces);
    if (hits & 2) {
        G->obj->flags |= 0x40000;
    }
    if (hits & 4) {
        G->obj->flags |= 0x1000000;
    }
    if (hits & 1) {
        G->obj->flags |= 2;
    }
    if (hits & 8) {
        G->obj->flags |= 1;
    }
    if (*count) {
        G->obj->flags |= 0x100000;
    }
    iCollisionSendMessages(objects, count, gobj);
    if (gSysInfo == 1) {
        sf_func_800B8A64(objects, count);
    }
    iCollisionTallyUpPositionAdjustments(objects, count, &adjust);
    D->vy = adjust.y;
    D->pos2.x += adjust.x;
    D->pos2.y += adjust.y;
    D->pos2.z += adjust.z;
#undef D
#undef G
}
