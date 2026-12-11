#include "sf/recovered.h"

void iGameCameraUpdateTargetCollisionOffset_80035944(uint8_t *input)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef struct { int16_t m[3][3]; int32_t t[3]; } Matrix;
    extern void CameraAdjustMultiplayerCollision(uint8_t *);
    extern int32_t iGameCameraGetAdditionalYOffsetDuringHang(uint8_t *, uint8_t);
    extern void ApplyTransposeMatrixLV(Matrix *, Vector *, Vector *);
    extern int CameraSetTarget(uint8_t *, void *);
    /* The inline calls use the retail scratchpad frame and its two outgoing stack slots. */
    struct {
        uint8_t collisionStackArgs[8];
        Vector origin, base, target, ray, direction, rotation;
        Matrix matrix;
        union { Vector vector; struct { Angles angles, scratch; } shortForm; } temp;
        uint8_t collision[8];
        Vector previous, next, delta, pivot;
    } frame;
    int32_t threshold;
    uint8_t *settings;
    register uint8_t *follow __asm__("$2");
    int32_t mode;
    register uint8_t *camera __asm__("$16") = input;
    register int32_t hit __asm__("$18");
    register int32_t collisionResult __asm__("$2");
    register Vector *direction __asm__("$17");
    register const Vector *axis __asm__("$4");

#define WORD(p, n) (*(int32_t *)((p) + (n)))
#define VECTOR(p, n) (*(Vector *)((p) + (n)))
#define TIE(value) __asm__("" : "=r"(value) : "0"(value))
#define MAGNITUDE(value) \
    __asm__(".set\tnoreorder\n\tbgez %0,1f\n\tnop\n\tsubu %0,$0,%0\n" \
            "1:\n\t.set\treorder" \
            : "=r"(value) : "0"(value))
#define CLAMP_DELTA(component) \
    do { \
        register int32_t next __asm__("$3") = frame.next.component; \
        register int32_t previous __asm__("$2") = frame.previous.component; \
        __asm__("" : "=r"(next), "=r"(previous) : "0"(next), "1"(previous)); \
        MAGNITUDE(next); \
        MAGNITUDE(previous); \
        next = next < previous; \
        TIE(next); \
        if (next != 0) { \
            register int32_t amount __asm__("$3") = frame.delta.component; \
            register int32_t magnitude __asm__("$2"); \
            __asm__(".set\tnoreorder\n\tbgez %1,1f\n\taddu %0,%1,$0\n\t" \
                    "subu %0,$0,%0\n1:\n\t.set\treorder" \
                    : "=r"(magnitude) : "r"(amount)); \
            if (magnitude > 16) { \
                magnitude = amount > 0 ? 1 : amount >> 31; \
                TIE(magnitude); \
                frame.delta.component = magnitude * 16; \
            } \
        } \
    } while (0)
    __asm__("" : "=r"(camera) : "0"(camera));
    settings = *(uint8_t **)(camera + 164);
    if (WORD(settings, 328) == 0)
        frame.base.x = WORD(settings, 384);
    else
        frame.base = VECTOR(settings, 384);
    frame.target = frame.base;
    camera[4761] = 0;
    WORD(*(uint8_t **)(camera + 164), 1304) = 1;
    CameraAdjustMultiplayerCollision(camera);

    if (camera[4760] != 0) {
        mode = WORD(camera, 308);
        if (mode != 6 && mode != 17 && mode != 5) {
            register uintptr_t modeSlot __asm__("$2") = mode * 60;
            __asm__("addu %0,%2,%0" : "=r"(modeSlot) : "0"(modeSlot), "r"(camera));
            if (WORD((uint8_t *)modeSlot, 3684) == 5) {
                follow = *(uint8_t **)(camera + 156);
                __asm__("" : "=r"(follow) : "0"(follow));
                frame.origin = VECTOR(follow, 144);
            } else {
                follow = *(uint8_t **)(camera + 156);
                __asm__("" : "=r"(follow) : "0"(follow));
                frame.origin = VECTOR(follow, 4);
            }
            frame.origin.y += iGameCameraGetAdditionalYOffsetDuringHang(camera, 1);
            frame.ray.x = frame.target.x - frame.origin.x;
            frame.ray.y = frame.target.y - frame.origin.y;
            frame.ray.z = frame.target.z - frame.origin.z;
            settings = *(uint8_t **)(camera + 164);
            if (WORD(settings, 2272) == 0)
                frame.rotation.x = WORD(settings, 2328);
            else
                frame.rotation = VECTOR(settings, 2328);
            memset(&frame.temp.shortForm.scratch, 0, sizeof(Angles));
            {
                register Angles *angles __asm__("$4");
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t z __asm__("$6");
                __asm__("addiu %0,$sp,152" : "=r"(angles));
                x = frame.rotation.x;
                y = frame.rotation.y;
                z = frame.rotation.z;
                __asm__("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z), "r"(angles));
                frame.temp.shortForm.scratch.x = x;
                frame.temp.shortForm.scratch.y = y;
                frame.temp.shortForm.scratch.z = z;
                frame.temp.shortForm.angles = frame.temp.shortForm.scratch;
                __asm__ volatile(".set\tnoreorder\n\tjal RotMatrixYXZ\n\taddiu $5,$sp,120\n\t.set\treorder"
                        : "=r"(angles)
                        : "0"(angles), "m"(frame.temp.shortForm.angles.x), "m"(frame.matrix.m[0][0])
                        : "$1", "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
                          "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
            }
            {
                register uint8_t *collisionCamera __asm__("$4") = camera;
                register Vector *collisionOrigin __asm__("$5") = &frame.origin;
                register Vector *collisionRay __asm__("$6") = &frame.ray;
                register int32_t x __asm__("$2");
                register int32_t y __asm__("$3");
                register int32_t z __asm__("$7");
                __asm__("" : "=r"(collisionCamera), "=r"(collisionOrigin), "=r"(collisionRay)
                        : "0"(collisionCamera), "1"(collisionOrigin), "2"(collisionRay));
                x = frame.matrix.m[0][2];
                y = frame.matrix.m[1][2];
                z = frame.matrix.m[2][2];
                __asm__("" : "=r"(x), "=r"(y), "=r"(z) : "0"(x), "1"(y), "2"(z));
                direction = &frame.direction;
                __asm__("" : "=r"(direction), "=r"(x) : "0"(direction), "1"(x));
                __asm__("sw %0,%1\n\taddiu %0,$sp,56\n\tsw %5,%2\n\tsw %6,%3"
                        : "=r"(x), "=m"(frame.direction.x), "=m"(frame.direction.y),
                          "=m"(frame.direction.z)
                        : "0"(x), "r"(y), "r"(z));
                __asm__ volatile(".set\tnoreorder\n\tsw %0,16($sp)\n\taddiu %0,$sp,168\n\t"
                                 "move $7,%8\n\tjal GameCameraCollide\n\tsw %0,20($sp)\n\t.set\treorder"
                        : "=r"(collisionResult), "=r"(collisionCamera), "=r"(collisionOrigin), "=r"(collisionRay)
                        : "0"(x), "1"(collisionCamera), "2"(collisionOrigin), "3"(collisionRay), "r"(direction)
                        : "$1", "$3", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                          "$24", "$25", "$31", "hi", "lo", "memory");
            }
            /* A zero collision ray uses the camera's forward direction. */
            __asm__(".set\tnoreorder\n\tlw $3,%5\n\tnop\n\tbne $3,$0,1f\n\tmove %0,%2\n\t"
                    "lw $2,%6\n\tnop\n\tbne $2,$0,2f\n\taddiu %1,$sp,72\n\t"
                    "lw $2,%7\n\tnop\n\tbeq $2,$0,2f\n\tmove %1,%4\n"
                    "1:\n\taddiu %1,$sp,72\n2:\n\t.set\treorder"
                    : "=r"(hit), "=r"(axis), "=r"(collisionResult)
                    : "2"(collisionResult), "r"(direction), "m"(frame.ray.x),
                      "m"(frame.ray.y), "m"(frame.ray.z)
                    : "$3");
            {
                __asm__ volatile(".set\tnoreorder\n\tmove $5,$0\n\tjal EGSGeometry_VectorToRotationMatrix\n\t"
                                 "addiu $6,$sp,120\n\t.set\treorder"
                        : "=r"(axis)
                        : "0"(axis), "m"(frame.matrix.m[0][0])
                        : "$1", "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12",
                          "$13", "$14", "$15", "$24", "$25", "$31", "hi", "lo", "memory");
            }
            frame.previous = VECTOR(camera, 4780);
            {
                register int32_t hitMask __asm__("$2") = hit & 255;
                register Matrix *matrix __asm__("$4");
                register Vector *temporary __asm__("$5");
                TIE(hitMask);
                matrix = &frame.matrix;
                if (hitMask == 0)
                    goto clearOffset;
                __asm__("addiu %0,$sp,152" : "=r"(temporary) : "r"(matrix));
                camera[4761] = 1;
                frame.temp.vector.x = frame.target.x - frame.base.x;
                frame.temp.vector.y = frame.target.y - frame.base.y;
                frame.temp.vector.z = frame.target.z - frame.base.z;
                ApplyTransposeMatrixLV(matrix, temporary, &frame.next);
                if (frame.collision[0] != 0) {
                    register int32_t targetY __asm__("$4");
                    register int32_t baseDifference __asm__("$3");
                    register int32_t pivotDifference __asm__("$2");
                    settings = *(uint8_t **)(camera + 164);
                    if (WORD(settings, 1300) == 0)
                        frame.pivot.x = WORD(settings, 1308);
                    else
                        frame.pivot = VECTOR(settings, 1308);
                    targetY = frame.target.y;
                    pivotDifference = frame.base.y;
                    __asm__("subu %0,%1,%2" : "=r"(baseDifference) : "r"(targetY), "r"(pivotDifference));
                    TIE(baseDifference);
                    if (baseDifference < 0)
                        baseDifference += 15;
                    TIE(baseDifference);
                    pivotDifference = targetY - frame.pivot.y;
                    TIE(pivotDifference);
                    if (pivotDifference < 0)
                        pivotDifference += 15;
                    targetY = baseDifference >> 4;
                    TIE(targetY);
                    pivotDifference >>= 4;
                    TIE(pivotDifference);
                    if (pivotDifference != 0) {
                        baseDifference = targetY > 0 ? 1 : baseDifference >> 31;
                        TIE(baseDifference);
                        __asm__(".set\tnoreorder\n\tblez %0,1f\n\tsra %0,%0,31\n\t"
                                "addiu %0,$0,1\n1:\n\t.set\treorder"
                                : "=r"(pivotDifference) : "0"(pivotDifference));
                        if (baseDifference == pivotDifference)
                            WORD(*(uint8_t **)(camera + 164), 1304) = 0;
                    }
                }
                goto applyOffset;
            }
        clearOffset:
            __asm__("sw $0,%0\n\tsw $0,%1\n\tsw $0,%2"
                    : "=m"(frame.next.x), "=m"(frame.next.y), "=m"(frame.next.z));
        applyOffset:
            frame.delta.x = frame.next.x - frame.previous.x;
            frame.delta.y = frame.next.y - frame.previous.y;
            frame.delta.z = frame.next.z - frame.previous.z;
            settings = *(uint8_t **)(camera + 164);
#ifdef SF_PS1_MATCHING
            /* Preserve the retail tagged vector copy, including its overlap with saved registers. */
            if (WORD(settings, 1948) == 0)
                threshold = WORD(settings, 2004);
            else
                *(Vector *)&threshold = VECTOR(settings, 2004);
#else
            threshold = WORD(settings, 2004);
#endif
            if (threshold >= 352 && camera[4762] == 0) {
                CLAMP_DELTA(x);
                CLAMP_DELTA(y);
                CLAMP_DELTA(z);
            }
            VECTOR(camera, 4780).x += frame.delta.x;
            VECTOR(camera, 4780).y += frame.delta.y;
            VECTOR(camera, 4780).z += frame.delta.z;
            ApplyMatrixLV((const uint8_t *)&frame.matrix, (const uint32_t *)(camera + 4780),
                          (uint32_t *)&frame.temp.vector);
            frame.target.x = frame.base.x + frame.temp.vector.x;
            frame.target.y = frame.base.y + frame.temp.vector.y;
            frame.target.z = frame.base.z + frame.temp.vector.z;
        }
    }

    frame.previous.x = 1;
    frame.previous.y = 1;
    frame.previous.z = 1;
    VECTOR(camera, 176) = frame.target;
    VECTOR(camera, 196) = frame.previous;
    camera[212] = 0;
    CameraSetTarget(*(uint8_t **)(camera + 164) + 1296, camera + 168);
#undef CLAMP_DELTA
#undef MAGNITUDE
#undef TIE
#undef VECTOR
#undef WORD
}
