#include "sf/recovered.h"

SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    typedef struct {
        int x, y, z;
        unsigned char pad[4];
    } Vec;
    typedef struct {
        Vec start, dir;
    } Line;
    typedef struct Edge {
        Vec a, b, dir, normal;
        short id, dot;
        uint8_t pad[40];
        struct Edge *head, *next;
    } Edge;
    typedef struct {
        int pad[5], dotMin, dotMax, distMin, distMax;
        uint8_t other[36];
        int count;
        Edge *items[25];
        uint8_t valid;
        Edge result;
    } List;
    typedef struct {
        Line line;
        int dot, pad;
        Vec delta;
        int dist, padding;
        Line probe;
        uint8_t hit;
        uint8_t pad2[7];
        Vec size, a, b;
        int low, high;
    } Work;
    extern void iEdgeINT_IsIntersectXZLine2LineSegment(SfEdgeLine *, SfEdgeLine *, uint8_t *, int *, int *);
    extern int iFriendlySolveForYOn2dLine(int, int, int, int, int);
    Work w;
    int index = 0;
    Edge *best = 0;
    Edge *e;
    Edge *it;
    unsigned pass;
    int d, length;
    int score;
    int minimum;
    int lower;
#define L ((List *)edges)
#define POS (*(Vec *)(friendly + 1780))
#define DIR (*(Vec *)(friendly + 1796))
#define DROP()                                                                                               \
    {                                                                                                        \
        iFriendlySwap(&L->items[index], &L->items[L->count - 1], 4);                                         \
        --L->count;                                                                                          \
    }
#define HIT()                                                                                                \
    iEdgeINT_IsIntersectXZLine2LineSegment((SfEdgeLine *)&w.probe, (SfEdgeLine *)&w.line, &w.hit, 0, 0)
#define CLEAR(m)                                                                                             \
    if (edges->m != -1)                                                                                      \
    gobj->state->edge_modes &= ~(1u << edges->m)

    for (; index < L->count;) {
        e = L->items[index];
        d = DIR.x * e->normal.x + DIR.y * e->normal.y + DIR.z * e->normal.z;
        w.dot = d;
        score = d / 4096;
        minimum = L->dotMin;
        w.dot = score;
        if (w.dot < minimum || w.dot > L->dotMax) {
            DROP();
            continue;
        }
        e->dot = w.dot;
        w.line.start = e->a;
        w.line.dir = e->normal;
        w.delta.x = POS.x - w.line.start.x;
        w.delta.y = POS.y - w.line.start.y;
        w.delta.z = POS.z - w.line.start.z;
        length = EGSMathFIXMul(w.delta.x, w.line.dir.x) + EGSMathFIXMul(w.delta.y, w.line.dir.y) +
                 EGSMathFIXMul(w.delta.z, w.line.dir.z);
        lower = L->distMin;
        w.dist = length;
        if (w.dist < lower || w.dist > L->distMax) {
            DROP();
            continue;
        }
        index++;
    }
    for (pass = 0; !best && pass < 2; pass++) {
        for (index = 0; index < L->count; index++) {
            /* The comparison resets for each candidate, not once per pass. */
            int threshold = 0x7fffffff;
            e = L->items[index];
            w.line.start = e->a;
            w.line.dir = e->dir;
            if (!pass) {
                w.probe.start = POS;
                w.probe.dir = e->normal;
                HIT();
            } else {
                w.delta.x = e->normal.z;
                w.delta.y = 0;
                w.delta.z = -e->normal.x;
                w.delta.x = EGSMathFIXMul(w.delta.x, 40);
                w.delta.y = EGSMathFIXMul(w.delta.y, 40);
                w.delta.z = EGSMathFIXMul(w.delta.z, 40);
                w.probe.start.x = POS.x - w.delta.x;
                w.probe.start.y = POS.y - w.delta.y;
                w.probe.start.z = POS.z - w.delta.z;
                w.probe.dir = e->normal;
                HIT();
                if (!w.hit) {
                    w.probe.start.x = POS.x + w.delta.x;
                    w.probe.start.y = POS.y + w.delta.y;
                    w.probe.start.z = POS.z + w.delta.z;
                    HIT();
                }
            }
            if (w.hit && (!best || e->dot < threshold)) {
                best = e;
                threshold = e->dot;
            }
        }
    }
    CLEAR(mode_any);
    CLEAR(mode_b);
    CLEAR(mode_a);
    if (best) {
        w.size.x = abs(best->dir.x);
        w.size.y = abs(best->dir.y);
        w.size.z = abs(best->dir.z);
        it = best->head;
        w.low = 0x7fffffff;
        w.high = -0x7fffffff;
        for (; it; it = it->next) {
            int a, b;
            if (w.size.x > w.size.z) {
                a = it->a.x;
                b = it->b.x;
            } else {
                a = it->a.z;
                b = it->b.z;
            }
            if (a < w.low)
                w.low = a;
            if (b < w.low)
                w.low = b;
            if (a > w.high)
                w.high = a;
            if (b > w.high)
                w.high = b;
        }
#define SOLVE(u, v, t) iFriendlySolveForYOn2dLine(best->a.u, best->a.v, best->dir.u, best->dir.v, t)
        if (w.size.x > w.size.z) {
            if (best->dir.x < 0)
                iCollisionSwap(&w.low, &w.high, 4);
            w.a.x = w.low;
            w.a.y = SOLVE(x, y, w.low);
            w.a.z = SOLVE(x, z, w.low);
            w.b.x = w.high;
            w.b.y = SOLVE(x, y, w.high);
            w.b.z = SOLVE(x, z, w.high);
        } else {
            if (best->dir.z < 0)
                iCollisionSwap(&w.low, &w.high, 4);
            w.a.x = SOLVE(z, x, w.low);
            w.a.y = SOLVE(z, y, w.low);
            w.a.z = w.low;
            w.b.x = SOLVE(z, x, w.high);
            w.b.y = SOLVE(z, y, w.high);
            w.b.z = w.high;
        }
        /* The endpoint copies include a fourth word not written by the solves. */
        L->valid = 1;
        L->result = *best;
        L->result.a = w.a;
        L->result.b = w.b;
        L->result.dir.x = w.b.x - w.a.x;
        L->result.dir.y = w.b.y - w.a.y;
        L->result.dir.z = w.b.z - w.a.z;
        best = &L->result;
    } else
        L->valid = 0;
    return (SfHeEdge *)best;
#undef SOLVE
#undef CLEAR
#undef HIT
#undef DROP
#undef DIR
#undef POS
#undef L
}
