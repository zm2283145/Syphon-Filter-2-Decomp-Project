#include "sf/recovered.h"

void iPlayerRegisterPushForce(uint8_t *gobj, int32_t event)
{
    typedef struct { int32_t x, y, z, pad; } PushVector;
    typedef struct { uint8_t bytes[4]; } PushChannels;
    typedef struct {
        PushVector point, edge, velocity;
        uint8_t pad_30[32];
        uint8_t *platform;
    } PushEdge;
    extern const PushVector D_80109E48;
    extern PushChannels D_8011F0D8;
    extern PushEdge *EdgeGobjGetUpdatedJumpUpGrabEdge(uint8_t *);
    extern void CollisionGobj2ConstrainingEdge(uint8_t *, int32_t, int32_t, PushVector *,
                                               PushVector *, PushVector *, void *, void *,
                                               PushVector *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern int32_t SquareRoot12(int32_t);
    typedef struct {
        uint8_t valid;
        uint8_t padding[3];
        int32_t dy, xz;
        volatile int32_t dot;
        int32_t fraction;
    } PushPlane;
    struct {
        PushVector force;
        PushChannels channels;
        int32_t pad_14;
        PushVector start, projected, position, velocity, scratch, correction;
        PushPlane plane;
        int32_t pad_8c;
        PushVector localVelocity, comparison;
    } frame;
    register uint8_t *actor __asm__("$19") = gobj;
    register uint32_t mode __asm__("$6") = event;
    register const PushVector *zeroVector __asm__("$16") = &D_80109E48;
    register PushEdge *edge __asm__("$18");
    register PushEdge *axis __asm__("$16");
    register uint8_t *pushState __asm__("$17");
    uint8_t *physics, *platformData;
    register int32_t angle __asm__("$3");
    register int32_t magnitude __asm__("$16");
    register int32_t scale __asm__("$16");

#define force frame.force
#define channels frame.channels
#define start frame.start
#define projected frame.projected
#define position frame.position
#define scratch frame.scratch
#define correction frame.correction
#define plane frame.plane
#define localVelocity frame.localVelocity

    __asm__("" : "=r"(actor), "=r"(mode), "=r"(zeroVector) : "0"(actor), "1"(mode), "2"(zeroVector));
    force = *zeroVector;
    channels = D_8011F0D8;
    {
        register uint8_t *initialPhysics __asm__("$2") = *(uint8_t **)(actor + 12);
        __asm__("" : "=r"(initialPhysics) : "0"(initialPhysics));
        pushState = *(uint8_t **)(initialPhysics + 352);
    }
    __asm__("" : "=r"(pushState) : "0"(pushState));
    if (pushState)
        *(uint32_t *)(pushState + 4) |= 4;
    switch (mode) {
    case 7:
        if (pushState)
            goto clearChannels;
        break;
    case 8: {
        register uintptr_t state __asm__("$5");
        register int32_t bit __asm__("$4");
        register int32_t advance __asm__("$2");
        register int32_t word __asm__("$2");
        register uint32_t mask __asm__("$3");
        if (!pushState)
            break;
        state = *(uintptr_t *)(actor + 16);
        __asm__("" : "=r"(state) : "0"(state));
        advance = state & 3;
        __asm__("" : "=r"(advance) : "0"(advance));
        bit = 20;
        if (advance) {
            bit = 20 + (advance << 3);
            advance = -4;
            __asm__("" : "=r"(advance), "=r"(bit) : "0"(advance), "1"(bit));
            state &= advance;
        }
        word = bit >> 5;
        bit &= 31;
        mask = 1;
        __asm__("" : "=r"(word), "=r"(bit), "=r"(mask) : "0"(word), "1"(bit), "2"(mask));
        word = ((uint32_t *)state)[word];
        __asm__("" : "=r"(word) : "0"(word));
        mask <<= bit;
        if (word & mask) {
clearChannels:
            pushState[284] = 0;
            pushState[285] = 0;
            pushState[286] = 0;
        }
        break;
    }
    case 25: {
        register PushEdge *returned __asm__("$2");
        register PushVector *initial __asm__("$3");
        register uint8_t *who __asm__("$4");
        register int32_t radius __asm__("$5");
        register int32_t handRadius __asm__("$6");
        register PushVector *offset __asm__("$7");
        register int32_t nextX __asm__("$6");
        register int32_t nextZ __asm__("$5");
        register int32_t ux __asm__("$4");
        if (pushState)
            *(PushChannels *)(pushState + 284) = channels;
        SysPlaySong(0, 6, actor, 0);
        returned = EdgeGobjGetUpdatedJumpUpGrabEdge(actor);
        who = actor;
        radius = 48;
        handRadius = 4;
        offset = &scratch;
        __asm__("" : "=r"(who), "=r"(radius), "=r"(handRadius), "=r"(offset)
                : "0"(who), "1"(radius), "2"(handRadius), "3"(offset));
        initial = *(PushVector **)(actor + 12);
        __asm__("" : "=r"(initial), "=r"(returned) : "0"(initial), "1"(returned));
        edge = returned;
        __asm__("" : "=r"(initial), "=r"(edge) : "0"(initial), "1"(edge));
        {
            register int32_t x __asm__("$8") = initial->x;
            register int32_t y __asm__("$9") = initial->y;
            register int32_t z __asm__("$10") = initial->z;
            register int32_t pad __asm__("$11") = initial->pad;
            __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad)
                    : "0"(x), "1"(y), "2"(z), "3"(pad));
            start.x = x;
            start.y = y;
            start.z = z;
            start.pad = pad;
            __asm__("" : : "m"(start));
        }
        {
            const volatile PushVector *source = &start;
            register int32_t x __asm__("$3") = source->x;
            register int32_t y __asm__("$8") = source->y;
            register int32_t z __asm__("$9") = source->z;
            register int32_t pad __asm__("$10") = source->pad;
            __asm__("" : "=r"(x), "=r"(y), "=r"(z), "=r"(pad)
                    : "0"(x), "1"(y), "2"(z), "3"(pad));
            position.x = x;
            position.y = y;
            position.z = z;
            position.pad = pad;
            __asm__("" : : "m"(position));
        }
        frame.velocity = edge->velocity;
        scratch = *zeroVector;
        CollisionGobj2ConstrainingEdge(who, radius, handRadius, offset, &edge->point, &edge->edge,
                                      0, 0, &correction);
        {
            register int32_t deltaX __asm__("$2");
            register int32_t deltaY __asm__("$3");
            register int32_t deltaZ __asm__("$4");
            register int32_t nextY __asm__("$2");
            nextX = position.x;
            deltaX = correction.x;
            deltaY = correction.y;
            nextZ = position.z;
            deltaZ = correction.z;
            __asm__("" : "=r"(nextX), "=r"(deltaX), "=r"(deltaY), "=r"(nextZ), "=r"(deltaZ)
                    : "0"(nextX), "1"(deltaX), "2"(deltaY), "3"(nextZ), "4"(deltaZ));
            nextX += deltaX;
            nextZ += deltaZ;
            nextY = position.y;
            __asm__("" : "=r"(nextY), "=r"(nextX), "=r"(nextZ)
                    : "0"(nextY), "1"(nextX), "2"(nextZ));
            ux = frame.velocity.x;
            __asm__("" : "=r"(ux) : "0"(ux));
            position.x = nextX;
            position.z = nextZ;
            __asm__("" : "=r"(nextY), "=r"(deltaY) : "0"(nextY), "1"(deltaY), "m"(position));
            position.y = nextY + deltaY;
        }

        {
            register int32_t uz __asm__("$3") = frame.velocity.z;
            register int32_t component __asm__("$2");
            register int32_t crossX __asm__("$8");
            register int32_t crossZ __asm__("$7");
            register int32_t pointX __asm__("$6");
            register int32_t pointZ __asm__("$5");
            register int32_t productZ __asm__("$10"), xz __asm__("$2");
            register int32_t dot __asm__("$3");
            component = edge->edge.z;
            __asm__("" : "=r"(ux), "=r"(component) : "0"(ux), "1"(component));
            ux = -ux;
            crossX = ux * component;
            __asm__("" : "=r"(crossX), "=r"(uz) : "0"(crossX), "1"(uz) : "memory");
            component = edge->edge.x;
            __asm__("" : "=r"(uz), "=r"(component) : "0"(uz), "1"(component));
            uz = -uz;
            crossZ = uz * component;
            component = edge->point.z;
            __asm__("" : "=r"(crossZ), "=r"(component) : "0"(crossZ), "1"(component));
            pointZ = nextZ - component;
            /* Keep this HI/LO pair together while filling its latency with the edge load. */
            __asm__ volatile (
                "mult\t%3,%0\n\t"
                "lw\t%1,%2\n\t"
                "mflo\t%0"
                : "=r"(ux), "=r"(component)
                : "m"(edge->point.x), "r"(pointZ), "0"(ux));
            pointX = nextX - component;
            productZ = pointX * uz;
            axis = edge;
            __asm__("" : "=r"(ux), "=r"(productZ), "=r"(axis) : "0"(ux), "1"(productZ), "2"(axis));
            dot = crossX - crossZ;
            plane.dot = dot;
            xz = ux - productZ;
            __asm__("" : "=r"(xz), "=r"(dot) : "0"(xz), "1"(dot));
            plane.xz = xz;
            if (dot) {
                register uint32_t valid __asm__("$2") = 1;
                __asm__("" : "=r"(valid) : "0"(valid));
                plane.valid = valid;
            } else {
                plane.valid = 0;
            }
        }
        if (!*(volatile uint8_t *)&plane.valid)
            break;
        {
            register int32_t divided __asm__("$2");
            register int32_t factor __asm__("$4");
            register int32_t fraction __asm__("$5");
            register int32_t dy __asm__("$2");
            register int32_t yOrigin __asm__("$3");
            register int32_t xProduct __asm__("$2");
            register int32_t zProduct __asm__("$2");
            register int32_t savedX __asm__("$3");
            __asm__("" : : : "memory");
            divided = EGSMathFIXDiv(*(volatile int32_t *)&plane.xz, plane.dot);
            __asm__("" : "=r"(divided) : "0"(divided) : "memory");
            factor = axis->edge.y;
            __asm__("" : "=r"(factor), "=r"(divided) : "0"(factor), "1"(divided));
            fraction = divided;
            plane.fraction = fraction;
            dy = EGSMathFIXMul(factor, fraction);
            __asm__("" : "=r"(dy) : "0"(dy) : "memory");
            factor = axis->edge.x;
            fraction = *(volatile int32_t *)&plane.fraction;
            yOrigin = axis->point.y;
            __asm__("" : "=r"(factor), "=r"(fraction), "=r"(yOrigin), "=r"(dy)
                    : "0"(factor), "1"(fraction), "2"(yOrigin), "3"(dy));
            plane.dy = dy;
            __asm__("" : : "m"(plane.dy));
            dy += yOrigin;
            plane.dy = dy;
            xProduct = EGSMathFIXMul(factor, fraction);
            __asm__("" : "=r"(xProduct) : "0"(xProduct) : "memory");
            yOrigin = axis->edge.y;
            fraction = *(volatile int32_t *)&plane.fraction;
            __asm__("" : "=r"(yOrigin), "=r"(fraction) : "0"(yOrigin), "1"(fraction));
            projected.y = yOrigin;
            factor = axis->edge.z;
            __asm__("" : "=r"(factor) : "0"(factor));
            projected.x = xProduct;
            zProduct = EGSMathFIXMul(factor, fraction);
            __asm__("" : "=r"(zProduct) : "0"(zProduct) : "memory");
            savedX = ((volatile PushVector *)&projected)->x;
            projected.z = zProduct;
            projected.x = savedX + axis->point.x;
            projected.z += axis->point.z;
        }

        if (!*(volatile uint8_t *)&plane.valid)
            break;
        {
            register int32_t height __asm__("$2");
            register int32_t positive __asm__("$2");
            register int32_t root __asm__("$2");
            register int32_t power __asm__("$4");
            physics = *(uint8_t *volatile *)(actor + 12);
            angle = *(volatile int32_t *)&plane.dy;
            height = *(int16_t *)(physics + 266);
            __asm__("" : "=r"(angle), "=r"(height) : "0"(angle), "1"(height));
            angle -= height;
            __asm__("" : "=r"(angle) : "0"(angle));
            angle -= 163;
            positive = angle > 0;
            __asm__("" : "=r"(positive) : "0"(positive));
            angle &= -positive;
            power = angle * 84144 + 27008;
            __asm__("" : "=r"(power), "=r"(angle) : "0"(power), "1"(angle));
            root = SquareRoot12((plane.dy = angle, power)) - 10518;
            root /= 2;
            angle = root > 0;
            __asm__("" : "=r"(angle) : "0"(angle));
            magnitude = root & -angle;
            __asm__("" : "=r"(magnitude) : "0"(magnitude));
        }
        if (magnitude != 0) {
            register int32_t velX __asm__("$2");
            register int32_t velY __asm__("$3");
            register int32_t velZ __asm__("$2");
            register int32_t offsetX __asm__("$4");
            register int32_t offsetY __asm__("$6");
            register int32_t offsetZ __asm__("$7");
            register int32_t deltaX __asm__("$3");
            register int32_t deltaY __asm__("$3");
            register int32_t deltaZ __asm__("$2");
            register int32_t forceX __asm__("$4");
            register int32_t forceZ __asm__("$3");
            register int32_t divisor __asm__("$5");
            register int32_t forceZArg __asm__("$4");
            scratch.x = start.x - projected.x;
            scratch.y = 0;
            scratch.z = start.z - projected.z;
            velX = EGSMathFIXMul(edge->velocity.x, 8);
            __asm__("" : "=r"(velX) : "0"(velX) : "memory");
            velY = edge->velocity.y;
            __asm__("" : "=r"(velY) : "0"(velY));
            localVelocity.y = velY;
            offsetX = edge->velocity.z;
            __asm__("" : "=r"(offsetX) : "0"(offsetX));
            localVelocity.x = velX;
            velZ = EGSMathFIXMul(offsetX, 8);
            __asm__("" : "=r"(velZ) : "0"(velZ) : "memory");
            deltaX = ((volatile PushVector *)&localVelocity)->x;
            offsetX = scratch.x;
            offsetY = scratch.y;
            offsetZ = scratch.z;
            __asm__("" : "=r"(deltaX), "=r"(offsetX), "=r"(offsetY), "=r"(offsetZ)
                    : "0"(deltaX), "1"(offsetX), "2"(offsetY), "3"(offsetZ));
            divisor = magnitude;
            __asm__("" : "=r"(divisor), "=r"(velZ) : "0"(divisor), "1"(velZ));
            localVelocity.z = velZ;
            __asm__("" : : "m"(localVelocity.z));
            deltaX -= offsetX;
            forceX = deltaX * -14462;
            __asm__("" : "=r"(forceX), "=r"(deltaX) : "0"(forceX), "1"(deltaX));
            frame.comparison.x = deltaX;
            deltaY = ((volatile PushVector *)&localVelocity)->y;
            deltaZ = velZ - offsetZ;
            frame.comparison.z = deltaZ;
            force.x = forceX;
            deltaY -= offsetY;
            frame.comparison.y = deltaY;
            force.y = deltaY;
            forceZ = deltaZ * -14462;
            force.z = forceZ;
            velX = EGSMathFIXDiv(forceX, divisor);
            __asm__("" : "=r"(velX) : "0"(velX) : "memory");
            forceZArg = ((volatile PushVector *)&force)->z;
            deltaY = ((volatile PushVector *)&force)->y;
            __asm__("" : "=r"(forceZArg), "=r"(deltaY) : "0"(forceZArg), "1"(deltaY));
            divisor = magnitude;
            __asm__("" : "=r"(divisor), "=r"(velX) : "0"(divisor), "1"(velX));
            force.x = velX;
            force.y = deltaY;
            force.z = EGSMathFIXDiv(forceZArg, divisor);
        } else {
            __asm__("" : "=r"(magnitude) : "0"(magnitude));
            force.x = 0;
            force.y = 0;
            force.z = 0;
        }
        force.y -= magnitude;
        if (edge->platform) {
            platformData = *(uint8_t **)(edge->platform + 12);
            if (platformData) {
                frame.comparison = *(PushVector *)(platformData + 32);
                force.x -= frame.comparison.x;
                force.y -= frame.comparison.y;
                force.z -= frame.comparison.z;
            }
        }
        *(uint32_t *)(pushState + 4) &= ~4U;
        break;
    }
    }

    {
        register uint8_t *scalePhysics __asm__("$2") = *(uint8_t *volatile *)(actor + 12);
        __asm__("" : "=r"(scalePhysics) : "0"(scalePhysics));
        scale = *(int32_t *)(scalePhysics + 288);
        __asm__("" : "=r"(scale) : "0"(scale));
    }
    if (scale != 4096) {
        force.x = EGSMathFIXMul(force.x, scale);
        force.y = EGSMathFIXMul(force.y, scale);
        force.z = EGSMathFIXMul(force.z, scale);
    }
    if (pushState) {
        *(PushVector *)(pushState + 8) = force;
    } else if (actor) {
        register uint8_t *output __asm__("$4") = *(uint8_t *volatile *)(actor + 12);
        __asm__("" : "=r"(output) : "0"(output));
        if (output) {
            output = *(uint8_t *volatile *)(output + 344);
            __asm__("" : "=r"(output) : "0"(output));
            if (output) {
                *(int32_t *)(output + 236) = -force.z;
                *(int32_t *)(output + 240) = -force.y;
            }
        }
    }

#undef localVelocity
#undef plane
#undef correction
#undef scratch
#undef position
#undef projected
#undef start
#undef channels
#undef force
}
