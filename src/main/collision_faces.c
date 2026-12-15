#include "sf/recovered.h"

/* iCollisionSetUpBox: SYPHON.MAP name by position (between ScriptReset and iCollisionAugmentBox, same 324-byte size as
 * the SF2 prototype). Builds the swept box of a moving sphere: the position grown by the radius, the movement (in
 * 1/4096 units, padded) added on the side it points to, the Y extent given directly. */
void iCollisionSetUpBox(int32_t *pos, int32_t radius, int32_t y_min, int32_t y_max, int32_t *move, int32_t pad_xz,
                        int32_t pad_y, int32_t *box)
{
#define NEG_PART(v) ((v) & ((v) >> 31))
#define POS_PART(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
    box[0] = pos[0] + (NEG_PART(move[0]) - pad_xz) / 4096 - radius;
    box[1] = y_min + (NEG_PART(move[1]) - pad_y) / 4096;
    box[2] = pos[2] + (NEG_PART(move[2]) - pad_xz) / 4096 - radius;
    box[4] = pos[0] + (POS_PART(move[0]) + pad_xz) / 4096 + radius;
    box[5] = y_max + (POS_PART(move[1]) + pad_y) / 4096;
    box[6] = pos[2] + (POS_PART(move[2]) + pad_xz) / 4096 + radius;
#undef NEG_PART
#undef POS_PART
}

/* Preserve branchless masks, reload order, and retail register lifetimes. */
void iCollisionAugmentBox(const int32_t *delta, uint32_t *box)
{
    register int32_t amount __asm__("$3") = delta[0];
    register int32_t upper __asm__("$6");
    register uint32_t current __asm__("$3");
    register int32_t sign __asm__("$6");
    register int32_t last __asm__("$4");
    uint32_t lower_current;
    uint32_t positive;
    amount &= amount >> 31;
    box[0] += (uint32_t)amount;
    amount = delta[1];
    amount &= amount >> 31;
    box[1] += (uint32_t)amount;
    amount = delta[2];
    lower_current = box[2];
    sign = amount >> 31;
    __asm__("" : "=r"(amount) : "0"(amount), "r"(sign), "r"(lower_current));
    amount &= sign;
    box[2] = lower_current + (uint32_t)amount;
    upper = delta[0];
    current = box[4];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[4] = current;
    upper = delta[1];
    current = box[5];
    positive = (uint32_t)(upper > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(upper));
    upper &= 0u - positive;
    current += (uint32_t)upper;
    box[5] = current;
    last = delta[2];
    current = box[6];
    positive = (uint32_t)(last > 0);
    __asm__("" : "=r"(positive) : "0"(positive), "r"(current), "r"(last));
    last &= 0u - positive;
    current += (uint32_t)last;
    box[6] = current;
}

/* Adapted from the SF3 project's MIT-licensed matching C, then rebuilt
 * independently against the SF2 NTSC-U retail executable. */
void iFaceCollisionClearOutTempProximityBits(uint8_t *face)
{
    if (face == 0)
        return;
    do {
        uint32_t mask = 0xfffffff1u;
        uint16_t *flags = (uint16_t *)(face + 0x1a);
        *flags = (uint16_t)(*flags & mask);
        face = (uint8_t *)(uintptr_t)*(SfAddress *)(face + 4);
    } while (face != 0);
}

/* iCollisionCalculateRelocation (SYPHON.MAP; EGSMathFIXMul, EGSMathFIXDiv). Works out how far a colliding object
 * must be pushed out of a face: when the penetration distance (+0x34) reaches the limit (+0x40) the push (+0x54)
 * is the face normal (negated for back faces, flag 0x10) scaled by the overlap, the slide (+0x64) the part up to
 * the limit and the rest (+0x74) their difference; otherwise the position (+0x14) is pulled back by the ratio.
 * Bit 5 of the flags marks a near contact. Field names are authored. The scale is an addressable local and the
 * scaled vector is written through a pointer (retail lets the next load pass those stores). */
void iCollisionCalculateRelocation(uint8_t *data)
{
    typedef struct { int32_t vx, vy, vz, pad; } RelocVector;
    typedef struct {
        uint8_t pad_00[0x10];
        int32_t depth_10;
        int32_t position[3];
        uint8_t pad_20[4];
        uint8_t *face_24;
        uint8_t pad_28[0xC];
        int32_t distance_34;
        uint32_t flags_38;
        int32_t limit_3c;
        int32_t reach_40;
        uint8_t pad_44[0x10];
        RelocVector push_54;
        RelocVector slide_64;
        int32_t rest_74[3];
    } RelocData;
    RelocData *reloc = (RelocData *)data;
    int32_t direction[3];
    int32_t scaled[3];
    int32_t scale;
    int32_t reach, limit, depth, amount;
    int16_t *normal;

    depth = reloc->depth_10 << 12;
    reach = reloc->reach_40;
    normal = *(int16_t **)(reloc->face_24 + 8);
    limit = reloc->limit_3c;
    if (reloc->distance_34 >= reach) {
        if (!(reloc->flags_38 & 0x10)) {
            direction[0] = normal[0];
            direction[1] = normal[1];
            direction[2] = normal[2];
        } else {
            direction[0] = -normal[0];
            direction[1] = -normal[1];
            direction[2] = -normal[2];
        }
        amount = reach - limit + depth;
        reloc->push_54.vx = EGSMathFIXMul(direction[0], amount);
        reloc->push_54.vy = EGSMathFIXMul(direction[1], amount);
        reloc->push_54.vz = EGSMathFIXMul(direction[2], amount);
        if (amount <= 0) {
            reloc->slide_64 = reloc->push_54;
        } else {
            reloc->slide_64.vx = EGSMathFIXMul(direction[0], reach);
            reloc->slide_64.vy = EGSMathFIXMul(direction[1], reach);
            reloc->slide_64.vz = EGSMathFIXMul(direction[2], reach);
        }
        reloc->rest_74[0] = reloc->push_54.vx - reloc->slide_64.vx;
        reloc->rest_74[1] = reloc->push_54.vy - reloc->slide_64.vy;
        reloc->rest_74[2] = reloc->push_54.vz - reloc->slide_64.vz;
    } else {
        {
            int32_t *scale_p = &scale;
            *scale_p = EGSMathFIXDiv(limit - depth, reach);
        }
        {
            int32_t *out = scaled;
            out[0] = EGSMathFIXMul(reloc->position[0], scale);
            out[1] = EGSMathFIXMul(reloc->position[1], scale);
            out[2] = EGSMathFIXMul(reloc->position[2], scale);
        }
        reloc->push_54.vx = scaled[0] - reloc->position[0];
        reloc->push_54.vy = scaled[1] - reloc->position[1];
        reloc->push_54.vz = scaled[2] - reloc->position[2];
        reloc->slide_64 = reloc->push_54;
        reloc->rest_74[0] = 0;
        reloc->rest_74[1] = 0;
        reloc->rest_74[2] = 0;
    }
    ((struct { uint32_t low : 5; uint32_t near : 1; uint32_t high : 26; } *)&reloc->flags_38)->near = limit - reach - depth < 0x4CC1;
}

int32_t iCollisionINTVectorModulus(int32_t *vector)
{
    extern int32_t SquareRoot0(int32_t value);
    return SquareRoot0(vector[0] * vector[0] + vector[1] * vector[1] + vector[2] * vector[2]);
}

/* iCollisionIsIntersectPoint2CoplanarFace (SYPHON.MAP name; SF2 prototype, same callees iCollisionINTVectorModulus,
 * Lzc and OuterProduct0). Tests whether a sphere (centre given relative to the face's first vertex, in 20.12 fixed
 * point; radius in 20.12) that lies in the face's plane touches the face: for each edge the inward edge normal
 * (edge x face normal, edge pre-scaled to 12 significant bits) rejects centres farther outside than the radius, and
 * centres beyond an edge's end points are checked against the distance to that vertex. Returns 1 when the sphere
 * reaches the face, else 0. Local names are authored. Ported unchanged from SF3 main-b. */
int32_t iCollisionIsIntersectPoint2CoplanarFace(int32_t *point, void *face_, int32_t radius)
{
    typedef struct SfCfVec { int32_t x, y, z, pad; } SfCfVec;

    typedef struct SfCfVertex { int16_t x, y, z; } SfCfVertex;

    typedef struct SfCfFace {
        uint8_t pad_00[12];
        int16_t nx, ny, nz;
        uint8_t pad_12[2];
        int32_t count_14;
        SfCfVertex *verts_18[4];
    } SfCfFace;
    SfCfFace *face = (SfCfFace *)face_;

    extern int32_t iCollisionINTVectorModulus(SfCfVec *vector);

    extern int32_t Lzc(int32_t value);

    extern void OuterProduct0(SfCfVec *a, SfCfVec *b, SfCfVec *out);
    SfCfVec normal;
    SfCfVec p;
    SfCfVec edge;
    SfCfVec scaled;
    SfCfVec cross;
    SfCfVec d;
    int32_t dot[2];
    SfCfVec f;
    int32_t count;
    int32_t last;
    SfCfVertex **verts;
    int32_t r;
    int32_t i;
    int32_t next;
    int32_t len;
    int32_t shift;
    int32_t bits;
    int32_t lenScaled;

    count = face->count_14;
    verts = face->verts_18;
    last = count - 1;
    r = radius / 4096;
    p.x = point[0] / 4096;
    p.y = point[1] / 4096;
    p.z = point[2] / 4096;
    p.x = face->verts_18[0]->x + p.x;
    p.y = face->verts_18[0]->y + p.y;
    p.z = face->verts_18[0]->z + p.z;
    normal.x = face->nx;
    normal.y = face->ny;
    normal.z = face->nz;
    for (i = 0; i < count; i++) {
        next = 0;
        if (i != last)
            next = i + 1;
        edge.x = verts[next]->x - verts[i]->x;
        edge.y = verts[next]->y - verts[i]->y;
        edge.z = verts[next]->z - verts[i]->z;
        len = iCollisionINTVectorModulus(&edge);
        bits = 31 - Lzc(len);
        shift = 12 - bits;
        if (shift >= 0) {
            lenScaled = len << shift;
            scaled.x = edge.x << shift;
            scaled.y = edge.y << shift;
            scaled.z = edge.z << shift;
        } else {
            lenScaled = len >> shift;
            scaled.x = edge.x >> shift;
            scaled.y = edge.y >> shift;
            scaled.z = edge.z >> shift;
        }
        OuterProduct0(&scaled, &normal, &cross);
        cross.x /= 4096;
        cross.y /= 4096;
        cross.z /= 4096;
        d.x = p.x - verts[i]->x;
        d.y = p.y - verts[i]->y;
        d.z = p.z - verts[i]->z;
        dot[0] = d.x * cross.x + d.y * cross.y + d.z * cross.z;
        if (dot[0] > 0) {
            int32_t m;

            if (r * lenScaled < dot[0])
                return 0;
            dot[1] = d.x * edge.x + d.y * edge.y + d.z * edge.z;
            if (dot[1] < 0) {
                m = iCollisionINTVectorModulus(&d);
            } else {
                if (!(len * len < dot[1]))
                    continue;
                f.x = p.x - verts[next]->x;
                f.y = p.y - verts[next]->y;
                f.z = p.z - verts[next]->z;
                m = iCollisionINTVectorModulus(&f);
            }
            if (r < m)
                return 0;
        }
    }
    return 1;
}

/* ===== iFaceCollisionFirstPass_Camera (SF2 0x800B46BC) ===== */
/* SF3 MAIN 0x800B78EC (1320 bytes). iFaceCollisionFirstPass_Camera: SF2 prototype SYPHON.MAP name
 * (SF2 0x800AF2C0, same 0x528 size, just before GameCameraCollide as in the SF3 layout). Walks the face list,
 * flagging tris and quads whose vertices touch the camera box. The two in-box tests are nested auto inline
 * helpers (SF1 technique), which reproduce retail's inlining. Fresh C from the SF3 disassembly; Ported to SF2; rebuilds byte-exact against SF2 retail. */
typedef struct { int32_t x, y, z, pad; } SfCmBoxVec; typedef struct { SfCmBoxVec min, max; } SfCmBox; typedef struct { int16_t vx, vy, vz, pad; } SfCmFaceVert; typedef struct SfCmFace { uint8_t pad0[4]; struct SfCmFace *next; uint8_t pad8[0x12]; uint16_t flags; int32_t type; SfCmFaceVert *v[4]; } SfCmFace; void iFaceCollisionFirstPass_Camera(SfCmBox *src, SfCmFace *list)
{
    SfCmFace *face;
    SfCmBox box;
    SfCmFaceVert *v[4];
    SfCmBox *b;

    auto inline int16_t iTriInBox(SfCmBox *b, SfCmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz)
            return 0;
        return 1;
    }
    auto inline int16_t iQuadInBox(SfCmBox *b, SfCmFaceVert **p)
    {
        if (p[0]->vy < b->min.y && p[1]->vy < b->min.y && p[2]->vy < b->min.y && p[3]->vy < b->min.y)
            return 0;
        if (b->max.y < p[0]->vy && b->max.y < p[1]->vy && b->max.y < p[2]->vy && b->max.y < p[3]->vy)
            return 0;
        if (p[0]->vx < b->min.x && p[1]->vx < b->min.x && p[2]->vx < b->min.x && p[3]->vx < b->min.x)
            return 0;
        if (b->max.x < p[0]->vx && b->max.x < p[1]->vx && b->max.x < p[2]->vx && b->max.x < p[3]->vx)
            return 0;
        if (p[0]->vz < b->min.z && p[1]->vz < b->min.z && p[2]->vz < b->min.z && p[3]->vz < b->min.z)
            return 0;
        if (b->max.z < p[0]->vz && b->max.z < p[1]->vz && b->max.z < p[2]->vz && b->max.z < p[3]->vz)
            return 0;
        return 1;
    }

    box = *src;
    for (face = list; face != ((void *)0); face = face->next) {
        uint16_t *flags;
        uint8_t hit;

        b = &box;
        v[0] = face->v[0];
        v[1] = face->v[1];
        v[2] = face->v[2];
        flags = &face->flags;
        if (face->type == 3) {
            hit = iTriInBox(b, v);
        } else if (face->type == 4) {
            v[3] = face->v[3];
            hit = iQuadInBox(b, v);
        } else {
            hit = 0;
        }
        if (hit)
            *flags |= 2;
    }
}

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

/* ===== iCollisionGetIntersectSphere2FacePlane (SF2 0x800B5728) ===== */
/* iCollisionGetIntersectSphere2FacePlane: SYPHON.MAP name. Intersects a moving sphere with a collision
 * face's plane, flips the facing when the sphere is behind a two-sided face, and records the contact point.
 * Port of the matched SF3 routine (SF3 src/recovered/i_collision_get_intersect_sphere2_face_plane.c)
 * re-targeted to SF2. */
void iCollisionGetIntersectSphere2FacePlane(uint8_t *data)
{
#define TOGGLE4(f) ((f) = ((f) & ~0x10) | ((((f) >> 4) & 1) ^ 1) << 4)
    typedef struct { int32_t vx, vy, vz, pad; } V;
    typedef struct {
        int32_t point[3];
        uint8_t pad_0c[4];
        int32_t radius_10;
        int32_t position[3];
        uint8_t pad_20[4];
        uint8_t *face_24;
        int32_t above_28;
        int32_t below_2c;
        uint8_t pad_30[8];
        uint32_t flags_38;
        int32_t dist_3c;
        int32_t center_40;
        int32_t out_44[3];
    } Info;
    Info *info = (Info *)data;
    V n, c, rel, tmp, sum;
    int32_t d0, d1;
    int32_t *pd0 = &d0, *pd1 = &d1;
    int32_t r, i, t;
    uint32_t flags;

    info->flags_38 &= ~8;
    info->flags_38 &= ~0x10;
    n.vx = (*(int16_t **)(info->face_24 + 8))[0];
    n.vy = (*(int16_t **)(info->face_24 + 8))[1];
    n.vz = (*(int16_t **)(info->face_24 + 8))[2];
    c.vx = info->position[0] / 4096;
    c.vy = info->position[1] / 4096;
    c.vz = info->position[2] / 4096;
    rel.vx = info->point[0] - (*(int16_t **)(info->face_24 + 0x18))[0];
    rel.vy = info->point[1] - (*(int16_t **)(info->face_24 + 0x18))[1];
    rel.vz = info->point[2] - (*(int16_t **)(info->face_24 + 0x18))[2];
    d0 = -(c.vx * n.vx + c.vy * n.vy + c.vz * n.vz);
    d1 = rel.vx * n.vx + rel.vy * n.vy + rel.vz * n.vz;
    rel.vx <<= 12;
    rel.vy <<= 12;
    rel.vz <<= 12;
    r = *(int32_t *)(data + 0x10) << 12;
    flags = info->flags_38;
    if (!(flags & 1)) {
        if ((flags & 2) || d0 >= 0) {
            if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c)
                info->flags_38 = flags | 8;
        }
    } else {
        if (d1 < 0) {
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
        for (i = 0; i < 2; i++) {
            flags = info->flags_38;
            if ((flags & 2) || d0 >= 0) {
                if (d1 - d0 - r <= info->above_28 && d1 >= -info->below_2c) {
                    info->flags_38 = flags | 8;
                    break;
                }
            }
            d0 = -d0;
            d1 = -d1;
            ((struct { uint32_t lo : 4; uint32_t b4 : 1; uint32_t hi : 27; } *)&info->flags_38)->b4 ^= 1;
        }
    }
    if (info->flags_38 & 8) {
        info->dist_3c = d1;
        info->center_40 = d0;
        if (d0 == 0 || (info->flags_38 & 4)) {
            tmp.vx = EGSMathFIXMul(n.vx, d0 - d1);
            tmp.vy = EGSMathFIXMul(n.vy, d0 - d1);
            tmp.vz = EGSMathFIXMul(n.vz, d0 - d1);
            sum.vx = info->position[0] + tmp.vx;
            sum.vy = info->position[1] + tmp.vy;
            sum.vz = info->position[2] + tmp.vz;
        } else {
            V a, b;

            a.vx = EGSMathFIXMul(n.vx, -r);
            a.vy = EGSMathFIXMul(n.vy, -r);
            a.vz = EGSMathFIXMul(n.vz, -r);
            {
                int32_t *scale_p = &t;
                *scale_p = EGSMathFIXDiv(d1 - r, d0);
            }
            {
                int32_t *out = &b.vx;
                out[0] = EGSMathFIXMul(info->position[0], t);
                out[1] = EGSMathFIXMul(info->position[1], t);
                out[2] = EGSMathFIXMul(info->position[2], t);
            }
            sum.vx = a.vx + b.vx;
            sum.vy = a.vy + b.vy;
            sum.vz = a.vz + b.vz;
        }
        info->out_44[0] = rel.vx + sum.vx;
        info->out_44[1] = rel.vy + sum.vy;
        info->out_44[2] = rel.vz + sum.vz;
    }
}
#undef TOGGLE4

void iCollisionGetIntersectSphere2Face(uint8_t *info)
{
    extern void iCollisionGetIntersectSphere2FacePlane(uint8_t *info);
    extern int32_t iCollisionIsIntersectPoint2CoplanarFace(uint8_t *point, SfAddress face, SfAddress normal);
    extern void iCollisionCalculateRelocation(uint8_t *info);
    uint32_t flags;
    iCollisionGetIntersectSphere2FacePlane(info);
    if (*(uint32_t *)(info + 0x38) & 8) {
        flags = (*(uint32_t *)(info + 0x38) & ~8) | ((iCollisionIsIntersectPoint2CoplanarFace(info + 0x44, *(SfAddress *)(info + 0x24), *(SfAddress *)(info + 0x30)) & 1) << 3);
        *(uint32_t *)(info + 0x38) = flags;
        if (flags & 8) {
            iCollisionCalculateRelocation(info);
        }
    }
}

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

/* SF2 retail MAIN 0x800B6A58 (1200 bytes). Builds one 512x512 floor
 * collision quad under a valid object. The SF3 counterpart has the same
 * instruction shape; SF2 addresses and the full retail body were verified.
 * Record views describe only the fields accessed here. */
void *sf_func_800B6A58(void *arg0)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { int32_t vx, vy, vz; } OFS;
    typedef struct { int16_t vx, vy, vz, pad; } SVECTOR;
    typedef struct {
        int32_t f08;
        uint8_t *flag;
        SVECTOR *normal;
        SVECTOR n;
        int32_t count;
        SVECTOR *v[4];
    } Poly;
    typedef struct Face {
        struct Face *prev;
        struct Face *next;
        Poly p;
    } Face;
    typedef struct { uint8_t pad[0xF8]; int32_t y; } Floor;
    typedef struct { VECTOR pos; uint8_t pad10[0x14]; int32_t f24; uint8_t pad28[0x12C]; uint32_t f154; Floor *floor; } Obj;
    typedef struct { uint8_t pad[0x28]; void *f28; } Ent;
    typedef struct { uint8_t pad[8]; Ent *ent; Obj *obj; uint32_t *gobj; } Arg;
    extern Face D_8013C158[];
    extern SVECTOR D_8013C188[][4];
    extern uint8_t D_8011FA20[1];
    Arg *arg = (Arg *)arg0;

    auto inline uint32_t testBit(uint32_t *bits, int32_t bit);
    inline uint32_t testBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            return bits[word] & mask;
        }
    }
    auto inline void setBit(uint32_t *bits, int32_t bit);
    inline void setBit(uint32_t *bits, int32_t bit)
    {
        if ((uint32_t)bits & 3) {
            bit += ((uint32_t)bits & 3) * 8;
            bits = (uint32_t *)((uint32_t)bits & ~3);
        }
        {
            int32_t word = bit >> 5;
            uint32_t mask = 1 << (bit & 31);
            bits[word] |= mask;
        }
    }
    auto inline int32_t usable(Arg *arg);
    inline int32_t usable(Arg *arg)
    {
        int32_t ok;
        Obj *obj;
        ok = 0;
        if (((uint8_t *)arg->gobj)[12] == 4 || (testBit(arg->gobj, 0x17) && !testBit(arg->gobj, 0x10))) {
            obj = arg->obj;
            if ((obj->f154 & 0x80) && obj->f24 < 0x522D) return ok;
            if (testBit(arg->gobj, 1) && ((uint8_t *)arg->gobj)[12] != 6 && arg != 0 && obj != 0 && obj->floor != 0) ok = 1;
        }
        return ok;
    }
    VECTOR pos;
    OFS off;
    int32_t i, j;

    if (!usable(arg)) return arg->ent->f28;
    for (i = 0; i < 1; i++) {
        D_8013C158[i].p.f08 = 0;
        D_8013C158[i].p.count = 4;
        for (j = 0; j < 4; j++) D_8013C158[i].p.v[j] = &D_8013C188[i][j];
        D_8013C158[i].p.normal = &D_8013C158[i].p.n;
        D_8013C158[i].p.flag = &D_8011FA20[i];
        D_8013C158[i].p.normal->pad = 0;
        *D_8013C158[i].p.flag = 0;
        setBit((uint32_t *)&D_8013C158[i].p.n.pad, 15);
        D_8013C158[i].prev = (i - 1 >= 0) ? &D_8013C158[i - 1] : 0;
        D_8013C158[i].next = (i + 1 < 1) ? &D_8013C158[i + 1] : 0;
    }
    pos = arg->obj->pos;
    pos.vy = arg->obj->floor->y;
    off.vx = -0x100; off.vy = 0; off.vz = -0x100;
    D_8013C158[0].p.v[0]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[0]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[0]->vz = pos.vz + off.vz;
    off.vx = -0x100; off.vy = 0; off.vz = 0x100;
    D_8013C158[0].p.v[1]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[1]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[1]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = 0x100;
    D_8013C158[0].p.v[2]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[2]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[2]->vz = pos.vz + off.vz;
    off.vx = 0x100; off.vy = 0; off.vz = -0x100;
    D_8013C158[0].p.v[3]->vx = pos.vx + off.vx;
    D_8013C158[0].p.v[3]->vy = pos.vy + off.vy;
    D_8013C158[0].p.v[3]->vz = pos.vz + off.vz;
    D_8013C158[0].p.normal->vx = 0;
    D_8013C158[0].p.normal->vy = 0x1000;
    D_8013C158[0].p.normal->vz = 0;
    return D_8013C158;
}
