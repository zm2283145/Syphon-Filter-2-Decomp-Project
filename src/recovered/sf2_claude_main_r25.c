#include "sf/recovered.h"

/* Claude MAIN matcher round 25: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iFriendlyGobjClassifyEdge: Sorts one friendly-AI edge into the six 25-entry edge lists of the context (+0x48, 296-byte lists) by its screen-space span (edge y +4/+20 relative to ctx +0x728, scroll ctx +0x718) and its two flag bits at +0x45 (tagged bit array) / +0x44 bit 2; each accepted edge stores the span midpoint at +0x40. Bit test and list-room check are file-scope static inline helpers. */
static inline int32_t sfEdgeBitTest(void *ptr, int32_t index) { uint32_t *bits = (uint32_t *)ptr; uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { index += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = index >> 5; mask = 1 << (index & 0x1f); return (bits[word] & mask) != 0; } static inline uint8_t sfEdgeListRoom(void *list) { if (*(int32_t *)list < 25) return 1; return 0; } void iFriendlyGobjClassifyEdge(uint8_t *gobj, uint8_t *ctx, uint8_t *edge)
{
    typedef struct { int32_t n; uint8_t *e[73]; } SfEdgeList;
    typedef struct { uint8_t pad[72]; SfEdgeList lists[6]; } SfEdgeCtx;
#define EDGE_ADD(k) \
    if (sfEdgeListRoom(&((SfEdgeCtx *)ctx)->lists[k])) { \
        ((SfEdgeCtx *)ctx)->lists[k].e[((SfEdgeCtx *)ctx)->lists[k].n++] = edge; \
        *(int16_t *)(edge + 64) = mid; \
    }
    int32_t a = *(int32_t *)(edge + 4);
    int32_t b = *(int32_t *)(edge + 20);
    int32_t mid = (a + b) / 2 - *(int32_t *)(ctx + 1832);
    int32_t lo;
    int32_t s;

    if (a < b) {
        lo = a - *(int32_t *)(ctx + 1832);
        a = b - *(int32_t *)(ctx + 1832);
    } else {
        lo = b - *(int32_t *)(ctx + 1832);
        a = a - *(int32_t *)(ctx + 1832);
    }
    s = *(int32_t *)(ctx + 1816);
    if ((s >= 0 && a >= 168 && lo <= s + 251) ||
        (s <= 0 && a >= *(int32_t *)(ctx + 1816) + 168 && lo < 252)) {
        EDGE_ADD(3)
        if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4))
            EDGE_ADD(4)
    }
    if (a >= -48 && lo < 33) {
        if (sfEdgeBitTest(edge + 69, 1))
            EDGE_ADD(0)
        EDGE_ADD(1)
    }
    if (sfEdgeBitTest(edge + 69, 0) && !(*(int32_t *)(edge + 68) & 4) && a >= 64 && lo < 201)
        EDGE_ADD(2)
    if (!(*(int32_t *)(edge + 68) & 4) && a >= 219 && lo < 417)
        EDGE_ADD(5)
#undef EDGE_ADD
}

/* GobjLOSLoop: Line-of-sight pass over the game objects linked into one sector (list heads at 0x801360A8): refreshes each object's hit box (InitBxv), skips the two excluded objects of the LOS request (+0xA0/+0xA4), and either collects its sector polygons (EGSDisplayLOSSectorPolys, flag 0x1000000) into losSectorHitArray or tests its box (LOSRotBoxV) and appends a hit to losHitArray (max 20). One register hint: the list node is in $18 (s2). */
static inline int32_t sfLosForced(uint8_t *obj, uint8_t *info) { return (obj[10] & 0x20) || (*(int32_t *)(info + 40) & 0x8000); } void GobjLOSLoop(uint8_t *los, int32_t sector)
{
    typedef struct { int32_t v[8]; } SfLosLine;
    typedef struct { int32_t x, y, z, pad; } SfLosVec;
    typedef struct { uint8_t pad_00[8]; void *sub_08; uint8_t sub_0c[8]; int32_t mode_14; } SfLosFace;
    typedef struct { uint8_t pad_00[8]; int32_t sector_08; uint8_t *box_0c; uint8_t pad_10[56]; uint8_t *obj_48; uint8_t *node_4c; } SfLosHit;
    typedef struct { uint8_t pad_00[8]; uint8_t *obj_08; int32_t sector_0c; } SfLosSectorHit;
    extern uint8_t *D_801360A8[];
    extern SfLosLine losLine;
    extern SfLosFace losAnimFace;
    extern uint32_t losHitCount;
    extern SfLosHit losHitArray[];
    extern uint32_t losSectorHitCount;
    extern SfLosSectorHit losSectorHitArray[];
    extern uint16_t D_8011F94C;
    extern uint8_t D_8011F1C8;
    extern int32_t D_8011F95C;
    extern int16_t losEndPointZ;
    extern void LOSVectorNormal(void *in, void *out);
    extern void InitBxv(uint8_t *box);
    extern void LOSSetupGTE(uint32_t frame);
    extern int32_t LOSOnScreen(int32_t a, int32_t b);
    extern void EGSDisplayLOSSectorPolys(uint8_t *hmd, int32_t a, int32_t b, int32_t c);
    extern int32_t LOSRotBoxV(void *box, int32_t dist, void *out, void *result);
    SfLosLine line;
    SfLosLine dir;
    uint8_t *ex0 = *(uint8_t **)(los + 160);
    uint8_t *ex1 = *(uint8_t **)(los + 164);
    register uint8_t *node asm("$18") = D_801360A8[sector];
    uint8_t *gobj;
    uint8_t *obj;
    uint8_t vis;
    SfLosHit *hit;
    uint8_t *info;
    uint8_t *box;
    int32_t flags;
    int32_t old;
    int32_t n;

    line = losLine;
    hit = &losHitArray[losHitCount];
    LOSVectorNormal(&losLine.v[4], &dir);
    losAnimFace.mode_14 = 3;
    losAnimFace.sub_08 = losAnimFace.sub_0c;
    for (; node != 0; node = *(uint8_t **)(node + 16)) {
        gobj = *(uint8_t **)node;
        obj = *(uint8_t **)(gobj + 8);
        info = *(uint8_t **)(obj + 16);
        vis = sfLosForced(obj, info);
        if (*(int32_t *)(info + 116) == -1)
            InitBxv(info);
        box = info + 48;
        if (!vis)
            *(int32_t *)(info + 48) = -1;
        else
            *(int32_t *)(info + 48) = 0;
        if (*(int32_t *)obj == 0 || gobj == ex1 || gobj == ex0)
            continue;
        LOSSetupGTE(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 12));
        if (!LOSOnScreen(6000, 150) && !vis)
            continue;
        hit->obj_48 = obj;
        flags = *(int32_t *)(info + 40);
        D_8011F94C++;
        if (flags & 0x20000000)
            continue;
        if (D_8011F1C8 && (flags & 0x40000))
            continue;
        if (flags & 0x1000000) {
            old = losSectorHitCount;
            EGSDisplayLOSSectorPolys(*(uint8_t **)(*(uint8_t **)(obj + 16) + 32), 1, 1, D_8011F95C);
            for (n = losSectorHitCount - old; n > 0; n--) {
                losSectorHitArray[losSectorHitCount - n].obj_08 = obj;
                losSectorHitArray[losSectorHitCount - n].sector_0c = sector;
            }
        } else if (LOSRotBoxV(box, losEndPointZ, hit, &losLine)) {
            hit->node_4c = node;
            hit->sector_08 = sector;
            hit->box_0c = box;
            if (losHitCount < 19)
                losHitCount++;
            hit = &losHitArray[losHitCount];
        }
    }
}

/* InitBxv2: Builds an 8-corner hit box (SVECTOR corners at +4, radius in corner 0's pad) from 32-byte min/max bounds; a damage value other than 0/666 grows the box (positive) or shrinks it along its smallest extent (negative, y+160 when flag is set); otherwise the radius is the largest extent (box off the origin) or twice the largest coordinate. */
void InitBxv2(uint8_t *box, void *bounds, int32_t damage, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfBxVec;
    typedef struct { SfBxVec min, max; } SfBxBounds;
    typedef struct { int32_t x, y, z; } SfBxSize;
    typedef struct { int16_t x, y, z, pad; } SfBxSVec;
    SfBxBounds b;
    SfBxSize d;
    SfBxSVec *v = (SfBxSVec *)(box + 4);
    int32_t ext;
    uint8_t grow;
    int32_t r;
    int32_t t;

    b = *(SfBxBounds *)bounds;
    ext = 0;
    if (damage != 0 && damage != 666) {
        grow = damage > 0;
        if (!grow) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            damage = -damage;
            if (flag)
                b.max.y += 160;
            if (b.max.y == 166) {
                ext = d.y;
            } else {
                int32_t m;
                m = d.y;
                if (d.z < m)
                    m = d.z;
                t = d.x;
                if (m < t)
                    t = m;
                ext = t;
            }
        }
        if (grow || ext == d.x) {
            b.max.x += damage;
            b.min.x -= damage;
        }
        if (grow || ext == d.y) {
            b.max.y += damage;
            b.min.y -= damage;
        }
        if (grow || ext == d.z) {
            b.max.z += damage;
            b.min.z -= damage;
        }
    } else {
        if (b.max.x < 0 || b.max.y < 0 || b.max.z < 0 || b.min.x > 0 || b.min.y > 0 || b.min.z > 0) {
            d.x = b.max.x - b.min.x;
            d.y = b.max.y - b.min.y;
            d.z = b.max.z - b.min.z;
            {
                int32_t m;
                m = d.y;
                if (m < d.z)
                    m = d.z;
                t = d.x;
                if (t < m)
                    t = m;
                r = t;
            }
        } else {
            r = b.max.x;
            t = r; if (t < b.max.y) t = b.max.y; r = t;
            t = r; if (t < b.max.z) t = b.max.z; r = t;
            t = r; if (t < -b.min.x) t = -b.min.x; r = t;
            t = r; if (t < -b.min.y) t = -b.min.y; r = t;
            t = r; if (t < -b.min.z) t = -b.min.z; r = t;
            r *= 2;
        }
        v[0].pad = r;
    }
    *(int32_t *)box = 0;
    *(int32_t *)(box + 68) = 0;
    v[4].x = b.min.x;
    v[4].y = b.min.y;
    v[4].z = b.min.z;
    v[5].x = b.max.x;
    v[5].y = b.min.y;
    v[5].z = b.min.z;
    v[6].x = b.min.x;
    v[6].y = b.min.y;
    v[6].z = b.max.z;
    v[7].x = b.max.x;
    v[7].y = b.min.y;
    v[7].z = b.max.z;
    v[0].x = b.min.x;
    v[0].y = b.max.y;
    v[0].z = b.min.z;
    v[1].x = b.max.x;
    v[1].y = b.max.y;
    v[1].z = b.min.z;
    v[2].x = b.min.x;
    v[2].y = b.max.y;
    v[2].z = b.max.z;
    v[3].x = b.max.x;
    v[3].y = b.max.y;
    v[3].z = b.max.z;
}
