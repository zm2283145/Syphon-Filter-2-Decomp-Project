#include "sf/recovered.h"

/* ===== iCollisionGobjUpdateRotation (SF2 0x80091610) ===== */
/* SF3 MAIN 0x80093E54 (1308 bytes). iCollisionGobjUpdateRotation: SF2 prototype SYPHON.MAP name
 * (SF2 0x8008CA74). Fresh C from the SF3 disassembly; no SF1/SF2 source exists.
 * Note: the nested auto inline helper iPositive (the SF1 nested-helper technique) is passed isNine as its
 * lower bound. On that path isNine is always 0, so the helper is exactly v > 0 ? v : 0. Retail compares against
 * the register holding isNine rather than $zero, and only this spelling reproduces that, so treat it as a
 * documented register-steering construct. Ported to SF2; rebuilds byte-exact against SF2 retail. */
void iCollisionGobjUpdateRotation(uint8_t *gobj)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } Mat;
    extern const Vec mCollisionDetectorOffset;
    extern void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale);
    Vec vec;
    Vec move;
    Vec dir;
    Mat m;
    uint8_t *cw;
    int32_t k;
    int32_t t;
    int32_t scale;
    uint8_t type;
    uint8_t isSeven;
    uint8_t isNine;

    auto inline int32_t iPositive(int32_t v, int32_t lo) { return v > lo ? v : 0; }

    type = gobj[38];
    if (type == 1 || type == 2) {
        vec = *(Vec *)(*(uint8_t **)(gobj + 12) + 0xA0);
        vec.x = 0;
        vec.z = 0;
        vec.y = -vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += vec.x;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += vec.y;
        *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += vec.z;
        return;
    }
    cw = *(uint8_t **)(gobj + 12);
    if (!(*(int32_t *)(cw + 0x154) & 2))
        return;
    isSeven = type == 7;
    isNine = type == 9;
    if (!isSeven) {
        if (!isNine) {
            vec.x = *(int32_t *)(cw + 0xE0) + *(int32_t *)(cw + 0xF0);
            vec.y = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE4) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4);
            vec.z = *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xE8) + *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8);
            move = vec;
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11E);
            if (k != 0x1000) {
                if (k != 0) {
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x = 0;
                    move.y = 0;
                    move.z = 0;
                }
            }
            k = *(int16_t *)(*(uint8_t **)(gobj + 12) + 0x11C);
            if (k != 0) {
                if (k != 0x1000) {
                    k += 0x1000;
                    move.x = EGSMathFIXMul(move.x, k);
                    move.y = EGSMathFIXMul(move.y, k);
                    move.z = EGSMathFIXMul(move.z, k);
                } else {
                    move.x *= 2;
                    move.y *= 2;
                    move.z *= 2;
                }
            }
            move.x = -move.x;
            move.y = -move.y;
            move.z = -move.z;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF0) += move.x;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF4) += move.y;
            *(int32_t *)(*(uint8_t **)(gobj + 12) + 0xF8) += move.z;
        }
    } else if (!isNine) {
        int16_t *src = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
        dir = mCollisionDetectorOffset;
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][0];
        vec.y = m.m[1][0];
        vec.z = m.m[2][0];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x23D;
        if (vec.y >= 0xFA) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x23D, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        m.m[0][0] = src[0];
        m.m[0][1] = -src[1];
        m.m[0][2] = src[2];
        m.m[1][0] = -src[3];
        m.m[1][1] = src[4];
        m.m[1][2] = -src[5];
        m.m[2][0] = src[6];
        m.m[2][1] = -src[7];
        m.m[2][2] = src[8];
        vec.x = m.m[0][2];
        vec.y = m.m[1][2];
        vec.z = m.m[2][2];
        dir = vec;
        dir.y = 0;
        GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
        scale = 0x28F;
        if (vec.y >= 0xB3) {
            t = iPositive(0x1000 - vec.y, isNine);
            scale = EGSMathFIXMul(0x28F, EGSMathFIXMul(t, t));
        }
        PhysicsGobjTriggerRotation(gobj, &vec.x, &dir.x, scale);
        PhysicsGobjDampenRotation(gobj, 0x399);
    }
}

void CollisionGobjSetLowCeilingBox(uint8_t *gobj, void *box)
{
    typedef struct { int32_t v[18]; } SfBox72;
    uint8_t *p = *(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160);
    *(SfBox72 *)(p + 0x160) = *(SfBox72 *)box;
}

void iCollisionGobjGetLowCeilingBox(void *gobj, void **out)
{
    uint8_t *model = *(uint8_t **)((uint8_t *)gobj + 12);
    uint8_t *box = *(uint8_t **)(model + 0x160);
    *out = box + 0x160;
}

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

/* ===== iCollisionGobjBasicUpdate_PathLegUpdate (SF2 0x80091E2C) ===== */
/* iCollisionGobjBasicUpdate_PathLegUpdate: SYPHON.MAP name. Rebuilds a path leg's surface plane from its two
 * end points (vertical legs get an up normal at the lower end, others the normal of the leg and its
 * horizontal perpendicular, anchored at the end nearer the reference point), stores the normalised XZ
 * direction and length, and optionally re-tests the leg's box against the plane.
 * Port of the matched SF3 routine (SF3 src/recovered/sf3_segment_plane_update.c) re-targeted to SF2. */
typedef struct { int32_t vx, vy, vz, pad; } SfPlV; typedef struct { SfPlV pt; SfPlV n; } SfPlPlane; typedef struct { uint8_t pad[0x78]; SfPlPlane pl; } SfPlSurf; typedef struct { uint8_t pad[0x158]; SfPlSurf *surf; } SfPlOwner; typedef struct { uint8_t pad[0x40]; uint32_t f0 : 1; uint32_t hit : 1; uint32_t f2 : 4; uint32_t moving : 1; uint32_t f7 : 25; SfPlV a; SfPlV b; int32_t len; SfPlV dir; uint8_t pad78[0x174 - 0x78]; uint8_t box[4]; } SfPlSeg; extern SfPlV sfPlUp __asm__("D_8010AA70"); void sfPlOuter(SfPlV *a, SfPlV *b, SfPlV *out) __asm__("OuterProduct0"); void sfPlNormal(SfPlV *in, SfPlV *out) __asm__("GTEMath_VectorNormal"); void sfPlDist(SfPlV *a, SfPlV *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point"); void sfPlModulus(SfPlV *v, int32_t *out) __asm__("EGSMath_VectorModulus"); int32_t sfPlDiv(int32_t a, int32_t b) __asm__("EGSMathFIXDiv"); int32_t sfPlBoxTest(SfPlV *n, void *box) __asm__("ShadowCalculateProjectionMatrix"); void iCollisionGobjBasicUpdate_PathLegUpdate(void *unused, SfPlOwner *owner, SfPlSeg *seg, uint8_t test, SfPlV *ref)
{
#define setVector(v, _x, _y, _z) (v)->vx = _x, (v)->vy = _y, (v)->vz = _z
    SfPlV a;
    SfPlV b;
    SfPlPlane pl;
    SfPlV dir;
    SfPlV d;
    SfPlV t;
    int32_t da;
    int32_t db;
    int32_t y;
    int32_t len;
    SfPlSurf *s;

    a = seg->a;
    b = seg->b;
    d.vx = b.vx - a.vx;
    d.vy = b.vy - a.vy;
    d.vz = b.vz - a.vz;
    if (d.vx == 0 && d.vz == 0) {
        pl.n.vy = 0x1000;
        pl.n.vx = 0;
        pl.n.vz = 0;
        pl.pt.vx = a.vx;
        y = a.vy;
        if (b.vy < y)
            y = b.vy;
        pl.pt.vy = y;
        pl.pt.vz = a.vz;
    } else {
        t.vx = d.vz;
        t.vy = 0;
        t.vz = -d.vx;
        sfPlOuter(&d, &t, &pl.n);
        sfPlNormal(&pl.n, &pl.n);
        sfPlDist(&a, ref, &da);
        sfPlDist(&b, ref, &db);
        if (da <= db)
            pl.pt = a;
        else
            pl.pt = b;
    }
    dir.vx = d.vx;
    dir.vy = 0;
    dir.vz = d.vz;
    sfPlModulus(&dir, &len);
    if (len != 0) {
        setVector(&dir, sfPlDiv(dir.vx, len), dir.vy, sfPlDiv(dir.vz, len));
    } else {
        dir.vx = 0;
        dir.vy = 0;
        dir.vz = 0;
    }
    s = owner->surf;
    len <<= 12;
    s->pl = pl;
    seg->len = len;
    seg->dir = dir;
    seg->moving = 0;
    if (test) {
        SfPlV up;

        up = sfPlUp;
        seg->hit = sfPlBoxTest(pl.n.vy >= 0xB50 ? &pl.n : &up, seg->box);
    }
}
#undef setVector

/* iCollisionGobjBasicUpdate_PathPhysics: Camera-relative movement vector: builds right/forward axes from the camera matrix, scales them by the stick input via EGSMathFIXMul, projects onto the ground plane (dot path when the plane normal is steep enough, else EGSGeometry_VectorAlignAlongPlane) and applies the 0xCCCC/0x19998 push strength. */
typedef struct { int32_t x, y, z, pad; } SfP2Vec; typedef struct { int32_t x, y, z; } SfP2In; typedef struct { SfP2Vec p; SfP2Vec n; } SfP2Plane; void iCollisionGobjBasicUpdate_PathPhysics(uint8_t *obj, uint8_t *ctl, uint8_t *st, SfP2In *in)
{
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    auto inline uint32_t iBitArrayTestBits(uint32_t *bits, int32_t index)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;

        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return bits[word] & mask;
    }
    auto inline void iDot(SfP2Vec *v, SfP2Vec *w, int32_t *out)
    {
        *out = EGSMathFIXMul(v->x, w->x) + EGSMathFIXMul(v->y, w->y) + EGSMathFIXMul(v->z, w->z);
    }
    extern SfP2Vec D_8010AA60;
    extern void EGSGeometry_VectorAlignAlongPlane(SfP2Vec *v, SfP2Vec *n, SfP2Vec *out);
    SfP2Plane pl;
    SfP2Vec acc;
    SfP2Vec t;
    SfP2Vec right;
    SfP2Vec fwd;
    SfP2Vec u;
    uint8_t *p;
    int16_t *m;
    int32_t d;
    int32_t e;
    int32_t k;
    int32_t sx;
    int32_t sz;

    if (!(*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 2)) {
        goto end;
    }
    acc = D_8010AA60;
    pl = *(SfP2Plane *)(*(uint8_t **)(ctl + 344) + 120);
    if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
        in->z -= *(int32_t *)(st + 236);
        in->y -= *(int32_t *)(st + 240);
        m = *(int16_t **)(*(uint8_t **)(obj + 8) + 12);
        right.x = m[2];
        right.y = m[5];
        right.z = m[8];
        right.y = -right.y;
        fwd.y = 0;
        fwd.z = -right.x;
        fwd.x = right.z;
        if (in->x != 0) {
            *(int32_t *)((uint32_t)&t + 0) = EGSMathFIXMul(fwd.x, in->x);
            t.y = EGSMathFIXMul(fwd.y, in->x);
            t.z = EGSMathFIXMul(fwd.z, in->x);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (in->z != 0) {
            *(int32_t *)((uint32_t)&t + 0) = EGSMathFIXMul(right.x, in->z);
            t.y = EGSMathFIXMul(right.y, in->z);
            t.z = EGSMathFIXMul(right.z, in->z);
            acc.x += t.x;
            acc.y += t.y;
            acc.z += t.z;
        }
        if (pl.n.y >= 2896) {
            iDot(&acc, &pl.n, &e);
            u.x = EGSMathFIXMul(pl.n.x, e);
            u.y = EGSMathFIXMul(pl.n.y, e);
            u.z = EGSMathFIXMul(pl.n.z, e);
            acc.x -= u.x;
            acc.y -= u.y;
            acc.z -= u.z;
        } else {
            EGSGeometry_VectorAlignAlongPlane(&acc, &pl.n, &acc);
        }
        acc.y += in->y;
    }
    fwd = *(SfP2Vec *)(ctl + 96);
    acc.x += fwd.x;
    acc.y += fwd.y;
    acc.z += fwd.z;
    u = *(SfP2Vec *)(ctl + 112);
    acc.x += u.x;
    acc.y += u.y;
    acc.z += u.z;
    iDot(&acc, &pl.n, &d);
    if (d >= 0) {
        goto end;
    }
    if (*(int32_t *)(st + 240) == 0) {
        if (*(uint32_t *)(*(uint8_t **)(obj + 12) + 340) & 0x40000) {
            p = *(uint8_t **)(obj + 16);
            if (p[12] == 2 && iBitArrayTestBits((uint32_t *)p, 1) && iBitArrayTestBits((uint32_t *)p, 19)) {
                k = 0x19998;
            } else {
                k = 0xCCCC;
            }
            fwd.x = EGSMathFIXMul(pl.n.x, k);
            fwd.y = EGSMathFIXMul(pl.n.y, k);
            fwd.z = EGSMathFIXMul(pl.n.z, k);
            acc.x += fwd.x;
            acc.y += fwd.y;
            acc.z += fwd.z;
        } else {
            acc.x = EGSMathFIXMul(pl.n.x, d + 0xCCCC);
            acc.y = EGSMathFIXMul(pl.n.y, d + 0xCCCC);
            acc.z = EGSMathFIXMul(pl.n.z, d + 0xCCCC);
        }
    }
    acc.x = -acc.x;
    acc.y = -acc.y;
    acc.z = -acc.z;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 112) += acc.x;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 116) += acc.y;
    *(int32_t *)(*(uint8_t **)(obj + 12) + 120) += acc.z;
end:
    *(int32_t *)(st + 236) = 0;
    *(int32_t *)(st + 240) = 0;
}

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

/* CollisionGobjBasicUpdate_PathHuman: SYPHON.MAP name; path update for humans using the CAS hip motion (or the bounding-box height). iCollisionPathZeroVector (0x8010AA60, all-zero rodata vector) is an authored name. Ported from SF3 main-b. gcc-2.7.2-psx. */
void CollisionGobjBasicUpdate_PathHuman(uint8_t *gobj)
{
    typedef struct SfPathVector {
        int32_t vx, vy, vz, pad;
    } SfPathVector;
    typedef struct SfPathVector3 {
        int32_t vx, vy, vz;
    } SfPathVector3;
    extern const SfPathVector iCollisionPathZeroVector;
    extern int8_t *CASGetHipMotion(int32_t id);
    extern void iCollisionGobjBasicUpdate_Path(uint8_t *gobj, uint8_t *frame, SfPathVector *position,
                                               SfPathVector *motion, int32_t human);
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;
    int8_t *hip;

    motion = iCollisionPathZeroVector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    hip = CASGetHipMotion(*(int16_t *)(gobj + 2));
    if (hip) {
        motion.vz -= hip[2] << 12;
        motion.vx -= hip[0] << 12;
        position.vy -= hip[1];
    } else {
        SfPathVector offset;
        SfPathVector3 box;

        offset = iCollisionPathZeroVector;
        box.vx = *(int16_t *)(frame + 0x108);
        box.vy = *(int16_t *)(frame + 0x10a);
        box.vz = *(int16_t *)(frame + 0x10c);
        box.vy -= 6;
        position.vy = box.vy + offset.vy;
    }
    iCollisionGobjBasicUpdate_Path(gobj, frame, &position, &motion, 1);
}

/* CollisionGobjBasicUpdate_Path: SYPHON.MAP name; the non-human path update (no hip motion). gcc-2.7.2-psx. */
void CollisionGobjBasicUpdate_Path(uint8_t *gobj)
{
    typedef struct SfPathVector {
        int32_t vx, vy, vz, pad;
    } SfPathVector;
    extern const SfPathVector path_zero_vector __asm__("iCollisionPathZeroVector");
    extern void path_update(uint8_t *gobj, uint8_t *frame, SfPathVector *position, SfPathVector *motion,
                            int32_t human) __asm__("iCollisionGobjBasicUpdate_Path");
    SfPathVector position;
    SfPathVector motion;
    uint8_t *frame;

    motion = path_zero_vector;
    frame = *(uint8_t **)(gobj + 0x0c);
    position = *(SfPathVector *)frame;
    path_update(gobj, frame, &position, &motion, 0);
}

/* ===== iCollisionGobjBasicUpdate_Floor (SF2 0x80093530) ===== */
/* iCollisionGobjBasicUpdate_Floor: SF2 prototype SYPHON.MAP name (SF2 0x8008E978, same 0x5B0-byte size,
 * immediately before CollisionGobjBasicUpdate_Floor, which calls it). Fresh C (no SF1/SF2 source).
 * Clears the floor-contact flags, measures the penetration of the collision point below the floor
 * height at +0x106 (with overflow guards), pushes the object up, sets the contact flags, registers a
 * landing shake and applies floor bounce/friction (the water case, kind 7, uses the 2/3 rebound),
 * then runs the position/velocity/rotation updates. Field names are guesses. */
typedef struct { int32_t vx, vy, vz, pad; } SfFlVec; extern SfFlVec mCollisionDetectorOffset; extern void *memset(void *p, int32_t c, uint32_t n); extern int32_t EGSMathFIXMul(int32_t a, int32_t b); extern void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold); extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b); extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b); extern void iCollisionGobjUpdateRotation(uint8_t *gobj); void iCollisionGobjBasicUpdate_Floor(uint8_t *gobj)
{
#define SfFlCOL(g) (*(uint8_t **)((g) + 0xC))
#define SfFlW(p, o) (*(int32_t *)((p) + (o)))
#define SfFlH(p, o) (*(int16_t *)((p) + (o)))
    uint8_t *c = SfFlCOL(gobj);
    SfFlVec push;
    SfFlVec pos;
    SfFlVec vel;
    SfFlVec acc;
    SfFlVec fric;
    SfFlVec force;
    SfFlVec tmp;
    int32_t k[3];
    int32_t damp;
    uint8_t water;

    push = mCollisionDetectorOffset;
    water = *(uint8_t *)(gobj + 0x26) == 7;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~0x100000;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~2;
    SfFlW(SfFlCOL(gobj), 0x154) &= ~0x40000;
    if (*(uint8_t *)(c + 0x102) == 6) {
        pos.vx = SfFlH(c, 0x108);
        pos.vy = SfFlH(c, 0x10A);
        pos.vz = SfFlH(c, 0x10C);
    } else
        pos = *(SfFlVec *)c;
    {
        int32_t t = SfFlH(c, 0x106) / 2 - pos.vy / 2 - SfFlW(c, 0x54) / 8192;
        if ((t < 0 ? -t : t) > 0x3FFFFFFE)
            goto end;
    }
    push.vy = (SfFlH(c, 0x106) - pos.vy) - SfFlW(c, 0x54) / 4096;
    if ((push.vy < 0 ? -push.vy : push.vy) > 0x7FFFE)
        goto end;
    push.vy <<= 12;
    if (push.vy < -0x4CC0)
        goto end;
    if (SfFlW(c, 0x54) >= 0 && !water)
        goto end;
    vel.vx = SfFlW(SfFlCOL(gobj), 0x60) + SfFlW(SfFlCOL(gobj), 0x70);
    vel.vy = SfFlW(SfFlCOL(gobj), 0x64) + SfFlW(SfFlCOL(gobj), 0x74);
    vel.vz = SfFlW(SfFlCOL(gobj), 0x68) + SfFlW(SfFlCOL(gobj), 0x78);
    if (vel.vy < 0 || water) {
        SfFlW(SfFlCOL(gobj), 0x154) |= 0x100000;
        SfFlW(SfFlCOL(gobj), 0x154) |= 2;
        SfFlW(SfFlCOL(gobj), 0x154) |= 0x40000;
    }
    if (!water) {
        SfFlW(c, 0x50) += push.vx;
        SfFlW(c, 0x54) += push.vy;
        SfFlW(c, 0x58) += push.vz;
    }
    if (water && push.vy <= 0x4CC0)
        goto end;
    if (!(SfFlW(SfFlCOL(gobj), 0x154) & 2))
        goto end;
    vel = mCollisionDetectorOffset;
    acc = *(SfFlVec *)(c + 0x60);
    fric = *(SfFlVec *)(c + 0x70);
    acc.vx += fric.vx;
    acc.vy += fric.vy;
    acc.vz += fric.vz;
    k[0] = SfFlH(c, 0x118);
    damp = SfFlH(c, 0x11A);
    memset(&tmp, 0, 16);
    tmp.vx = 0;
    tmp.vy = acc.vy;
    tmp.vz = 0;
    force = tmp;
    CollisionGobjRegisterShake(gobj, &force.vx, 0xCCC0);
    vel.vy = 0;
    if (!water) {
        if (acc.vy < 0)
            vel.vy = -acc.vy;
        if (k[0] != 0 && acc.vy < 0) {
            k[0] = EGSMathFIXMul(acc.vy, -k[0]);
            vel.vy += k[0];
        }
    } else if (k[0] != 0) {
        k[1] = EGSMathFIXMul(push.vy, k[0]);
        vel.vy += k[1];
        k[2] = EGSMathFIXMul(acc.vy + vel.vy, -k[0] * 2 / 3);
        vel.vy += k[2];
    } else if (acc.vy < 0)
        vel.vy = -acc.vy;
    if (damp != 0 && acc.vy < 0) {
        acc.vy = 0;
        fric.vx = EGSMathFIXMul(acc.vx, -damp);
        fric.vy = EGSMathFIXMul(acc.vy, -damp);
        fric.vz = EGSMathFIXMul(acc.vz, -damp);
        vel.vx += fric.vx;
        vel.vy += fric.vy;
        vel.vz += fric.vz;
    }
    SfFlW(c, 0x70) += vel.vx;
    SfFlW(c, 0x74) += vel.vy;
    SfFlW(c, 0x78) += vel.vz;
end:
    MovementGobjUpdatePosition(gobj, 1, 0);
    MovementGobjUpdateVelocity(gobj, 1, 0);
    iCollisionGobjUpdateRotation(gobj);
}
#undef SfFlCOL
#undef SfFlW
#undef SfFlH

void CollisionGobjBasicUpdate_Floor(uint8_t *gobj)
{
    extern void CollisionGobjBasicUpdate_LOS(uint8_t *gobj);
    extern void iCollisionGobjBasicUpdate_Floor(uint8_t *gobj);
    if (gobj[0x26] == 9) {
        CollisionGobjBasicUpdate_LOS(gobj);
    } else {
        iCollisionGobjBasicUpdate_Floor(gobj);
    }
}

/* CollisionGobjUpdate (SYPHON.MAP; port of SF3 main-b): per-frame collision update - clears the transient flags, runs\n * the mode update (grab / detector motion), the low-ceiling push, the position update and the fall/in-air/rotation\n * updates. */
void CollisionGobjUpdate(uint8_t *gobj)
{
#define COLLISION(g) (*(uint8_t **)((g) + 0x0c))
#define COLLISION_FLAGS(g) (*(uint32_t *)(COLLISION(g) + 0x154))
#define COLLISION_MODE(g) (*(SfCollisionMode **)(COLLISION(g) + 0x160))
    extern void iCollisionGobjUpdateModeGrab(uint8_t *gobj);
    extern void iCollisionGobjUpdateModeDetectorMotion(uint8_t *gobj);
    extern void iCollisionGobjHandleLowCeiling(uint8_t *gobj);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
    extern void iCollisionGobjUpdateInAir(uint8_t *gobj);
    extern void iCollisionGobjUpdateRotation(uint8_t *gobj);
    SfCollisionMode *mode;

    COLLISION_FLAGS(gobj) &= ~0x100000;
    COLLISION_FLAGS(gobj) &= ~0x40000;
    COLLISION_FLAGS(gobj) &= ~0x1000000;
    COLLISION_FLAGS(gobj) &= ~2;
    COLLISION_FLAGS(gobj) &= ~1;
    switch (COLLISION_MODE(gobj)->mode_00) {
    case 1:
        iCollisionGobjUpdateModeGrab(gobj);
        break;
    case 3:
        iCollisionGobjUpdateModeDetectorMotion(gobj);
        break;
    default:
        return;
    }
    mode = COLLISION_MODE(gobj);
    mode->push_08[0] = 0;
    mode->push_08[1] = 0;
    mode->push_08[2] = 0;
    mode->enable_11c[0] = 1;
    mode->enable_11c[1] = 1;
    mode->enable_11c[2] = 1;
    mode->flags_04 |= 4;
    iCollisionGobjHandleLowCeiling(gobj);
    if ((*(uint8_t **)(gobj + 8))[10] & 2 || COLLISION_MODE(gobj)->mode_00 == 1)
        MovementGobjUpdatePosition(gobj, 1, 0);
    EGSFrameUpdateHierarchy(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c));
    iCollisionGobjUpdateFallState(gobj);
    iCollisionGobjUpdateInAir(gobj);
    iCollisionGobjUpdateRotation(gobj);
#undef COLLISION
#undef COLLISION_FLAGS
#undef COLLISION_MODE
}

/* CollisionGobjBasicUpdate_LOS (SF2 0x80093CB4, 3952 bytes; SYPHON.MAP name): per-frame collision update for gobjs that use a
 * line-of-sight ray instead of the face lists - integrates velocity, casts _LOSPoint2Point from the position to the predicted
 * end point, handles the train roof / special floor cases and the flat (wall) case, damages a hit gobj, applies push/velocity
 * correction with friction and restitution, sets the floor flags and the shadow projection, then updates position.
 * Fresh C from the US retail code. Type and field names SfCbl* are guesses.
 * FORCED MATCH (constructs marked FORCED below and listed in forced_match): a union used as one shared 56-byte frame slot,
 * a struct grouping the hit byte and four results in memory, the dot sum reused as its own sign, and a single-use block
 * temporary for the hit gobj index. Each written the plain way breaks the match (3,888 / 3,900 / 3,948 / 3,944 B). */

/* CollisionGobjBasicUpdate_LOS: LOS-ray collision update */
typedef struct SfCblVec { int32_t x, y, z, pad; } SfCblVec; typedef struct SfCblObj { SfCblVec pos; uint8_t pad10[64]; SfCblVec vel; SfCblVec base; SfCblVec push; uint8_t pad80[130]; uint8_t b102; uint8_t pad103[3]; int16_t floorY; uint8_t pad108[16]; int16_t restitution; int16_t friction; uint8_t pad11c[56]; uint32_t flags; uint8_t *shadow; } SfCblObj; typedef struct SfCblGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; SfCblObj *obj; uint8_t pad10[21]; uint8_t slot; uint8_t type; } SfCblGobj; typedef struct SfCblOther { uint8_t pad00[32]; SfCblVec vel; } SfCblOther; typedef struct SfCblRay { SfCblVec *from; SfCblVec *to; uint8_t *gobj; int32_t w0c; uint8_t pad10[12]; uint8_t *hit; SfCblVec *hitPos; SfCblVec *hitNormal; int32_t w28; int32_t w2c; int32_t w30; } SfCblRay; typedef struct SfCblHitRec { uint8_t pad00[8]; int32_t type; uint8_t pad0c[60]; uint8_t *face; } SfCblHitRec; typedef struct SfCblShadow { uint8_t pad00[64]; uint32_t flags; uint8_t pad44[52]; SfCblVec pos; SfCblVec normal; } SfCblShadow; extern void EGSMath_VectorModulus(SfCblVec *v, int32_t *out); /* FORCED: steering_inline_helper - SfCblMod only stops cse from keeping sp+208 in a register across both calls (12 lines without it). */ static inline int32_t SfCblMod(SfCblVec *v, int32_t *out) { EGSMath_VectorModulus(v, out); return *out; } static inline int32_t SfCblMin(int32_t a, int32_t b) { if (b < a) { a = b; } return a; } void CollisionGobjBasicUpdate_LOS(uint8_t *gobj)
{
    /* FORCED: see the FORCED comments at the tmp union, the res struct, the sign and the gobj index */
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *D_8012A58C;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t npcGrenadeThrowerID[];
    extern int16_t gSysInfo;
    extern int32_t gTrainSpeed;
    extern SfCblHitRec *losHitsSorted;
    extern void MovementGobjUpdateVelocity(uint8_t *gobj, int32_t a, int32_t b);
    extern void MovementGobjUpdatePosition(uint8_t *gobj, int32_t a, int32_t b);
    extern void _LOSPoint2Point(SfCblRay *ray);
    extern void EGSMath_VectorModulus(SfCblVec *v, int32_t *out);
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t target, int32_t amount, int32_t kind);
    extern uint8_t ShadowCalculateProjectionMatrix(SfCblVec *normal, uint8_t *out);
    extern void iCollisionGobjUpdateFallState(uint8_t *gobj);
    extern void iCollisionGobjBasicUpdateInAir(uint8_t *gobj, int32_t in_air);
    extern void iCollisionGobjUpdateRotation(uint8_t *gobj);
#define G ((SfCblGobj *)gobj)
#define O (G->obj)
    SfCblVec pos;
    SfCblVec hitPos;
    SfCblVec hitNormal;
    SfCblVec vel;
    SfCblVec dir;
    SfCblVec next;
    SfCblVec end;
    SfCblVec push;
    SfCblVec rel;
    SfCblVec tang;
    SfCblVec nrm;
    /* FORCED: stack_shaping_union - retail keeps the LOS ray, the flat-case vector and its length, the normal and other-velocity
     * copies, the modulus outputs and the final floor pos/normal pair in ONE 56-byte frame slot (sp+208); separate locals give
     * 3,888 B. */
    union {
        SfCblRay ray;
        struct {
            SfCblVec v;
            int32_t len;
        } seg;
        SfCblVec v[2];
        int32_t len;
    } tmp;
    /* FORCED: stack_shaping_struct - the hit byte and dot/proj/along/ratio live in memory right after the scratch slot
     * (sp+264..280) in retail; plain scalars give 3,900 B. */
    struct {
        uint8_t hit;
        int32_t dot;
        int32_t proj;
        int32_t along;
        int32_t ratio;
    } res;
    uint8_t big;
    uint8_t human;
    uint8_t special;
    uint8_t moving;
    SfCblShadow *shadow;
    int32_t id;
    int32_t len;
    int32_t gap;
    uint8_t flat;
    uint8_t onTrain;
    uint8_t *other;
    int32_t floorY;

    big = G->type == 9;
    human = G->type == 1 || G->type == 2;
    if (human) {
        shadow = (SfCblShadow *)O->shadow;
    } else {
        shadow = 0;
    }
    special = 0;
    if (big) {
        special = O->b102 == 2;
    }
    O->flags &= ~0x100000;
    O->flags &= ~0x40000;
    O->flags &= ~0x1000000;
    O->flags &= ~2;
    O->flags &= ~1;
    if (big) {
        O->flags &= ~0x400;
    }
    pos = O->pos;
    if (big) {
        if (gMultiPlayerFlag) {
            if (gobj != D_8012A58C) {
                id = *(int16_t *)(sf_gPlayer2Info + 2);
            } else {
                id = *(int16_t *)(gPlayerInfo + 2);
            }
        } else if (gobj == D_8012A58C) {
            id = *(int16_t *)(gPlayerInfo + 2);
        } else {
            id = npcGrenadeThrowerID[G->slot];
        }
    } else {
        id = G->id;
    }
    MovementGobjUpdateVelocity(gobj, 1, 0);
    other = 0;
    len = 32;
    if (human) {
        len = 192;
    }
    gap = 16;
    flat = 0;
    vel = O->vel;
    next.x = pos.x + vel.x / 4096;
    next.y = pos.y + vel.y / 4096;
    next.z = pos.z + vel.z / 4096;
    GTEMath_VectorNormal((uint32_t *)&vel, (uint32_t *)&dir);
    end.x = next.x + dir.x * len / 4096;
    end.y = next.y + dir.y * len / 4096;
    end.z = next.z + dir.z * len / 4096;
    if (pos.x != end.x || pos.y != end.y || pos.z != end.z) {
        if (!special) {
            tmp.ray.from = &pos;
            tmp.ray.to = &end;
            tmp.ray.gobj = gobj;
            tmp.ray.w0c = 0;
            tmp.ray.hit = &res.hit;
            tmp.ray.hitPos = &hitPos;
            tmp.ray.hitNormal = &hitNormal;
            tmp.ray.w28 = 0;
            tmp.ray.w2c = 0;
            tmp.ray.w30 = 0;
            _LOSPoint2Point(&tmp.ray);
        }
        onTrain = 0;
        if ((gSysInfo == 5 || gSysInfo == 6) && res.hit) {
            onTrain = next.y <= -352 + gap;
        }
        if (special || onTrain) {
            int32_t floor;

            if (onTrain) {
                floor = -352;
            } else {
                floor = O->floorY;
            }
            if (floor + gap >= next.y && next.y < pos.y) {
                hitPos.y = floor;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            } else {
                res.hit = 1;
            }
        } else {
            if (!res.hit) {
                int32_t s;

                flat = 0;
                if (human) {
                    flat = __builtin_abs(hitNormal.y) < 2896;
                }
                tmp.seg.v.x = hitPos.x - next.x;
                tmp.seg.v.y = hitPos.y - next.y;
                tmp.seg.v.z = hitPos.z - next.z;
                s = EGSMathFIXMul(tmp.seg.v.x, hitNormal.x) + EGSMathFIXMul(tmp.seg.v.y, hitNormal.y) + EGSMathFIXMul(tmp.seg.v.z, hitNormal.z);
                res.dot = s;
                if (flat) {
                    gap = 96;
                    tmp.seg.v.y = 0;
                    /* FORCED: shared_steering_variable - the dot sum is turned into its sign in place (a separate sign
                     * value if-converts into another register: 3,948 B). */
                    if (s <= 0) {
                        s = s >> 31;
                    } else {
                        s = 1;
                    }
                    EGSMath_VectorModulus(&tmp.seg.v, &tmp.seg.len);
                    res.dot = s * tmp.seg.len;
                }
                res.dot = -res.dot - gap;
                if (res.dot > 0) {
                    res.hit = 1;
                }
            }
            if (pos.y >= -31807 && next.y >= -31807 && end.y >= -31807) {
                int32_t gidx;
                int32_t index;
                SfCblHitRec *hits;
                SfCblGobj *g;

                if (res.hit) {
                    goto done;
                }
                hits = losHitsSorted;
                if (hits != 0) {
                    if (hits->type == 1 || hits->type == 2) {
                        index = *(uint16_t *)(hits->face + 20) & 0x3ff;
                    } else {
                        index = -1;
                    }
                } else {
                    index = -1;
                }
                /* FORCED: single_use_temporary - block-local 'index' copied into gidx gives retail's 'move a2,v0' at the
                 * join (computing gidx directly: 3,944 B). */
                gidx = index;
                if (gidx >= 0) {
                    g = (SfCblGobj *)gGobjArray[gidx];
                } else {
                    g = 0;
                }
                res.hit = 1;
                if (hits->type == 2 && g != 0 && g->type != 15) {
                    DamageGOBJ(id, id, gidx, 100, 2194);
                } else if (g == 0 || (g->type != 1 && g->type != 2)) {
                    res.hit = 0;
                    other = (uint8_t *)g;
                }
            } else {
                hitPos.y = -31807;
                res.hit = 0;
                hitNormal.x = 0;
                hitNormal.y = 4096;
                hitNormal.z = 0;
                hitPos.x = next.x;
                hitPos.z = next.z;
            }
        }
        if (!res.hit) {
            moving = 0;
            if (flat) {
                push.x = -vel.x;
                push.y = -vel.y;
                push.z = -vel.z;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            } else {
                push.x = hitPos.x - next.x;
                push.y = hitPos.y - next.y;
                push.z = hitPos.z - next.z;
                push.x <<= 12;
                push.y <<= 12;
                push.z <<= 12;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
                tmp.v[0] = hitNormal;
                push.x = tmp.v[0].x * gap;
                push.y = tmp.v[0].y * gap;
                push.z = tmp.v[0].z * gap;
                O->vel.x += push.x;
                O->vel.y += push.y;
                O->vel.z += push.z;
            }
            rel.x = O->base.x + O->push.x;
            rel.y = O->base.y + O->push.y;
            rel.z = O->base.z + O->push.z;
            if (other != 0) {
                SfCblOther *oo = *(SfCblOther **)(other + 12);

                if (oo != 0) {
                    tmp.v[0] = oo->vel;
                    rel.x -= tmp.v[0].x;
                    rel.y -= tmp.v[0].y;
                    rel.z -= tmp.v[0].z;
                    if (gameObjectsInfo[((SfCblGobj *)other)->id * 76 + 42] == 113) {
                        moving = 1;
                    }
                }
            } else if (onTrain) {
                moving = 1;
                rel.x -= gTrainSpeed << 12;
            }
            res.proj = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            nrm.x = EGSMathFIXMul(hitNormal.x, res.proj);
            nrm.y = EGSMathFIXMul(hitNormal.y, res.proj);
            nrm.z = EGSMathFIXMul(hitNormal.z, res.proj);
            tang.x = rel.x - nrm.x;
            tang.y = rel.y - nrm.y;
            tang.z = rel.z - nrm.z;
            res.along = EGSMathFIXMul(rel.x, hitNormal.x) + EGSMathFIXMul(rel.y, hitNormal.y) + EGSMathFIXMul(rel.z, hitNormal.z);
            if (res.along <= 0) {
                int32_t fr = O->friction;
                int32_t a;
                int32_t b;

                a = SfCblMod(&nrm, &tmp.len);
                b = SfCblMod(&rel, &tmp.len);
                if (b != 0) {
                    res.ratio = EGSMathFIXDiv(a, b);
                } else {
                    res.ratio = 0;
                }
                res.ratio = SfCblMin(4096, res.ratio);
                if (big && id >= 0) {
                    uint8_t *gg = (uint8_t *)gGobjArray[id];

                    if (gg != gPlayerInfo && gg != sf_gPlayer2Info && !onTrain && (gSysInfo == 5 || gSysInfo == 6)) {
                        res.ratio = iCollisionMax(3686, res.ratio);
                    }
                }
                {
                    int32_t k = -(fr * res.ratio / 4096);

                    tang.x = EGSMathFIXMul(tang.x, k);
                    tang.y = EGSMathFIXMul(tang.y, k);
                    tang.z = EGSMathFIXMul(tang.z, k);
                }
                O->push.x += tang.x;
                O->push.y += tang.y;
                O->push.z += tang.z;
                {
                    int32_t k = -O->restitution - 4096;

                    nrm.x = EGSMathFIXMul(nrm.x, k);
                    nrm.y = EGSMathFIXMul(nrm.y, k);
                    nrm.z = EGSMathFIXMul(nrm.z, k);
                }
                O->push.x += nrm.x;
                O->push.y += nrm.y;
                O->push.z += nrm.z;
            }
            if (big && ((uint32_t)(nrm.x + 0xccc0) > 0x19980 || (uint32_t)(nrm.y + 0xccc0) > 0x19980 || (uint32_t)(nrm.z + 0xccc0) > 0x19980)) {
                O->flags |= 0x400;
            }
            O->flags |= 0x100000;
            if (hitNormal.y >= 2048) {
                O->flags |= 2;
                if (hitNormal.y >= 2896) {
                    O->flags |= 0x40000;
                } else {
                    O->flags |= 0x1000000;
                }
            } else {
                O->flags |= 1;
            }
            if (!big && (O->flags & 0x40000) && !moving) {
                SysPostMessage(24, 4, G->id, G->id, 666, 0, 0, 0);
            }
        }
    }
done:
    {
        floorY = -32767;
        if (O->flags & 2) {
            floorY = hitPos.y;
            tmp.v[0] = hitPos;
            tmp.v[1] = hitNormal;
            if (human) {
                shadow->flags = (shadow->flags & ~2) | ((ShadowCalculateProjectionMatrix(&hitNormal, (uint8_t *)shadow + 372) & 1) << 1);
            }
        } else {
            tmp.v[0].x = 0;
            tmp.v[0].y = 0;
            tmp.v[0].z = 0;
            tmp.v[1].x = 0;
            tmp.v[1].y = 0;
            tmp.v[1].z = 0;
            if (human) {
                shadow->flags &= ~2;
            }
        }
        if (!special) {
            O->floorY = floorY;
        }
        if (shadow != 0) {
            SfCblShadow *s = (SfCblShadow *)O->shadow;

            s->pos = tmp.v[0];
            s->normal = tmp.v[1];
        }
    }
    MovementGobjUpdatePosition(gobj, 1, 0);
    if (human) {
        iCollisionGobjUpdateFallState(gobj);
        iCollisionGobjBasicUpdateInAir(gobj, -((O->flags & 2) == 0) & 0x3fffffff);
    }
    iCollisionGobjUpdateRotation(gobj);
#undef O
#undef G
}

/* Name and callee names from the SF2 prototype SYPHON.MAP (prototype 0x8009005C, retail 0x80094C24, 600 bytes; SF2 player record stride 0x55C, camera at +0xE0). */
void CollisionGobjRegisterShake(uint8_t *gobj, int32_t *force, int32_t threshold)
{
    extern uint8_t *gPlayerGobj1[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayerGobj2[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t *gPlayerCamera1[] __asm__("gPlayerInfo+0xE0");
    extern uint8_t *gPlayerCamera2[] __asm__("gPlayerInfo+0x63C");
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t SquareRoot12(int32_t value);
    extern void GameCameraShakeStart(uint8_t *camera, int32_t a, int32_t b, int32_t c, SfShakeVector *shake, uint8_t *source, int32_t d);
    int32_t modulus[2];
    SfShakeVector shake;
    int32_t scale;

    EGSMath_VectorModulus(force, modulus);
    if (threshold < modulus[0]) {
        scale = *(int32_t *)(*(uint8_t **)(gobj + 0x0c) + 0x120);
        if (scale < 0)
            scale = 4096;
        scale = SquareRoot12(scale * 10);
        shake.vx = scale * (abs(force[0]) / 4096) / 4096;
        shake.vy = scale * (abs(force[1]) / 4096) / 4096;
        shake.vz = scale * (abs(force[2]) / 4096) / 4096;
        if (gobj == gPlayerGobj1[0] || gobj == gPlayerGobj2[0]) {
            shake.vx = EGSMathFIXMul(shake.vx, 409);
            shake.vy = EGSMathFIXMul(shake.vy, 409);
            shake.vz = EGSMathFIXMul(shake.vz, 409);
            GameCameraShakeStart(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xE0), 0, 2, 2, &shake, 0, 0);
        } else {
            shake.vx = EGSMathFIXMul(shake.vx, 82);
            shake.vy = EGSMathFIXMul(shake.vy, 82);
            shake.vz = EGSMathFIXMul(shake.vz, 82);
            GameCameraShakeStart(gPlayerCamera1[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
            if (gMultiPlayerFlag_far[0])
                GameCameraShakeStart(gPlayerCamera2[0], 0, 5, 1, &shake, *(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x0c), 0);
        }
    }
}

/* Pick up to three independent contact normals, moving the selected faces to
 * the front. Split the normal component among them and return the tangent via out. */
int iCollisionGetNormalAndTangentForces(int32_t *force, int32_t *out, SfLosVector *direction, int32_t *mag,
                                        uint8_t **faces, int32_t *count)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        Vec normal, tangent, axis, test, basis[3];
        int dot, check;
    } Work;
    typedef struct {
        uint8_t pad[68];
        Vec normal;
        uint8_t unused[20];
        Vec reaction;
        int weight;
    } Contact;
    extern Vec forceBasis[];
    extern int forceWeights[];
    extern void OuterProduct12(Vec *, Vec *, SfLosVector *);
    extern int EGSMath_VectorModulus(int *, int *);
    extern int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *, uint32_t *);
    Work w;
    int scalars[2];
    int n = 0, best, j, minimum;
#define F (*(Vec *)force)
#define D (*(Vec *)direction)
#define NORMAL(i) (*(Vec *)(faces[i] + 68))
#define REACTION(i) (((Contact *)faces[i])->reaction)
#define WEIGHT(i) (((Contact *)faces[i])->weight)
#define DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
#define MUL(v, a, k)                                                                                       \
    (v).x = EGSMathFIXMul((a).x, k);                                                                       \
    (v).y = EGSMathFIXMul((a).y, k);                                                                       \
    (v).z = EGSMathFIXMul((a).z, k)
#define DIV(v, a, k)                                                                                       \
    (v).x = EGSMathFIXDiv((a).x, k);                                                                       \
    (v).y = EGSMathFIXDiv((a).y, k);                                                                       \
    (v).z = EGSMathFIXDiv((a).z, k)
#define SUB(v, a, b)                                                                                       \
    (v).x = (a).x - (b).x;                                                                                 \
    (v).y = (a).y - (b).y;                                                                                 \
    (v).z = (a).z - (b).z
#define ZERO(v)                                                                                            \
    (v).x = 0;                                                                                             \
    (v).y = 0;                                                                                             \
    (v).z = 0
/* Retail spills the first coefficient before the contact store, the rest after it. */
#define ASSIGN(i)                                                                                          \
    {                                                                                                      \
        int weight = EGSMathFIXDiv(forceWeights[2 * i + 1], forceWeights[2 * i]);                          \
        register int factor __asm__("$5") = scalars[0];                                                    \
        int y;                                                                                             \
        if (i == 0) {                                                                                      \
            scalars[1] = weight;                                                                           \
            WEIGHT(i) = weight;                                                                            \
        } else {                                                                                           \
            WEIGHT(i) = weight;                                                                            \
            scalars[1] = weight;                                                                           \
        }                                                                                                  \
        forceBasis[i].x = EGSMathFIXMul(forceBasis[i].x, factor);                                          \
        forceBasis[i].y = EGSMathFIXMul(forceBasis[i].y, scalars[0]);                                      \
        forceBasis[i].z = EGSMathFIXMul(forceBasis[i].z, scalars[0]);                                      \
        REACTION(i).x = EGSMathFIXMul(forceBasis[i].x, scalars[1]);                                        \
        y = EGSMathFIXMul(forceBasis[i].y, scalars[1]);                                                    \
        factor = scalars[1];                                                                               \
        REACTION(i).y = y;                                                                                 \
        REACTION(i).z = EGSMathFIXMul(forceBasis[i].z, factor);                                            \
    }
    do {
        /* The first pass inherits stack contents (including padding) when no face qualifies.
         * Later passes carry the previous tangent in those same slots. */
        __asm__("" : "=m"(w.tangent), "=m"(w.normal.pad) : "m"(w.tangent), "m"(w.normal.pad));
        switch (n) {
        case 0:
            w.axis = F;
            break;
        case 1:
            w.axis = w.tangent;
            break;
        case 2:
            w.axis = w.tangent;
            break;
        }
        best = -1;
        minimum = 0x7fffffff;
        for (j = n; j < *count; j++) {
            w.test = NORMAL(j);
            w.dot = DOT(w.axis, w.test);
            if (((!n && w.dot < 0) || w.dot < -13088) && w.dot < minimum) {
                switch (n) {
                case 0:
                    best = j;
                    minimum = w.dot;
                    break;
                case 1:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        best = j;
                        minimum = w.dot;
                    }
                    break;
                case 2:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        w.check = DOT(w.basis[1], w.test);
                        if (abs(w.check) < 3851) {
                            best = j;
                            minimum = w.dot;
                        }
                    }
                    break;
                }
            }
        }
        if (best >= 0) {
            uint8_t *tmp;
            w.basis[n] = NORMAL(best);
            switch (n) {
            case 0:
                MUL(w.normal, w.basis[0], minimum);
                SUB(w.tangent, F, w.normal);
                break;
            case 1:
                OuterProduct12(&w.basis[1], &w.basis[0], direction);
                GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
                *mag = DOT(F, D);
                {
                    int x = EGSMathFIXMul(direction->vx, *mag);
                    register int y __asm__("$4") = direction->vy;
                    w.tangent.x = x;
                    w.tangent.y = EGSMathFIXMul(y, *mag);
                    w.tangent.z = EGSMathFIXMul(direction->vz, *mag);
                }
                SUB(w.normal, F, w.tangent);
                break;
            case 2:
                w.normal = F;
                ZERO(w.tangent);
                break;
            }
            tmp = faces[best];
            faces[best] = faces[n];
            faces[n] = tmp;
            n++;
        }
    } while (n < 3 && best >= 0);
    switch (n) {
    case 1:
        EGSMath_VectorModulus(&w.tangent.x, mag);
        if (*mag) {
            DIV(D, w.tangent, *mag);
        } else {
            ZERO(D);
        }
        break;
    case 2:
        break;
    case 3:
        *mag = 0;
        ZERO(D);
        break;
    }
    *count = n;
    *(Vec *)out = w.tangent;
    switch (*count) {
    case 1:
        REACTION(0) = w.normal;
        WEIGHT(0) = 4096;
        break;
    case 2:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[2], w.normal, scalars[0]);
        EGSMathINT_SolveLinear2VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        break;
    case 3:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        forceBasis[2] = NORMAL(2);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[3], w.normal, scalars[0]);
        EGSMathINT_SolveLinear3VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        ASSIGN(2);
        break;
    }
#undef F
#undef D
#undef NORMAL
#undef REACTION
#undef WEIGHT
#undef DOT
#undef MUL
#undef DIV
#undef SUB
#undef ZERO
#undef ASSIGN
    return 1;
}

/* iCollisionGobjGetRelativeVelocityAndRelativeForce (SYPHON.MAP; EGSMathFIXMul). Relative velocity of the gobj
 * against the other gobj (velocity +0x60 of each collision object) and the relative force: the gobj's force
 * (+0x70) scaled by its mass factor (+0x120, 4096 = 1.0) minus the change of momentum (other velocity scaled minus
 * own velocity scaled). Without another collision object the other velocity counts as zero. Returns 1. Local
 * names are authored. */
int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *gobj, uint8_t *other, int32_t *relVelocity, int32_t *relForce)
{
    typedef struct { int32_t vx, vy, vz, pad; } RvVector;
    RvVector velocity;
    RvVector otherVelocity;
    RvVector force;
    RvVector otherForce;
    RvVector momentum;
    RvVector otherMomentum;
    RvVector change;
    int32_t mass;

    velocity = *(RvVector *)(*(uint8_t **)(gobj + 0xC) + 0x60);
    force = *(RvVector *)(*(uint8_t **)(gobj + 0xC) + 0x70);
    mass = *(int32_t *)(*(uint8_t **)(gobj + 0xC) + 0x120);
    if (mass == 4096) {
        momentum = velocity;
    } else {
        momentum.vx = EGSMathFIXMul(velocity.vx, mass);
        momentum.vy = EGSMathFIXMul(velocity.vy, mass);
        momentum.vz = EGSMathFIXMul(velocity.vz, mass);
    }
    if (other && *(uint8_t **)(other + 0xC)) {
        otherVelocity = *(RvVector *)(*(uint8_t **)(other + 0xC) + 0x60);
        otherForce = *(RvVector *)(*(uint8_t **)(other + 0xC) + 0x70);
        relVelocity[0] = velocity.vx - otherVelocity.vx;
        relVelocity[1] = velocity.vy - otherVelocity.vy;
        relVelocity[2] = velocity.vz - otherVelocity.vz;
        if (mass == 4096) {
            otherMomentum = otherVelocity;
        } else {
            otherMomentum.vx = EGSMathFIXMul(otherVelocity.vx, mass);
            otherMomentum.vy = EGSMathFIXMul(otherVelocity.vy, mass);
            otherMomentum.vz = EGSMathFIXMul(otherVelocity.vz, mass);
        }
    } else {
        otherForce.vx = 0;
        otherForce.vy = 0;
        otherForce.vz = 0;
        *(RvVector *)relVelocity = velocity;
        otherMomentum.vx = 0;
        otherMomentum.vy = 0;
        otherMomentum.vz = 0;
    }
    change.vx = otherMomentum.vx - momentum.vx;
    change.vy = otherMomentum.vy - momentum.vy;
    change.vz = otherMomentum.vz - momentum.vz;
    if (mass == 4096) {
        *(RvVector *)relForce = force;
    } else {
        relForce[0] = EGSMathFIXMul(force.vx, mass);
        relForce[1] = EGSMathFIXMul(force.vy, mass);
        relForce[2] = EGSMathFIXMul(force.vz, mass);
    }
    relForce[0] -= change.vx;
    relForce[1] -= change.vy;
    relForce[2] -= change.vz;
    return 1;
}

int32_t iCollisionPhysicsGobjGetPush(uint8_t *object, uint8_t *detector,
                                    int32_t *velocityOut, int32_t *forceOut)
{
    typedef struct PushAngles {
        int16_t x, y, z, pad;
    } __attribute__((packed)) PushAngles;
    typedef union PushDirection {
        uint16_t halfwords[4];
        PushAngles angles;
    } PushDirection;
    extern void pushMemClear(void *, int32_t, uint32_t) __asm__("memset");
    extern void pushRotation(const PushAngles *, int16_t *) __asm__("RotMatrixYXZ");
    struct {
        volatile int32_t forward[4], lateral[4];
        int32_t scaled[4], surface[4];
        int8_t addX, addY, addZ;
        uint8_t pad[5];
        int32_t forceLateral, forceForward, velocityLateral, velocityForward;
        int32_t motion[4];
        int32_t strafeNormal[4];
        union {
            int16_t matrix[16];
            int32_t projected[8];
        } result;
        PushAngles angles;
        PushDirection input;
        int32_t forceDot, velocityDot;
    } work;
    register uint8_t *gobj __asm__("$22") = object;
    register uint8_t *transform __asm__("$2"), *collision __asm__("$20"), *surface __asm__("$2");
    register int32_t scale __asm__("$21");
    register int32_t *velocity __asm__("$19"), *force __asm__("$18");
    register int32_t *incomingVelocity __asm__("$6") = velocityOut;
    register int32_t *incomingForce __asm__("$7") = forceOut;

#define WORD(base, off) (*(int32_t *)((base) + (off)))
#define HALF(base, off) (*(int16_t *)((base) + (off)))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define COPY4(dst, src, r0, r1, r2, r3) do { \
    register int32_t v0 __asm__(r0), v1 __asm__(r1), v2 __asm__(r2), v3 __asm__(r3); \
    __asm__ volatile ("lw %0,%4\n\tlw %1,%5\n\tlw %2,%6\n\tlw %3,%7" \
                      : "=&r"(v0), "=&r"(v1), "=&r"(v2), "=&r"(v3) \
                      : "m"((src)[0]), "m"((src)[1]), "m"((src)[2]), "m"((src)[3])); \
    (dst)[0] = v0; \
    (dst)[1] = v1; \
    (dst)[2] = v2; \
    (dst)[3] = v3; \
} while (0)
#define ADD3(dst, src) do { \
    (dst)[0] += (src)[0]; \
    (dst)[1] += (src)[1]; \
    (dst)[2] += (src)[2]; \
} while (0)
#define SCALE3(dst, src, multiplier) do { \
    (dst)[0] = EGSMathFIXMul((src)[0], (multiplier)); \
    (dst)[1] = EGSMathFIXMul((src)[1], (multiplier)); \
    (dst)[2] = EGSMathFIXMul((src)[2], (multiplier)); \
} while (0)
/* Keep the previous product live while loading the next multiply's inputs. */
#define SCALE_CONTACT(first, normal, offset) do { \
    register int32_t arg0 __asm__("$4"), arg1 __asm__("$5"); \
    register int32_t product __asm__("$2"); \
    product = EGSMathFIXMul((first), WORD(collision, offset)); \
    __asm__ volatile ("lw %0,%3\n\tlw %1,%4" \
                      : "=&r"(arg0), "=&r"(arg1), "=r"(product) \
                      : "m"((normal)[1]), "m"(WORD(collision, offset)), "2"(product)); \
    work.scaled[0] = product; \
    work.scaled[1] = EGSMathFIXMul(arg0, arg1); \
    work.scaled[2] = EGSMathFIXMul((normal)[2], WORD(collision, offset)); \
} while (0)
#define DOT(out, lhs, rhs) do { \
    register int32_t first __asm__("$4"); \
    int32_t x, y, z; \
    __asm__ volatile ("lw %0,%1" : "=r"(first) : "m"((lhs)[0])); \
    x = EGSMathFIXMul(first, (rhs)[0]); \
    y = EGSMathFIXMul((lhs)[1], (rhs)[1]); \
    z = EGSMathFIXMul((lhs)[2], (rhs)[2]); \
    (out) = x + y + z; \
} while (0)
#define PROJECT3(dst, normal, source, slot) do { \
    register int32_t dot __asm__("$16"), factor __asm__("$5"); \
    register int32_t lane __asm__("$4"), secondLane __asm__("$4"), secondFactor __asm__("$5"); \
    register int32_t firstResult __asm__("$2"); \
    DOT(dot, source, normal); \
    lane = (normal)[0]; \
    __asm__ ("" : "=r"(dot), "=r"(lane) : "0"(dot), "1"(lane)); \
    factor = dot; \
    (slot) = factor; \
    firstResult = EGSMathFIXMul(lane, factor); \
    __asm__ volatile ("lw %0,%3\n\tlw %1,%4" \
                      : "=&r"(secondLane), "=&r"(secondFactor), "=r"(firstResult) \
                      : "m"((normal)[1]), "m"(slot), "2"(firstResult)); \
    (dst)[0] = firstResult; \
    (dst)[1] = EGSMathFIXMul(secondLane, secondFactor); \
    (dst)[2] = EGSMathFIXMul((normal)[2], slot); \
} while (0)
#define ADD_SURFACE(out, slotA, slotB) do { \
    register int32_t addX __asm__("$2"), addY __asm__("$2"), addZ __asm__("$2"); \
    __asm__ volatile ("lb %0,%1\n\tnop" : "=r"(addX) : "m"(work.addX)); \
    if (addX) { \
        __asm__ volatile ("lb %0,%1\n\tnop" : "=r"(addZ) : "m"(work.addZ)); \
        if (addZ) { \
            (out)[0] += *(volatile int32_t *)&work.surface[0]; \
            (out)[2] += work.surface[2]; \
            goto added##slotA; \
        } \
        PROJECT3(work.scaled, work.lateral, work.surface, work.slotA); \
    } else { \
        PROJECT3(work.scaled, work.forward, work.surface, work.slotB); \
    } \
    ADD3(out, work.scaled); \
added##slotA: \
    __asm__ volatile ("lb %0,%1\n\tnop" : "=r"(addY) : "m"(work.addY)); \
    if (addY) \
        (out)[1] += work.surface[1]; \
} while (0)

    KEEP(gobj);
    __asm__ volatile ("lw %0,%2\n\taddu %1,%3,$0"
                      : "=&r"(transform), "=r"(velocity)
                      : "m"(PTR(gobj, 12)), "r"(incomingVelocity));
    scale = WORD(transform, 288);
    collision = PTR(transform, 352);
    __asm__ ("" : "=r"(scale), "=r"(collision) : "0"(scale), "1"(collision));
    __asm__ volatile ("addu %0,%1,$0" : "=r"(force) : "r"(incomingForce));
    velocity[0] = 0;
    velocity[1] = 0;
    velocity[2] = 0;
    force[0] = 0;
    force[1] = 0;
    force[2] = 0;
    if (detector == PTR(collision, 288)) {
        uint8_t *rotation = PTR(PTR(gobj, 8), 12);
        register int32_t x __asm__("$4"), y __asm__("$2"), z __asm__("$3");
        x = HALF(rotation, 4);
        KEEP(x);
        work.forward[0] = x;
        y = HALF(rotation, 10);
        KEEP(y);
        x = -x;
        KEEP(x);
        work.forward[1] = y;
        z = HALF(rotation, 16);
        KEEP(z);
        y = -y;
        KEEP(y);
        work.forward[1] = y;
        work.lateral[1] = 0;
        work.lateral[2] = x;
        work.forward[2] = z;
        work.lateral[0] = z;

        if (WORD(collision, 4) & 4) {
            if (WORD(collision, 8)) {
                SCALE_CONTACT(z, work.lateral, 8);
                __asm__ volatile ("" : : "m"(work.scaled[0]), "m"(work.scaled[1]), "m"(work.scaled[2]));
                ADD3(force, work.scaled);
            }
            if (WORD(collision, 16)) {
                SCALE_CONTACT(work.forward[0], work.forward, 16);
                ADD3(force, work.scaled);
            }
            force[1] += WORD(collision, 12);
        } else {
            COPY4(force, (int32_t *)(collision + 8), "$2", "$3", "$4", "$5");
        }
        COPY4(velocity, force, "$2", "$3", "$4", "$5");
        __asm__ volatile ("" : : "m"(velocity[3]));
        if (scale != 4096 && scale) {
            velocity[0] = EGSMathFIXDiv(velocity[0], scale);
            velocity[1] = EGSMathFIXDiv(velocity[1], scale);
            velocity[2] = EGSMathFIXDiv(velocity[2], scale);
        }
        {
            register int32_t addX __asm__("$2"), addY __asm__("$4"), addZ __asm__("$3");
            __asm__ volatile ("lb %0,%2\n\tnop\n\tsltiu %0,%0,1\n\tsb %0,%1"
                              : "=&r"(addX), "=m"(work.addX) : "m"(collision[284]));
            __asm__ volatile ("lb $3,%2\n\tnop\n\tsltiu %0,$3,1\n\tsb %0,%1"
                              : "=&r"(addY), "=m"(work.addY) : "m"(collision[285]) : "$3");
            __asm__ volatile ("lb %0,%1\n\tnop\n\tsltiu %0,%0,1"
                              : "=r"(addZ) : "m"(collision[286]));
            work.addZ = addZ;
            if (addX)
                goto addSurface;
            addX = addY;
            KEEP(addX);
            if (addX)
                goto addSurface;
            addX = addZ;
            KEEP(addX);
            if (!addX)
                goto strafe;
addSurface:
            surface = PTR(collision, 288);
            COPY4(work.surface, (int32_t *)(surface + 144), "$3", "$4", "$5", "$6");
            __asm__ volatile ("" : : "m"(work.surface[0]), "m"(work.surface[1]), "m"(work.surface[2]), "m"(work.surface[3]));
            ADD_SURFACE(force, forceLateral, forceForward);
            if (scale != 4096 && scale)
                SCALE3(force, force, scale);
            if (force[1] <= 0)
                force[1] = 0;

            surface = PTR(collision, 288);
            COPY4(work.surface, (int32_t *)(surface + 80), "$3", "$4", "$5", "$6");
            __asm__ volatile ("" : : "m"(work.surface[0]), "m"(work.surface[1]), "m"(work.surface[2]), "m"(work.surface[3]));
            ADD_SURFACE(velocity, velocityLateral, velocityForward);
            if (velocity[1] <= 0)
                velocity[1] = 0;
        }
    }

strafe:
    {
        register PushDirection *input __asm__("$4");
        register uint8_t *rotation __asm__("$2");
        register int32_t clear __asm__("$5");
        int32_t pureStrafe = (uint8_t)JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(gobj);
        input = &work.input;
        if (!pureStrafe)
            goto done;
        KEEP(input);
        rotation = PTR(gobj, 32);
        rotation = PTR(rotation, 224);
        __asm__ volatile ("addu %0,$0,$0" : "=r"(clear), "=r"(rotation) : "1"(rotation));
        COPY4(work.motion, (int32_t *)(rotation + 64), "$3", "$6", "$7", "$8");
        __asm__ volatile ("" : : "m"(work.motion[0]), "m"(work.motion[1]), "m"(work.motion[2]), "m"(work.motion[3]));
        work.motion[2] = 0;
        work.motion[0] = 0;
        pushMemClear(input, clear, sizeof(work.input));
        work.input.halfwords[0] = work.motion[0];
        work.input.halfwords[1] = work.motion[1];
        work.input.halfwords[2] = work.motion[2];
        work.angles = work.input.angles;
        pushRotation(&work.angles, work.result.matrix);
        work.strafeNormal[0] = work.result.matrix[2];
        work.strafeNormal[1] = work.result.matrix[5];
        work.strafeNormal[2] = work.result.matrix[8];
        PROJECT3(work.result.projected, work.strafeNormal, force, work.forceDot);
        force[0] -= work.result.projected[0];
        force[1] -= work.result.projected[1];
        force[2] -= work.result.projected[2];
        PROJECT3(work.result.projected, work.strafeNormal, velocity, work.velocityDot);
        velocity[0] -= work.result.projected[0];
        velocity[1] -= work.result.projected[1];
        velocity[2] -= work.result.projected[2];
    }
done:
    return 1;
#undef ADD_SURFACE
#undef PROJECT3
#undef DOT
#undef SCALE_CONTACT
#undef SCALE3
#undef ADD3
#undef COPY4
#undef KEEP
#undef PTR
#undef HALF
#undef WORD
}

/* iCollisionPhysicsVectorProjectOnFaces (SYPHON.MAP, between CollisionGobjBasicUpdate_Floor's helpers; EGSMathFIXMul,
 * EGSMath_VectorModulus). count 1: removes the component of the vector along the first face's normal (+0x44);
 * count 2: keeps only the component along the given direction; count 3: zero. The optional modulus receives the
 * result's length. The dot products are stored through a pointer (addressable locals, retail keeps them on the
 * stack); the direction is a struct so its loads may pass the dot store, as in retail. */
void iCollisionPhysicsVectorProjectOnFaces(int32_t *vector, uint8_t **faces, int32_t count, SfLosVector *direction,
                                           int32_t *result, int32_t *modulus)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
#define VECTOR_DOT(a, b, d) ({ int32_t *d_ = (d); *d_ = EGSMathFIXMul((a)[0], (b)[0]) + EGSMathFIXMul((a)[1], (b)[1]) + EGSMathFIXMul((a)[2], (b)[2]); })
    int32_t proj[3];
    int32_t dot;
    int32_t dot2;

    if (count == 1) {
        VECTOR_DOT(vector, (int32_t *)(*faces + 0x44), &dot);
        proj[0] = EGSMathFIXMul(*(int32_t *)(*faces + 0x44), dot);
        proj[1] = EGSMathFIXMul(*(int32_t *)(*faces + 0x48), dot);
        proj[2] = EGSMathFIXMul(*(int32_t *)(*faces + 0x4C), dot);
        result[0] = vector[0] - proj[0];
        result[1] = vector[1] - proj[1];
        result[2] = vector[2] - proj[2];
        if (modulus) {
            EGSMath_VectorModulus(result, modulus);
        }
    } else if (count == 2) {
        VECTOR_DOT(vector, &direction->vx, &dot2);
        result[0] = EGSMathFIXMul(direction->vx, dot2);
        result[1] = EGSMathFIXMul(direction->vy, dot2);
        result[2] = EGSMathFIXMul(direction->vz, dot2);
        if (modulus) {
            *modulus = dot2 < 0 ? -dot2 : dot2;
        }
    } else if (count == 3) {
        result[0] = 0;
        result[1] = 0;
        result[2] = 0;
        if (modulus) {
            *modulus = 0;
        }
    }
#undef VECTOR_DOT
}

int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *face, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus((int32_t *)(face + 0x68), &modulus);
    *force = EGSMathFIXMul(*(int32_t *)(face + 0x84), modulus);
    return 1;
}

int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t *velocity, int32_t friction, int32_t *force)
{
    extern void EGSMath_VectorModulus(int32_t *vector, int32_t *modulus);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t EGSMathFIXDiv(int32_t a, int32_t b);
    int32_t modulus;
    EGSMath_VectorModulus(velocity, &modulus);
    if (friction < modulus) {
        force[0] = EGSMathFIXMul(velocity[0], -friction);
        force[1] = EGSMathFIXMul(velocity[1], -friction);
        force[2] = EGSMathFIXMul(velocity[2], -friction);
        force[0] = EGSMathFIXDiv(force[0], modulus);
        force[1] = EGSMathFIXDiv(force[1], modulus);
        force[2] = EGSMathFIXDiv(force[2], modulus);
    } else {
        force[0] = -velocity[0];
        force[1] = -velocity[1];
        force[2] = -velocity[2];
    }
    return 1;
}

/* iCollisionPhysicsApplySquish (SYPHON.MAP; EGSMath_VectorModulus, EGSMathFIXMul). Sums the normals (+0x44) of the
 * faces whose normal y (+0x48) is at least the limit at info+0x1C; when any qualify, each such normal is scaled by
 * the squish strength (0x19998 for a type-2 gobj with type bits 1 and 19 set, else 0xCCCC; divided by the length of
 * the summed normal when more than one face qualifies) and subtracted from the velocity. Local names are authored; the strength reuses the loop counter (as retail's\n * register use shows) and only the first product is stored through an integer-cast address (gcc 2.7.2 alias rule). */
void iCollisionPhysicsApplySquish(uint8_t *gobj, uint8_t *info, uint8_t **faces, int32_t count, int32_t *velocity)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        uint32_t one_ = 1; \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = one_ << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    typedef struct { int32_t vx, vy, vz, pad; } SqVector;
    typedef struct { uint8_t pad_00[0x44]; int32_t normal[3]; } SqFace;
    typedef struct { SqFace *face; } SqFaceRef;
    SqVector sum = {0, 0, 0, 0};
    int32_t push[3];
    int32_t modulus;
    int32_t i;
    int32_t hits;
    int32_t scale;
    uint8_t *type;

    hits = 0;
    for (i = 0; i < count; i++) {
        if (*(int32_t *)(faces[i] + 0x48) >= *(int16_t *)(info + 0x1C)) {
            sum.vx += *(int32_t *)(faces[i] + 0x44);
            sum.vy += *(int32_t *)(faces[i] + 0x48);
            hits++;
            sum.vz += *(int32_t *)(faces[i] + 0x4C);
        }
    }
    if (hits > 0) {
        type = *(uint8_t **)(gobj + 0x10);
        if (type[0xC] == 2 && BIT_ARRAY_TEST(type, 1) && BIT_ARRAY_TEST(type, 19)) {
            i = 0x19998;
        } else {
            i = 0xCCCC;
        }
        scale = i;
        if (hits >= 2) {
            EGSMath_VectorModulus(&sum.vx, &modulus);
            scale = (i << 12) / modulus;
        }
        for (i = 0; i < count; i++) {
            if (*(int32_t *)((faces[i]) + 0x48) >= *(int16_t *)(info + 0x1C)) {
                int32_t *out = push;
                *(int32_t *)((uint32_t)push + 0) = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x44), -scale);
                out[1] = EGSMathFIXMul(((SqFaceRef *)&faces[i])->face->normal[1], -scale);
                out[2] = EGSMathFIXMul(*(int32_t *)((faces[i]) + 0x4C), -scale);
                velocity[0] += push[0];
                velocity[1] += push[1];
                velocity[2] += push[2];
            }
        }
    }
#undef BIT_ARRAY_TEST
}

int32_t CollisionPhysicsGobj_DetectorMotion(uint8_t *gobj, int32_t unused,
                                           uint8_t *detector, uint8_t **contacts, int32_t count)
{
    extern int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *, uint8_t *, int32_t *, int32_t *);
    extern void iCollisionPhysicsGobjGetPush(uint8_t *, uint8_t *, int32_t *, int32_t *);
    extern int iCollisionGetNormalAndTangentForces(int32_t *, int32_t *, SfLosVector *, int32_t *, uint8_t **, int32_t *);
    extern void iCollisionPhysicsVectorProjectOnFaces(int32_t *, uint8_t **, int32_t, SfLosVector *, int32_t *, int32_t *);
    extern int32_t iCollisionPhysicsFaceGetFrictionForceValue(uint8_t *, int32_t *);
    extern int32_t iCollisionPhysicsGetKineticFrictionForce(int32_t *, int32_t, int32_t *);
    extern void iCollisionPhysicsApplySquish(uint8_t *, uint8_t *, uint8_t **, int32_t, int32_t *);
    extern void PhysicsGobjRegisterForce(uint8_t *, int32_t *);
    struct {
        int32_t velocity[4], force[4], pushVelocity[4], pushForce[4];
        int32_t normalForce[4], tangentForce[4];
        SfLosVector direction;
        int32_t reaction[4], normalMagnitude, reserved;
        int32_t projectedVelocity[4], sumFriction[4], faceFriction[4];
        int32_t speed, frictionMagnitude;
        uint8_t *volatile gobj;
        int32_t pad;
        volatile uint8_t canSlide;
        uint8_t tail[24];
    } work;
    register uint8_t *physics;
    register uint8_t *incomingContact __asm__("$6") = detector;
    register uint8_t *contact __asm__("$19"), **faces __asm__("$22");
    register int32_t firstCount __asm__("$2");
    register uint32_t previous __asm__("$2");
    register uint8_t wasSliding __asm__("$18");
    register uint32_t sliding __asm__("$23");
    register uint32_t reactionSlide __asm__("$2");
    register int32_t i __asm__("$17"), staticFriction __asm__("$21");
    register uint32_t isSliding __asm__("$20");
    register uint8_t **cursor __asm__("$16");
    register SfLosVector *direction __asm__("$16");

#define WORD(base, off) (*(int32_t *)((base) + (off)))
#define HALF(base, off) (*(int16_t *)((base) + (off)))
#define PTR(base, off) (*(uint8_t **)((base) + (off)))
#define KEEP(value) __asm__ ("" : "=r"(value) : "0"(value))
#define ADD_VECTOR(dst, src) do { \
    (dst)[0] += (src)[0]; \
    (dst)[1] += (src)[1]; \
    (dst)[2] += (src)[2]; \
} while (0)
#define FETCH_PAIR(a, b) do { \
    __asm__ ("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); \
} while (0)
#define ADD_COMPONENTS(dst1, src1, dst2, src2) do { \
    register int32_t a __asm__("$2") = (dst1)[0]; \
    register int32_t b __asm__("$4") = (src1)[0]; \
    register int32_t c __asm__("$3") = (dst1)[1]; \
    register int32_t d __asm__("$5") = (src1)[1]; \
    __asm__ ("" : "=r"(a), "=r"(b), "=r"(c), "=r"(d) : "0"(a), "1"(b), "2"(c), "3"(d)); \
    (dst1)[0] = a + b; \
    __asm__ volatile ("" : : "m"((dst1)[0]) : "memory"); \
    a = (dst1)[2]; \
    b = (src1)[2]; \
    FETCH_PAIR(a, b); \
    (dst1)[1] = c + d; \
    __asm__ volatile ("" : : "m"((dst1)[1]) : "memory"); \
    c = (dst2)[0]; \
    d = (src2)[0]; \
    FETCH_PAIR(c, d); \
    __asm__ ("addu %0,%0,%2" : "=r"(a) : "0"(a), "r"(b)); \
    (dst1)[2] = a; \
    __asm__ volatile ("" : : "m"((dst1)[2]) : "memory"); \
    a = (dst2)[1]; \
    b = (src2)[1]; \
    FETCH_PAIR(a, b); \
    __asm__ ("addu %0,%0,%2" : "=r"(c) : "0"(c), "r"(d)); \
    (dst2)[0] = c; \
    __asm__ volatile ("" : : "m"((dst2)[0]) : "memory"); \
    c = (dst2)[2]; \
    d = (src2)[2]; \
    FETCH_PAIR(c, d); \
    (dst2)[1] = a + b; \
    (dst2)[2] = c + d; \
} while (0)
    work.gobj = gobj;
    physics = PTR(PTR(gobj, 12), 352);
    __asm__ volatile ("lw %0,%2\n\tmove %1,%3" : "=r"(previous), "=r"(contact)
                      : "m"(WORD(physics, 4)), "r"(incomingContact));
    wasSliding = previous & 1;
    KEEP(wasSliding);
    work.canSlide = (previous >> 1) & 1;
    WORD(physics, 4) = previous & ~1U;
    firstCount = count;
    if (firstCount) {
        register int32_t topNormal __asm__("$7");
        register uint8_t *topObject __asm__("$5");
        register uint8_t **scan __asm__("$6");
        faces = contacts;
        __asm__ ("lui %0,0x8000\n\tori %0,%0,1" : "=r"(topNormal) : "r"(faces));
        topObject = 0;
        KEEP(topObject);
        i = 0;
        if (firstCount > 0) {
            register int32_t limit __asm__("$8") = firstCount;
            KEEP(limit);
            scan = faces;
            do {
                register uint8_t *face __asm__("$3") = *scan;
                register int32_t normalY __asm__("$4") = WORD(face, 72);
                FETCH_PAIR(face, normalY);
                KEEP(i);
                if (topNormal < normalY) {
                    topObject = PTR(face, 136);
                    topNormal = normalY;
                    KEEP(topObject);
                    KEEP(topNormal);
                }
                ++scan;
            } while (++i < limit);
        }
        iCollisionGobjGetRelativeVelocityAndRelativeForce(work.gobj, topObject, work.velocity, work.force);
        iCollisionPhysicsGobjGetPush(work.gobj, contact, work.pushVelocity, work.pushForce);
        if (!WORD(physics, 296)) {
            ADD_COMPONENTS(work.velocity, work.pushVelocity, work.force, work.pushForce);
        } else {
            work.velocity[1] += work.pushVelocity[1];
            work.force[1] += work.pushForce[1];
        }
        {
            register int32_t *forceArg __asm__("$4") = work.force;
            register int32_t *tangentArg __asm__("$5") = work.tangentForce;
            FETCH_PAIR(forceArg, tangentArg);
            direction = &work.direction;
            KEEP(direction);
            iCollisionGetNormalAndTangentForces(forceArg, tangentArg, direction,
                                                &work.normalMagnitude, faces, &count);
        }
        work.normalForce[0] = work.force[0] - work.tangentForce[0];
        work.normalForce[1] = work.force[1] - work.tangentForce[1];
        work.normalForce[2] = work.force[2] - work.tangentForce[2];
        if (count)
            goto hasContacts;
    }
    __asm__ volatile ("# no detector contacts");
    return 1;

hasContacts:
    if (WORD(physics, 296) && count != 3) {
        work.pushVelocity[1] = 0;
        work.pushForce[1] = 0;
        iCollisionPhysicsVectorProjectOnFaces(work.pushVelocity, faces, count, direction,
                                             work.pushVelocity, 0);
        iCollisionPhysicsVectorProjectOnFaces(work.pushForce, faces, count, direction,
                                             work.pushForce, 0);
        ADD_COMPONENTS(work.velocity, work.pushVelocity, work.force, work.pushForce);
    }
    work.reaction[0] = 0;
    work.reaction[1] = 0;
    work.reaction[2] = 0;
    iCollisionPhysicsVectorProjectOnFaces(work.velocity, faces, count, &work.direction,
                                         work.projectedVelocity, &work.speed);
    i = 0;
    if (count > 0) {
        register uint8_t **outFaces __asm__("$7") = faces;
        do {
            register uint8_t *face __asm__("$2") = *outFaces;
            register int32_t x __asm__("$3") = work.projectedVelocity[0];
            register int32_t y __asm__("$4") = work.projectedVelocity[1];
            register int32_t z __asm__("$5") = work.projectedVelocity[2];
            register int32_t pad __asm__("$6");
            /* The retail copy includes the fourth word of the stack vector. */
            __asm__ volatile ("lw %0,%1" : "=r"(pad)
                              : "m"(work.projectedVelocity[3]), "r"(face), "r"(x), "r"(y), "r"(z));
            WORD(face, 88) = x;
            WORD(face, 92) = y;
            WORD(face, 96) = z;
            WORD(face, 100) = pad;
            ++outFaces;
        } while (++i < count);
    }

    /* Select the entry/continuation speed threshold and reset the contact scan. */
    __asm__ volatile (".set\tnoreorder\n\t"
                      "andi $2,%2,255\n\tbnez $2,1f\n\tnop\n\t"
                      "lw $2,%3\n\tnop\n\tslti $2,$2,14401\n\t"
                      "beqz $2,2f\n\tmove %0,$0\n\tj 3f\n\tnop\n"
                      "1:\tlw $2,%3\n\tnop\n\tslti $2,$2,7841\n\t"
                      "bnez $2,3f\n\tmove %0,$0\n"
                      "2:\tlbu %0,%4\n\tj 4f\n\taddu %1,$0,$0\n"
                      "3:\taddu %1,$0,$0\n4:\n\t.set\treorder"
                      : "=r"(sliding), "=r"(i)
                      : "r"(wasSliding), "m"(work.speed), "m"(work.canSlide)
                      : "$2");
    work.sumFriction[0] = 0;
    work.sumFriction[1] = 0;
    work.sumFriction[2] = 0;
    staticFriction = 0;
    if (count > 0) {
        register int32_t unit __asm__("$18");
        __asm__ ("andi %0,%2,255\n\taddiu %1,$0,4096"
                 : "=r"(isSliding), "=r"(unit) : "r"(sliding));
        cursor = faces;
        do {
            register uint8_t *face __asm__("$3") = *cursor;
            register int32_t faceCoefficient __asm__("$4"), contactFriction __asm__("$5");
            register int32_t normalY __asm__("$4"), lower __asm__("$2");
            lower = HALF(contact, 28);
            normalY = WORD(face, 72);
            __asm__ ("" : "=r"(face), "=r"(lower), "=r"(normalY)
                    : "0"(face), "1"(lower), "2"(normalY));
            if (normalY < lower || HALF(contact, 30) < normalY)
                goto steepFace;
            if (!isSliding) {
                faceCoefficient = WORD(face, 124);
                KEEP(faceCoefficient);
                if (faceCoefficient == unit) {
                    WORD(face, 132) = WORD(contact, 40);
                    goto frictionReady;
                }
                contactFriction = WORD(contact, 40);
                KEEP(contactFriction);
                if (contactFriction == unit)
                    goto unitFriction;
                __asm__ volatile ("# upper static coefficient");
                goto scale;
            }
            faceCoefficient = WORD(face, 128);
            if (faceCoefficient == unit) {
                WORD(face, 132) = WORD(contact, 44);
                goto frictionReady;
            }
            contactFriction = WORD(contact, 44);
            KEEP(contactFriction);
            if (contactFriction == unit)
                goto unitFriction;
            __asm__ volatile ("# upper kinetic coefficient");
            goto scale;
steepFace:
            if (!isSliding) {
                face = *(uint8_t *volatile *)cursor;
                faceCoefficient = WORD(face, 124);
                KEEP(faceCoefficient);
                if (faceCoefficient == unit) {
                    WORD(face, 132) = WORD(contact, 32);
                    goto frictionReady;
                }
                contactFriction = WORD(contact, 32);
                KEEP(contactFriction);
                if (contactFriction == unit)
                    goto unitFriction;
                __asm__ volatile ("# lower static coefficient");
                goto scale;
            }
            face = *(uint8_t *volatile *)cursor;
            faceCoefficient = WORD(face, 128);
            KEEP(faceCoefficient);
            if (faceCoefficient == unit) {
                WORD(face, 132) = WORD(contact, 36);
                goto frictionReady;
            }
            contactFriction = WORD(contact, 36);
            KEEP(contactFriction);
            if (contactFriction != unit)
                goto scale;
unitFriction:
            WORD(face, 132) = faceCoefficient;
            goto frictionReady;
scale:
            WORD(*cursor, 132) = EGSMathFIXMul(faceCoefficient, contactFriction);
frictionReady:
            iCollisionPhysicsFaceGetFrictionForceValue(*cursor, &work.frictionMagnitude);
            if (isSliding) {
                iCollisionPhysicsGetKineticFrictionForce((int32_t *)(*cursor + 88), work.frictionMagnitude, work.faceFriction);
                ADD_VECTOR(work.sumFriction, work.faceFriction);
            } else {
                staticFriction += work.frictionMagnitude;
            }
            ++cursor;
        } while (++i < count);
    }
    __asm__ ("andi %0,%1,255" : "=r"(reactionSlide) : "r"(sliding));
    if (reactionSlide) {
        register int32_t x __asm__("$2") = work.normalForce[0];
        register int32_t y __asm__("$4") = work.normalForce[1];
        register int32_t z __asm__("$3") = work.normalForce[2];
        register int32_t addX __asm__("$5") = work.sumFriction[0];
        __asm__ ("" : "=r"(x), "=r"(y), "=r"(z), "=r"(addX)
                : "0"(x), "1"(y), "2"(z), "3"(addX));
        x = -x;
        y = -y;
        FETCH_PAIR(x, y);
        work.reaction[0] = x;
        __asm__ volatile ("" : : "m"(work.reaction[0]) : "memory");
        __asm__ ("addu %0,%0,%2" : "=r"(x) : "0"(x), "r"(addX));
        work.reaction[0] = x;
        __asm__ volatile ("" : : "m"(work.reaction[0]) : "memory");
        x = work.sumFriction[1];
        addX = work.sumFriction[2];
        FETCH_PAIR(x, addX);
        z = -z;
        KEEP(z);
        work.reaction[1] = y;
        work.reaction[2] = z;
        __asm__ volatile ("" : : "m"(work.reaction[1]), "m"(work.reaction[2]) : "memory");
        __asm__ ("addu %0,%0,%2" : "=r"(y) : "0"(y), "r"(x));
        work.reaction[1] = y;
        work.reaction[2] = z + addX;
    } else {
        if (work.normalMagnitude < staticFriction || !work.canSlide) {
            work.reaction[0] = -work.force[0];
            work.reaction[1] = -work.force[1];
            work.reaction[2] = -work.force[2];
        } else {
            sliding = 1;
            KEEP(sliding);
            work.reaction[0] = -work.normalForce[0];
            work.reaction[1] = -work.normalForce[1];
            work.reaction[2] = -work.normalForce[2];
        }
    }
    if (!WORD(physics, 12)) {
        register uint8_t *object __asm__("$4");
        register uint8_t *target __asm__("$5") = contact;
        register int32_t *reaction __asm__("$2");
        __asm__ volatile ("lw %0,%2\n\tla %1,%3" : "=r"(object), "=r"(reaction)
                          : "m"(work.gobj), "m"(work.reaction[0]), "r"(target));
        iCollisionPhysicsApplySquish(object, target, faces, count, reaction);
    }
    PhysicsGobjRegisterForce(work.gobj, work.reaction);
    {
        register int32_t success __asm__("$2") = 1;
        register uint32_t next __asm__("$3"), mask __asm__("$4");
        KEEP(success);
        __asm__ volatile ("lw %0,%2\n\taddiu %1,$0,-2" : "=r"(next), "=r"(mask)
                          : "m"(WORD(physics, 4)));
        next &= mask;
        __asm__ ("or %0,%1,%0" : "=r"(next) : "r"(sliding), "0"(next));
        WORD(physics, 4) = next;
        return success;
    }
#undef ADD_VECTOR
#undef ADD_COMPONENTS
#undef FETCH_PAIR
#undef KEEP
#undef PTR
#undef HALF
#undef WORD
}
