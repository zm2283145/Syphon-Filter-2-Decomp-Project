#include "sf/recovered.h"

int32_t CollisionPhysicsGobj_DetectorMotion(uint8_t *gobj, int32_t unused,
                                           uint8_t *detector, uint8_t **contacts, int32_t count)
{
    extern int32_t iCollisionGobjGetRelativeVelocityAndRelativeForce(uint8_t *, uint8_t *, int32_t *, int32_t *);
    extern void iCollisionPhysicsGobjGetPush(uint8_t *, uint8_t *, int32_t *, int32_t *);
    extern void iCollisionGetNormalAndTangentForces(int32_t *, int32_t *, SfLosVector *, int32_t *, uint8_t **, int32_t *);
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
