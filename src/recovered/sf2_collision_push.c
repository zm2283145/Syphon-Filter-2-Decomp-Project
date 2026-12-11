#include "sf/recovered.h"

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
