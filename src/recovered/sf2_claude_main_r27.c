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
