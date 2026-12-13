#include "sf/recovered.h"

int32_t iMovementGobjShouldExitCrawl(uint8_t *gobj, uint8_t *movement)
{
    typedef struct {
        int32_t x, y, z, pad;
    } Point;
    typedef struct {
        int32_t count;
        Point points[5];
    } Face;
    typedef struct {
        uint8_t pad_00[4];
        uint8_t *next;
        uint8_t pad_08[14];
        int16_t normalY;
        uint8_t pad_18[4];
        int32_t count;
        const int16_t *volatile points[4];
    } FaceNode;
    extern uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongY(void *, void *, void *);
    struct {
        Point origin;
        Face face;
        int32_t gap, height, tail[5];
    } scratch;
    register const uint8_t *object __asm__("$7") = gobj;
    register uintptr_t flags __asm__("$5");
    register uint32_t tag __asm__("$2");
    register int32_t bit __asm__("$4");
    register int32_t flagWord __asm__("$2");
    register uint32_t mask __asm__("$3");
    register FaceNode *node __asm__("$16");
    register Point *vertices __asm__("$17");
#define READ_PTR(ptr, off) (*(uint8_t **)((ptr) + (off)))
    (void)movement;
    __asm__ ("" : "=r"(object) : "0"(object));
    flags = *(uintptr_t *)(object + 16);
    tag = flags & 3;
    bit = 36;
    if (tag) {
        __asm__ ("" : "=r"(tag) : "0"(tag));
        bit = tag * 8 + 36;
        flags &= ~3u;
    }
    flagWord = bit >> 5;
    bit &= 31;
    __asm__ ("" : "=r"(flagWord), "=r"(bit) : "0"(flagWord), "1"(bit));
    mask = 1;
    __asm__ ("" : "=r"(mask) : "0"(mask));
    if (!(((const uint32_t *)flags)[flagWord] & (mask << bit)))
        return 0;
    scratch.origin = *(Point *)READ_PTR(object, 12);
    __asm__ ("" : : : "memory");
    node = (FaceNode *)READ_PTR(READ_PTR(object, 8), 40);
    if (node) {
        vertices = scratch.face.points;
        do {
            register int32_t normalY __asm__("$14") = node->normalY;
            register int32_t count __asm__("$6");
            register const int16_t *volatile *points __asm__("$7");
            register uint32_t accepted __asm__("$3") = 0;
            register uint32_t ok __asm__("$2");
            int32_t originY;
            int16_t firstY;
            int32_t firstBelow;
            if ((uint32_t)(normalY + 2047) < 4095)
                goto next_face;
            firstY = node->points[0][1];
            originY = scratch.origin.y;
            count = node->count;
            firstBelow = firstY < originY;
            __asm__ ("" : "=r"(firstBelow), "=r"(accepted) : "0"(firstBelow), "1"(accepted) : "$7");
            points = node->points;
            if (!firstBelow || node->points[1][1] >= originY || node->points[2][1] >= originY)
                goto accept_face;
            if (count != 4) {
                ok = (uint8_t)accepted;
                goto test_face;
            }
            {
                register int32_t fourthY __asm__("$2") = node->points[3][1];
                __asm__ ("" : "=r"(fourthY) : "0"(fourthY));
                if (fourthY < originY) {
                    ok = (uint8_t)accepted;
                    goto test_face;
                }
            }
accept_face:
            accepted = 1;
            __asm__ ("" : "=r"(accepted) : "0"(accepted));
            ok = (uint8_t)accepted;
test_face:
            __asm__ ("" : "=r"(ok) : "0"(ok));
            if (!ok)
                goto next_face;
            scratch.face.count = count;
            __asm__ ("" : : : "memory");
            {
                register int32_t i __asm__("$5") = 0;
                register const int16_t *volatile *src __asm__("$4");
                register Point *vertex __asm__("$3");
                if (count <= 0)
                    goto polygon;
                __asm__ ("" : "=r"(i) : "0"(i));
                src = points;
                vertex = vertices;
                do {
                    __asm__ ("" : "=r"(vertex), "=r"(src) : "0"(vertex), "1"(src));
                    vertex->x = (*src)[0];
                    vertex->y = (*src)[1];
                    vertex->z = (*src)[2];
                    ++src;
                    ++vertex;
                } while (++i < count);
            }
polygon:
            {
                register int32_t i __asm__("$9") = 0;
                register Point *origin __asm__("$12") = &scratch.origin;
                register int32_t n __asm__("$11") = scratch.face.count;
                register Point *first __asm__("$13") = scratch.face.points;
                register Point *vertex __asm__("$10");
                register int32_t tolerance __asm__("$15");
                __asm__ ("" : "=r"(i), "=r"(origin), "=r"(n), "=r"(first)
                            : "0"(i), "1"(origin), "2"(n), "3"(first) : "$15");
                tolerance = 20;
                if (n <= 0)
                    goto inside;
                __asm__ ("" : "=r"(tolerance) : "0"(tolerance));
                vertex = first;
                do {
                    register int32_t near __asm__("$4");
                    register Point *next __asm__("$4");
                    register int32_t x __asm__("$5");
                    register int32_t z __asm__("$6");
                    register int32_t dz __asm__("$7"), dx __asm__("$3"), side __asm__("$2");
                    register int32_t sideX __asm__("$8"), sideZ __asm__("$25");
                    register int32_t nextAxis __asm__("$3"), pointAxis __asm__("$2");
                    __asm__ ("" : "=r"(i) : "0"(i));
                    near = i + 1;
                    if (near == n) {
                        near = 0;
                        __asm__ ("" : "=r"(near) : "0"(near));
                    }
                    next = (Point *)((uintptr_t)(near * sizeof(Point)) + (uintptr_t)first);
                    __asm__ ("" : "=r"(next) : "0"(next));
                    x = vertex->x;
                    z = vertex->z;
                    __asm__ ("" : "=r"(x), "=r"(z) : "0"(x), "1"(z));
                    nextAxis = next->z;
                    pointAxis = origin->x;
                    __asm__ ("" : "=r"(nextAxis), "=r"(pointAxis) : "0"(nextAxis), "1"(pointAxis));
                    dz = z - nextAxis;
                    pointAxis -= x;
                    __asm__ ("" : "=r"(dz), "=r"(pointAxis) : "0"(dz), "1"(pointAxis));
                    sideX = dz * pointAxis;
                    nextAxis = next->x;
                    pointAxis = origin->z;
                    __asm__ ("" : "=r"(sideX), "=r"(nextAxis), "=r"(pointAxis)
                                : "0"(sideX), "1"(nextAxis), "2"(pointAxis));
                    dx = nextAxis - x;
                    pointAxis -= z;
                    sideZ = dx * pointAxis;
                    __asm__ ("" : "=r"(sideZ) : "0"(sideZ));
                    side = sideX + sideZ;
                    if (normalY < 0)
                        side = -side;
                    if (side > 0) {
                        register int32_t a __asm__("$4") = dz * dz;
                        register int32_t b __asm__("$7");
                        register int32_t sideSquared __asm__("$3");
                        __asm__ ("" : "=r"(a) : "0"(a));
                        b = dx * dx;
                        __asm__ ("" : "=r"(b) : "0"(b));
                        sideSquared = side * side;
                        __asm__ ("" : "=r"(sideSquared) : "0"(sideSquared));
                        side = a + b;
                        __asm__ ("" : "=r"(side) : "0"(side));
                        b = tolerance * side;
                        __asm__ ("" : "=r"(b) : "0"(b));
                        side = b < sideSquared;
                        __asm__ ("" : "=r"(side) : "0"(side));
                        if (side) {
                            accepted = 0;
                            goto checked;
                        }
                    }
                    __asm__ ("" : "=r"(i), "=r"(vertex) : "0"(i), "1"(vertex));
                    ++i;
                    ++vertex;
                } while (i < n);
inside:
                accepted = 1;
            }
checked:
            __asm__ ("" : "=r"(accepted) : "0"(accepted));
            ok = (uint8_t)accepted;
            __asm__ ("" : "=r"(ok) : "0"(ok));
            if (ok &&
                EGSGeometryINT_PointProjectOnFacePlaneAlongY(&scratch.origin, &scratch.face, &scratch.height) &&
                (uint32_t)(scratch.height - scratch.origin.y) < 161)
                return 0;
next_face:
            node = (FaceNode *)node->next;
        } while (node);
    }
#undef READ_PTR
    return 1;
}
