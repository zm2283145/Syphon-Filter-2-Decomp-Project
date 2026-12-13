#include "sf/recovered.h"

/* Bulk sweep round 27: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* sf_func_800B8A64: Pairwise collision-face pruning: for each active, in-range object pair whose facing normals oppose (dot < -3547), drops one face via iCollisionRemoveFaceFromListAndDecrementIndex. */
void sf_func_800B8A64(uint8_t **objects, int32_t *count)
{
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
    auto inline void sfDot(int32_t *u, int32_t *v, int32_t *out)
    {
        *out = u[0] * v[0] + u[1] * v[1] + u[2] * v[2];
        *out /= 4096;
    }    extern void func_800B8958(uint8_t **objects, int32_t *index, int32_t *count);
    int32_t dot;
    int32_t i;
    int32_t j;
    uint8_t *a;
    uint8_t *b;
    uint8_t *p;
    uint8_t *q;

    for (i = 0; i < *count; i++) {
        a = objects[i];
        p = *(uint8_t **)(a + 144);
        if (*(int32_t *)(a + 140) < 20960
            && !iBitArrayTestBits((uint32_t *)(p + 18), 15)
            && (*(int32_t *)(a + 164) & 1)) {
            for (j = 0; j < *count; j++) {
                b = objects[j];
                q = *(uint8_t **)(b + 144);
                if (b != a
                    && !iBitArrayTestBits((uint32_t *)(q + 18), 15)
                    && (*(int32_t *)(b + 164) & 1)) {
                    sfDot((int32_t *)(a + 68), (int32_t *)(b + 68), &dot);
                    if (dot < -3547) {
                        if (*(int32_t *)(a + 140) < *(int32_t *)(b + 140)) {
                            func_800B8958(objects, &i, count);
                            break;
                        }
                        func_800B8958(objects, &j, count);
                    }
                }
            }
        }
    }
}

/* sf_func_8009FD28: Aim/stance classifier: rejects busy states (7, 9, 12, status bits 10/13, model flag 0x20), then selects stance mode (ctx+44) and sub-flag (ctx+48) from state, weapon kind and sub-state; clears mode 1 when status bit 24 is set. */
int32_t sf_func_8009FD28(uint8_t *ctx)
{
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
        return (bits[word] & mask) != 0;
    }
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t D_8012F630[];
    uint8_t *gobj = *(uint8_t **)(ctx + 4);
    uint8_t *p = *(uint8_t **)(gobj + 0x10);
    uint8_t state = p[12];
    int32_t kind;
    int32_t skip;
    uint8_t *q;
    uint8_t *r;
    int32_t k;

    if (state == 7 || iBitArrayTestBits((uint32_t *)p, 13) || state == 9 || iBitArrayTestBits((uint32_t *)p, 10)
        || state == 12 || (*(uint32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 344) + 64) & 0x20)) {
        return 0;
    }
    if (state == 8 || state == 17) {
        if (iBitArrayTestBits((uint32_t *)p, 21)) {
            if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
                k = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
            } else {
                k = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
            }
            if (k != 0x16 && k != 0x17) {
                goto set1;
            }
        }
        if ((*(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10))[12] == 17) {
        set1:
            *(int32_t *)(ctx + 44) = 1;
            ctx[48] = 0;
        } else {
            *(int32_t *)(ctx + 44) = 0;
            ctx[48] = 0;
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        skip = 0;
        if (kind == 0 || kind == 0x13 || kind == 0x14 || D_8012F630[kind * 0x24] == 0 || kind == 0x16 || kind == 0x17) {
            skip = 1;
        }
        if (skip) {
            q = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (q[12] == 2 && !iBitArrayTestBits((uint32_t *)q, 1)) {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 1;
            }
        } else {
            r = *(uint8_t **)(*(uint8_t **)(ctx + 4) + 0x10);
            if (r[13] == 2) {
                *(int32_t *)(ctx + 44) = 1;
                ctx[48] = 1;
            } else if (r[13] == 5) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 1;
                    ctx[48] = 0;
                }
            } else if (r[13] == 3) {
                *(int32_t *)(ctx + 44) = 2;
                ctx[48] = 1;
            } else if (r[13] == 6) {
                if (iBitArrayTestBits((uint32_t *)r, 1)) {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 1;
                } else {
                    *(int32_t *)(ctx + 44) = 2;
                    ctx[48] = 0;
                }
            } else {
                *(int32_t *)(ctx + 44) = 0;
                ctx[48] = 0;
            }
        }
    }
    if (iBitArrayTestBits(*(uint32_t **)(*(uint8_t **)(ctx + 4) + 0x10), 24) && *(int32_t *)(ctx + 44) == 1) {
        *(int32_t *)(ctx + 44) = 0;
    }
    return 1;
}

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
