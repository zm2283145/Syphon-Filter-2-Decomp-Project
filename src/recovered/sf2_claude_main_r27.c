#include "sf/recovered.h"

/* Claude MAIN matcher round 27: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* CobjHandleHotBox: Hot-box point query (SF2 form: rotated boxes only). Stores the query's self object, clears *hit, rejects the box when the centre-to-point distance on any axis exceeds the sum of the half sizes or the larger of the two-axis half-size sums, skips a type-2 box that is the query's own object, moves the point into the box frame (ApplyMatrixLV with the box matrix plus its translation) and sets *hit when it lies inside [0, size] - with a 16-unit inner margin unless the node's +8 byte is set; flagged type-2 boxes post message 24. Fresh C from the disassembly with SF1 claude/sf1-match-main d8fe596 CobjHandleHotBox (UnfilteredSyphon cobj.c helpers) as the guide: the hot-box helpers are block macros; the unrotated flag is written through its address and is constant zero, so only its dead byte store remains (retail sb zero,144(sp)), and the inverse-matrix pointer is likewise written through its address (retail sw a0,148(sp) / reload after the call). */
int32_t CobjHandleHotBox(void *node_view, void *query_view, uint8_t *hit)
{
    typedef struct SfHhVec {
        int32_t vx, vy, vz, pad;
    } SfHhVec;
    typedef struct SfHhMtx {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } SfHhMtx;
    typedef struct SfHhBounds {
        SfHhVec min;
        SfHhVec max;
    } SfHhBounds;
    typedef struct SfHhRot {
        uint32_t flags;
        SfHhVec center;
        SfHhMtx mtx;
        SfHhVec size;
    } SfHhRot;
    typedef struct SfHhGobj {
        uint8_t pad00[2];
        int16_t id;
    } SfHhGobj;
    typedef struct SfHhNode {
        SfHhRot *rot;
        uint8_t type;
        uint8_t unk05;
        uint8_t flags;
        uint8_t unk07;
        uint8_t loose;
    } SfHhNode;
    typedef struct SfHhQuery {
        int32_t unk00;
        SfHhGobj *unk04;
        SfHhVec point;
        SfHhGobj *self;
    } SfHhQuery;
    extern void sfHhApply(SfHhMtx *m, SfHhVec *in, SfHhVec *out) __asm__("ApplyMatrixLV");
    extern void sfHhPost(int32_t msg, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
#define node ((SfHhNode *)node_view)
#define q ((SfHhQuery *)query_view)
#define CobjHotBoxIsUnrotated(nd, out) (*(out) = 0)
#define CobjHotBoxGetInvMatrix(nd, out) (*(out) = &(nd)->rot->mtx)
#define CobjHotBoxGetOrigin(nd, out)          \
    {                                         \
        (out)->vx = -(nd)->rot->mtx.t[0];     \
        (out)->vy = -(nd)->rot->mtx.t[1];     \
        (out)->vz = -(nd)->rot->mtx.t[2];     \
    }
    SfHhVec point;
    SfHhVec center;
    SfHhVec d;
    SfHhVec half;
    SfHhVec v;
    int32_t adx;
    int32_t ady;
    int32_t adz;
    int32_t sum;
    int32_t far;
    uint8_t type;

    q->unk04 = q->self;
    *hit = 0;
    type = node->type;
    point = q->point;
    center = node->rot->center;
    d.vx = center.vx - point.vx;
    adx = d.vx >= 0 ? d.vx : -d.vx;
    d.vy = center.vy - point.vy;
    ady = d.vy >= 0 ? d.vy : -d.vy;
    d.vz = center.vz - point.vz;
    adz = d.vz >= 0 ? d.vz : -d.vz;
    v = node->rot->size;
    half.vx = v.vx >> 1;
    half.vy = v.vy >> 1;
    half.vz = v.vz >> 1;
    sum = half.vx + half.vy + half.vz;
    if (sum < adx || sum < ady || sum < adz) {
        return 1;
    }
    if (ady < adx) {
        far = adz;
        if (far < adx) {
            far = adx;
        }
    } else {
        far = adz;
        if (far < ady) {
            far = ady;
        }
    }
    if (half.vx > half.vy) {
        if (half.vy < half.vz) {
            sum = half.vx + half.vz;
        } else {
            sum = half.vy + half.vx;
        }
    } else if (half.vx < half.vz) {
        sum = half.vy + half.vz;
    } else {
        sum = half.vy + half.vx;
    }
    if (sum < far) {
        return 1;
    }
    if (type == 2 && (SfHhGobj *)node->rot == q->self) {
        return 1;
    }
    {
        SfHhBounds box;
        uint8_t unrotated;
        SfHhMtx *m;

        CobjHotBoxIsUnrotated(node, &unrotated);
        if (!unrotated) {
            CobjHotBoxGetInvMatrix(node, &m);
            sfHhApply(m, &point, &point);
            point.vx += m->t[0];
            point.vy += m->t[1];
            point.vz += m->t[2];
        } else {
            CobjHotBoxGetOrigin(node, &v);
            point.vx -= v.vx;
            point.vy -= v.vy;
            point.vz -= v.vz;
        }
        box.min.vx = 0;
        box.min.vy = 0;
        box.min.vz = 0;
        box.max = node->rot->size;
        if (point.vx >= box.min.vx && point.vx <= box.max.vx && point.vy >= box.min.vy && point.vy <= box.max.vy &&
            point.vz >= box.min.vz && point.vz <= box.max.vz) {
            if (node->loose || (point.vx >= box.min.vx + 16 && point.vx <= box.max.vx - 16 && point.vy >= box.min.vy + 16 &&
                                point.vy <= box.max.vy - 16 && point.vz >= box.min.vz + 16 && point.vz <= box.max.vz - 16)) {
                *hit = 1;
                if (type == 2 && (node->flags & 2)) {
                    sfHhPost(24, 1, q->self->id, ((SfHhGobj *)node->rot)->id, 0, 0, 0, 0);
                }
            }
        }
    }
    return 1;
#undef node
#undef q
#undef CobjHotBoxIsUnrotated
#undef CobjHotBoxGetInvMatrix
#undef CobjHotBoxGetOrigin
}

/* iCollisionAddFaceToList: Appends a collision face to the face list (at most 18): unless the face's object (10-bit id field of the anim-face +18 halfword, minus 1) is a type-43 object whose gobj type is excluded (tagged type bit 3 with kind 1, kind 8, or type bit 10), copies the anim face with iCollisionCopy_tEGSAnimFace_To_tEGSFace, sets the face constants 6195/2162, the owning gobj (only when its +12 record exists and its +352 word is 0 - retail tests the record pointer before the gobj null test), the distance (+60), the anim face, the optional offset vector (src +116 when src +56 bit 5) and the three flag bits at +164 (bit 0 = src +56 bit 5; bit 1 = free face: no object or a nonzero first word, anim-face bit 15 clear and the referenced word zero; bit 2 = anim-face bit 15), then counts it. Fresh C from the disassembly. Keys: the id field is extracted with explicit shifts of the +18 halfword (retail lhu; sll 18; srl 22), the object index is re-read into its own variable before the gGobjArray lookup, the bit-1 value is assigned straight from the && chain (gcc evaluates the destination face first, as retail loads it before the tests), and the type tests are one || chain so the tag and mask constant are shared. */
int32_t iCollisionAddFaceToList(uint8_t **faces, int32_t *count, uint8_t *src, uint8_t *gobj)
{
    #define V 1
    #if 1
    static inline int32_t sfAfBit(void *ptr, int32_t idx) { uint32_t *bits = (uint32_t *)ptr; uint32_t tag = (uint32_t)bits & 3; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } { int32_t word = idx >> 5; uint32_t mask = 1 << (idx & 0x1f); return (bits[word] & mask) != 0; } }
    #else
    #define sfAfBit(ptr, idx) ({ uint32_t *bits_ = (uint32_t *)(ptr); int32_t index_ = (idx); int32_t word_; uint32_t mask_; uint32_t tag_ = (uint32_t)bits_ & 3; if (tag_) { index_ += tag_ << 3; bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); } word_ = index_ >> 5; mask_ = 1 << (index_ & 0x1f); (bits_[word_] & mask_) != 0; })
    #endif
    typedef struct SfAfVec { int32_t v[4]; } SfAfVec;
    typedef struct SfAfInfo {
        int32_t word0;
        uint8_t *ref;
        uint8_t pad08[10];
        uint16_t f;
        int32_t kind;
    } SfAfInfo;
    typedef struct SfAfFace {
        uint8_t pad00[124];
        int32_t a;
        int32_t b;
        uint8_t pad84[4];
        uint8_t *gobj;
        int32_t dist;
        SfAfInfo *info;
        int32_t off[4];
        uint32_t b0 : 1;
        uint32_t b1 : 1;
        uint32_t b2 : 1;
    } SfAfFace;
    extern void iCollisionCopy_tEGSAnimFace_To_tEGSFace(SfAfInfo *info, SfAfFace *face, int32_t flag);
#define FACE ((SfAfFace *)faces[*count])
    typedef struct SfAfF { uint16_t lo : 4; uint16_t id : 10; uint16_t hi : 2; } SfAfF;
#if V == 1
#define FID(i) (((uint32_t)(i)->f << 18) >> 22)
#elif V == 2
#define FID(i) ((uint32_t)((i)->f << 18) >> 22)
#else
#define FID(i) (((SfAfF *)&(i)->f)->id)
#endif
    SfAfInfo *info = *(SfAfInfo **)(src + 36);
    int32_t id = FID(info) - 1;
    uint8_t *type;
    uint8_t *g;
    int32_t k;

    if (id >= 0 && (gameObjectsInfo + id * 76)[42] == 43) {
        type = *(uint8_t **)(gobj + 16);
        if ((sfAfBit(type, 3) && type[12] == 1) || type[12] == 8 || sfAfBit(type, 10))
            return 0;
    }
    if (*count < 18) {
    iCollisionCopy_tEGSAnimFace_To_tEGSFace(info, FACE, (*(uint32_t *)(src + 56) >> 4) & 1);
    FACE->a = 6195;
    FACE->b = 2162;
    FACE->gobj = 0;
    k = FID(info) - 1;
    if (k >= 0) {
        g = ((uint8_t **)gGobjArray)[k];
        if (*(uint8_t **)(g + 12) && (g == 0 || *(int32_t *)(*(uint8_t **)(g + 12) + 352) == 0))
            FACE->gobj = g;
    }
    FACE->dist = *(int32_t *)(src + 60);
    FACE->info = info;
    if (*(uint32_t *)(src + 56) & 0x20) {
        *(SfAfVec *)FACE->off = *(SfAfVec *)(src + 116);
    } else {
        FACE->off[0] = 0;
        FACE->off[1] = 0;
        FACE->off[2] = 0;
    }
    FACE->b0 = (*(uint32_t *)(src + 56) >> 5) & 1;
    FACE->b1 = (id < 0 || info->word0 != 0) && !sfAfBit(&((uint8_t *)info)[18], 15) &&
               *(int32_t *)(info->ref - (info->kind == 4 ? 4 : 15)) == 0;
    FACE->b2 = sfAfBit(&((uint8_t *)info)[18], 15);
    (*count)++;
    return 1;
    }
    return 0;
#undef FACE
}
