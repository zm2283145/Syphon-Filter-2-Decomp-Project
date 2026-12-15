#include "sf/recovered.h"

void PlayerRightFootCASAnimCB(short gobj, int a, int b)
{
    extern void PlayerFootCB(int, int, int, int);
    PlayerFootCB(gobj, a, b, 1);
}

void PlayerLeftFootCASAnimCB(short gobj, int a, int b)
{
    extern void PlayerFootCB(int, int, int, int);
    PlayerFootCB(gobj, a, b, 0);
}

/* PlayerFootCASAnimCB: SYPHON.MAP name (port of SF3's match). Clears the three foot-contact bytes of the object's
 * movement record. */
void PlayerFootCASAnimCB(int16_t id)
{
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *info;
    uint8_t *foot;

    if (gobj == 0) return;
    info = *(uint8_t **)(gobj + 12);
    if (info == 0) return;
    foot = *(uint8_t **)(info + 352);
    if (foot == 0) return;
    foot[284] = 0;
    foot[285] = 0;
    foot[286] = 0;
}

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

void PlayerJumpUpPrepareCASAnimCB(short id, int a, int b)
{
    extern void FriendlyGobjEdgeProcess(SfAddress, int, int);
    extern void PlayerFootCASAnimCB(int, int, int);
    SfAddress gobj;
    if (id >= 0 && (gobj = gGobjArray[id]) != 0) {
        FriendlyGobjEdgeProcess(gobj, 6, 1);
        PlayerFootCASAnimCB(id, a, b);
    }
}

void PlayerJumpCASAnimCB(short id, int a, int b)
{
    extern void FriendlyGobjEdgeProcess(SfAddress, int, int);
    extern void iPlayerRegisterPushForce(SfAddress, int, int);
    SfAddress gobj = gGobjArray[id];
    FriendlyGobjEdgeProcess(gobj, 6, 1);
    iPlayerRegisterPushForce(gobj, a, b);
}

void PlayerEdgeGrabWithLeftHand(char *gobj)
{
    extern char iPlayerEdgeGrabInfoIdle13_ForceLeftHand[];
    extern void CollisionGobjSetModeEdgeGrab(char *, char *);
    if (gobj && *(char **)(gobj + 12) && *(int *)(*(char **)(gobj + 12) + 0x160))
        CollisionGobjSetModeEdgeGrab(gobj, iPlayerEdgeGrabInfoIdle13_ForceLeftHand);
}

void PlayerEdgeGrabCASAnimCB(int16_t id, int anim, int frame)
{
    typedef struct { uint8_t data[128]; } EdgeGrabInfo;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t gPlayerInfo[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoPul4[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoPul8[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoClimbA[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoShimL[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoShimR[];
    extern EdgeGrabInfo iPlayerEdgeGrabInfoIdle13[];
    extern void SysPlaySong_l(int a, int b, uint8_t *gobj, int d) __asm__("SysPlaySong");
    extern void CollisionGobjSetModeEdgeGrab_l(uint8_t *gobj, EdgeGrabInfo *info) __asm__("CollisionGobjSetModeEdgeGrab");
    uint8_t *gobj = gGobjArray_l[id];

    if (gobj != *(uint8_t **)gPlayerInfo && gobj != *(uint8_t **)(gPlayerInfo + 1372)) {
        return;
    }
    switch (anim) {
    case 26:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoPul4[frame]);
        break;
    case 27:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoPul8[frame]);
        break;
    case 28:
    case 94:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoClimbA[frame]);
        break;
    case 30:
        if ((*(uint8_t **)(gobj + 16))[12] == 8) {
            SysPlaySong_l(0, 10, gobj, 0);
            CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoShimL[frame]);
        }
        break;
    case 31:
        if ((*(uint8_t **)(gobj + 16))[12] == 8) {
            SysPlaySong_l(0, 10, gobj, 0);
            CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoShimR[frame]);
        }
        break;
    case 29:
    case 32:
        CollisionGobjSetModeEdgeGrab_l(gobj, &iPlayerEdgeGrabInfoIdle13[frame]);
        break;
    }
}

/* PlayerClimbDownCAS: SYPHON.MAP name. Sets CAS flags 0x30 on the object's CAS state, releases the grab mode and
 * requests CAS action 33 (retail drops the prototype's display-queue callback). Ported from the SF3 match. */
void PlayerClimbDownCAS(int16_t id)
{
    extern void CollisionGobjReleaseModeGrabCAS_l(int id) __asm__("CollisionGobjReleaseModeGrabCAS");
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    uint8_t *cas = *(uint8_t **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 12) + 344);

    *(uint32_t *)(cas + 64) |= 0x30;
    CollisionGobjReleaseModeGrabCAS_l(id);
    CASRequestAction_l(id, 33);
}

void PlayerOpenDoorCASAnimCB(short gobj, int event)
{
    extern void UseGetObjIDFromMsgID(int, int *, int);
    int object;
    if (event == 48) {
        UseGetObjIDFromMsgID(gobj, &object, 22);
        if (object != -1)
            SysPostMessage(22, 4, gobj, object, 0, 0, 0, 0);
    }
}

/* iPlayerUseCamera: SYPHON.MAP name (ported from the SF3 main-a match; 372 bytes in both games). Points the player's
 * camera at a used object: when the object names a camera object (class 30) the camtroller goes to fixed-position
 * mode at that object; then the look-at point is the object's position (from the object table when it has no live
 * gobj frame, else from its frame translation with Y negated), and unless the user is in mode 8 the player is turned
 * toward it through MovementGobjRequestTeleport. */
void iPlayerUseCamera(uint8_t *joy, int32_t id, int32_t a, int32_t camera)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfUseVec;
    extern void ObjectIDGetPosition(int16_t id, void *out);
    extern void JoystickSetCamtrollerModeFixedPosition(uint8_t *joy, int32_t mode, void *pos, int32_t a, int32_t b);
    extern void movementExecuteResetFunction_ByXZLookAtPoint(void *fn, uint8_t *joy, int32_t a, void *pos, int32_t b);
    extern void MovementGobjRequestTeleport(void);
    auto inline int16_t iObjectHasNoFrame(int32_t id);
    inline int16_t iObjectHasNoFrame(int32_t id)
    {
        uint8_t *g = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)id];
        int16_t none = 0;

        if (g == 0 || *(int32_t *)(g + 8) == 0)
            none = 1;
        return none;
    }
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    SfUseVec pos;

    if (camera != -1 && gameObjectsInfo[camera * 76 + 42] == 30) {
        ObjectIDGetPosition((int16_t)camera, &pos);
        JoystickSetCamtrollerModeFixedPosition(joy, 1, &pos, a, 1);
    }
    if (iObjectHasNoFrame(id)) {
        ObjectIDGetPosition((int16_t)id, &pos);
    } else {
        uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gobj + 8) + 12);

        pos.vx = *(int32_t *)(frame + 20);
        pos.vy = *(int32_t *)(frame + 24);
        pos.vz = *(int32_t *)(frame + 28);
        pos.vy = -pos.vy;
    }
    if (gobj[38] != 8)
        movementExecuteResetFunction_ByXZLookAtPoint((void *)MovementGobjRequestTeleport, joy, 0, &pos, 0);
}

/* Adapted from SF1 PlayerUseCAS (a4c59f9, demo_map_matches.c).
 * SF2 looks up the current use target and message per player. */
void PlayerUseCAS(int16_t id, uint32_t action)
{
    typedef struct {
        uint8_t bytes[12];
        uint8_t active;
    } Cas;
    typedef struct {
        uint8_t pad[56];
        int32_t stance;
    } Stance;
    typedef struct {
        uint8_t pad[340];
        uint32_t edgeFlags;
        Stance *state;
    } Move;
    typedef struct {
        uint8_t pad[144];
        int32_t current, saved;
    } Inventory;
    typedef struct {
        uint8_t pad[60];
        Inventory inv;
        uint8_t gap[4];
        int32_t screen;
        uint8_t *control, *camera;
        uint8_t slot[288];
        int32_t sniper;
    } Player;
    typedef struct {
        int16_t pad, id;
        uint8_t gap[8];
        Move *move;
        Cas *cas;
        uint8_t rest[12];
        Player *player;
        uint8_t unknown[2], type;
    } Obj;
    typedef struct {
        uint8_t pad[42];
        uint8_t type;
        uint8_t gap[5];
        int32_t ref;
        uint8_t rest[20];
        int16_t camera, pad2;
    } Info;
    extern Obj **objects __asm__("gGobjArray");
    extern Info *infos __asm__("gameObjectsInfo");
    extern Obj *player1 __asm__("gPlayerInfo"), *player2 __asm__("sf_gPlayer2Info");
    extern int16_t level __asm__("gSysInfo"), taser __asm__("particleTaserState");
    extern void flame(Obj *, int32_t) __asm__("WeaponFlameThrower");
    extern void request(int32_t, int32_t) __asm__("CASRequestAction");
    extern void getUse(int32_t, int32_t *, int32_t *) __asm__("UseGetFirstObjIDMsgID");
    extern uint8_t queued(void) __asm__("SysSoundIsXAQueued");
    extern void clearXA(void) __asm__("SysSoundClearQueuedInterrupt");
    extern void dropRadio(void) __asm__("LevelRemoveContactMeiXingMsgForRadio");
    extern void setMode(int32_t, int32_t) __asm__("InterfaceSetMode");
    extern void play(int32_t, int32_t, Obj *, int32_t) __asm__("SysPlaySong");
    extern void selectItem(Obj *, int32_t, int32_t) __asm__("WeaponSelect");
    extern uint8_t canTake(int32_t, int32_t) __asm__("PickupObjectIsNotMaxed");
    extern void openCrate(int32_t, int32_t) __asm__("PickupObjectOpenCrate");
    extern void post(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t,
                     int32_t) __asm__("SysPostMessage");
    extern uint8_t outside(Obj *) __asm__("sf_sniper_mode_outside_2_3_8004ABC4");
    extern uint8_t edge(Obj *, int32_t, int32_t) __asm__("FriendlyGobjEdgeProcess");
    extern void teleport(Obj *, int32_t, int32_t, int32_t) __asm__("ObjectTeleportPlayer");
    extern void useCamera(Obj *, int32_t, void *, int32_t) __asm__("iPlayerUseCamera");
    extern void dirOff(Obj *, int32_t, int32_t) __asm__("JoystickDirInputDeactivate");
    extern void behind(Obj *) __asm__("JoystickCameraRequestGetBehind");
    extern void fixed(Obj *, int32_t, int32_t, void *,
                      int32_t) __asm__("JoystickSetCamtrollerModeFixedPosition");
#define BIT_ARRAY_TEST(ptr, idx)                                                                        \
    ({                                                                                                  \
        uint32_t *bits_ = (uint32_t *)(ptr);                                                            \
        int32_t index_ = (idx);                                                                         \
        int32_t word_;                                                                                  \
        uint32_t mask_;                                                                                 \
        uint32_t tag_ = (uint32_t)bits_ & 3;                                                            \
        if (tag_) {                                                                                     \
            index_ += tag_ << 3;                                                                        \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u);                                                \
        }                                                                                               \
        word_ = index_ >> 5;                                                                            \
        mask_ = 1 << (index_ & 0x1f);                                                                   \
        (bits_[word_] & mask_) != 0;                                                                    \
    })
    uint8_t started = 0, done = 0, allowed = 0;
    Obj *gobj = objects[id];
    Inventory *inv = &gobj->player->inv;
    int32_t target, msg;
    void *slot;
    int32_t camera;
    Obj *used;
    Cas *cas = gobj->cas;
    if (!BIT_ARRAY_TEST(cas, 20) && cas->active != 2)
        allowed = 1;
    if (inv->current == 31 && action == 0x23) {
        flame(gobj, 0);
        request(id, 0x24);
        return;
    }
    getUse(id, &target, &msg);
    switch (action) {
    case 0x23:
        if (!BIT_ARRAY_TEST(gobj->cas, 9) && !taser) {
            if (queued() && !(gobj->move->edgeFlags & 128)) {
                clearXA();
                dropRadio();
                setMode(gobj->player->screen, 10);
                gobj->player->control[20] = 1;
                request(id, 0x24);
                request(id, 0x5c);
                started = 1;
            } else {
                switch (msg) {
                case 0x1b:
                    if (allowed) {
                        request(id, 0x8f);
                        play(1, 22, 0, 0);
                        started = 1;
                        done = 0;
                    }
                    break;
                case 0x2e:
                    if (allowed) {
                        inv->saved = inv->current;
                        selectItem(gobj, 26, 0);
                        if (level == 4)
                            play(0, 61, gobj, 0);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x12:
                    if (allowed) {
                        request(id, 0x2f);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x13:
                    if (allowed) {
                        request(id, 0x32);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x14:
                    if (canTake(gobj->id, target)) {
                        openCrate(gobj->id, target);
                        request(id, 0x25);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x15:
                    if (canTake(gobj->id, target)) {
                        openCrate(gobj->id, target);
                        if (!allowed)
                            request(id, 0x25);
                        else
                            request(id, 0x41);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x16:
                    if (allowed) {
                        request(id, 0x30);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x21:
                    request(id, 0x24);
                    if (target != -1)
                        post(0x21, 3, id, target, -1, 0, 0, 0);
                    started = 1;
                    break;
                case 0x22:
                    request(id, 0x40);
                    started = 1;
                    done = 1;
                    break;
                }
            }
        }
        if (!started && outside(gobj)) {
            request(id, 0x24);
            if (!taser) {
                if ((edge(gobj, 4, 0) || edge(gobj, 21, 0) || edge(gobj, 6, 0)) && !gobj->player->sniper)
                    request(id, 0x18);
                else {
                    if (gobj->move->state->stance == 6)
                        request(id, 6);
                    request(id, 0x4f);
                }
            }
        } else if (gobj->player->sniper)
            request(id, 0x24);
        break;
    case 0x8f:
        done = 0;
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x84:
        done = 0;
        if (inv->saved) {
            selectItem(gobj, inv->saved, 0);
            inv->saved = 0;
        }
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x2f:
    case 0x32:
    case 0x40:
        done = 1;
        if (msg && target != -1)
            post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x25:
    case 0x41:
        done = 1;
        post((uint8_t)msg, 4, id, target, 0, 0, 0, 0);
        request(id, 0x24);
        break;
    case 0x31:
        done = 1;
        request(id, 0x24);
        break;
    case 0x24:
        done = 1;
        break;
    default:
        request(id, 0x24);
        break;
    }
    if (done && id != -1 && (gobj == player1 || gobj == player2)) {
        slot = gobj->player->slot;
        if (action == 0x23 && target != -1) {
            used = objects[target];
            camera = infos[target].camera;
            if (camera != -1) {
                if (infos[camera].type == 0x5b) {
                    teleport(gobj, camera, used->type != 8 ? -2 : -1, 0);
                    camera = infos[camera].ref;
                }
                if (infos[camera].type == 30)
                    useCamera(gobj, target, slot, camera);
            }
            dirOff(gobj, -1, 0);
        } else {
            dirOff(gobj, 0, 0);
            if (*(int32_t *)(gobj->player->camera + 308) == 6)
                behind(gobj);
            fixed(gobj, 0, 0, slot, 1);
        }
    }
#undef BIT_ARRAY_TEST
}

/* iPlayerOpenWeaponMenuCheck: SF3 port (relocation-masked match; guessed SF3
 * name). Unless the held object is of kind 9 or 4, or has state bit 12 or 32,
 * or bit 35 without bit 1, opens the weapon menu through InterfaceWeaponSelect.
 * SF2 keeps the interface pointer at +216 of the player info (SF3: +240). */
void iPlayerOpenWeaponMenuCheck(uint8_t *gobj)
{
    extern void InterfaceWeaponSelect(uint8_t *iface, int32_t on, int32_t mode);
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    uint8_t *obj = *(uint8_t **)(gobj + 16);

    if (obj[12] == 9 || obj[12] == 4)
        return;
    if (BIT_ARRAY_TEST(obj, 12))
        return;
    if (BIT_ARRAY_TEST(obj, 32))
        return;
    if (BIT_ARRAY_TEST(obj, 35) && !BIT_ARRAY_TEST(obj, 1))
        return;
    InterfaceWeaponSelect(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 216), 1, 0);
#undef BIT_ARRAY_TEST
}

/* sf_func_8003D1CC: Player/NPC weapon message handler: cancels a taser pause, re-opens the weapon menu on message 0x34 when the sniper/menu flags allow, and on message 0x26 cleans up, replaces the weapon and requests the matching CAS holster actions by weapon class. */
void sf_func_8003D1CC(int16_t id, int32_t msg) {
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t particleTaserState;
    extern uint8_t D_8012F630[];
    extern void iPlayerOpenWeaponMenuCheck();
    extern void SniperSetMode(uint8_t *gobj, int32_t mode);
    extern void PlayerCleanupBeforeNastiness(uint8_t *gobj);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int16_t id, int32_t action);
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int32_t kind;
    int32_t ok;
    int32_t mode;

    if (*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC) == 0x12 &&
        (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) && particleTaserState != 0) {
        sf2_pause_object_mode((SfAddress)gobj, 0);
    }
    if (msg != 0x26) {
        if (msg == 0x34) {
            uint32_t flags = *(uint32_t *)(gobj + 0x10);
            if (!BIT_ARRAY_TEST(flags, 24) || !BIT_ARRAY_TEST(flags, 9)) {
                if (BIT_ARRAY_TEST(*(uint32_t *)(gobj + 0x10), 9)) {
                    SniperSetMode(gobj, 0);
                }
                *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 8) = 0;
                EGSDisplayQueueInterrupt((SfAddress)iPlayerOpenWeaponMenuCheck, 1, (uint32_t)gobj);
            }
        }
    } else {
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            PlayerCleanupBeforeNastiness(gobj);
        }
        WeaponReplace(gobj);
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        ok = 0;
        if (kind == 0 || kind == 0x13 || kind == 0x14 || D_8012F630[kind * 0x24] == 0 || kind == 0x16 || kind == 0x17) {
            ok = 1;
        }
        if (ok) {
            CASRequestAction(id, 0x2C);
        }
        if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
            kind = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            kind = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        mode = ({ uint32_t t_ = *(uint32_t *)(D_8012F630 + kind * 0x24); (t_ >> 27) & 7; });
        switch (mode) {
        case 0:
            CASRequestAction(id, 0x27);
            break;
        case 1:
        c1:
            CASRequestAction(id, 0x28);
            break;
        case 2:
            CASRequestAction(id, 0x29);
            break;
        case 4:
            goto c1;
        }
    }
}

void PlayerCameraModeCAS(int16_t actorIndex, int32_t event)
{
    typedef union {
        int32_t n[4];
        uint32_t u[4];
    } CameraVector;
    extern uint8_t *gPlayerInfo, *gOtherPlayerInfo;
    extern const CameraVector D_80109E58, D_80109E68, D_80109E78;
    extern void JoystickSetCamtrollerModeHang(uint8_t *, uint8_t, uint8_t);
    extern void EGSDisplayDeleteAnim(void *, void *);
    extern void EGSDisplayAddAnim(void *, void *);
    extern void CameraSetTarget(uint8_t *, void *);
    extern void gameCameraSetFollowMaxAcceleration(uint8_t *, CameraVector *, CameraVector *, CameraVector *, uint8_t);
    extern void gameCameraSetFollowSpringiness(uint8_t *, CameraVector *, void *, CameraVector *, CameraVector *, uint8_t);
    extern void GameCameraPushStackValue(uint8_t *, int32_t, int32_t, uint8_t);
    extern void GameCameraPopStackValue(uint8_t *, int32_t, uint8_t);
    extern void CASRequestAction(int32_t, int32_t);
    extern void JoystickSetCamtrollerModeInteraction(uint8_t *, int32_t, uint8_t *, CameraVector *, void *, uint32_t);
    extern void MovementGobjRequestTeleport(uint8_t *, void *);
    extern void movementExecuteResetFunction_ByDirection(void (*)(uint8_t *, void *), uint8_t *, CameraVector *, CameraVector *, int32_t);
    extern void JoystickCameraRequestCutToBehind(uint8_t *);
    struct {
        CameraVector position, maxAcceleration, springiness, mask;
        CameraVector anchor, offset, forward, normal;
    } frame;
    register uint8_t *actor __asm__("$16");
    register uint8_t *target __asm__("$17");
    register uint8_t *camera __asm__("$18");
    register uint8_t *turnContext __asm__("$19");
    register int32_t mode __asm__("$6");
    register int32_t eventArg __asm__("$5") = event;
    register int32_t eventIndex __asm__("$5");
    register uint8_t *info __asm__("$5");
    register int32_t index __asm__("$4") = actorIndex;

#define PTR(base, offset) (*(uint8_t **)((base) + (offset)))
#define S16(base, offset) (*(int16_t *)((base) + (offset)))
#define W32(base, offset) (*(int32_t *)((base) + (offset)))
#define KEEP(value) __asm__("" : "=r"(value) : "0"(value))
#define CAMERA_EVENT(value) case ((value) - 27)
    actor = (uint8_t *)gGobjArray[index];
    __asm__("move\t%0,%1" : "=r"(mode) : "r"(eventArg), "r"(actor));
    info = PTR(actor, 32);
    turnContext = info + 228;
    if (index < 0 || (actor != gPlayerInfo && actor != gOtherPlayerInfo))
        return;
    __asm__("" : "=r"(info), "=r"(turnContext) : "0"(info), "1"(turnContext));
    camera = PTR(info, 224);
    KEEP(camera);
    eventIndex = mode - 27;
    KEEP(eventIndex);
    switch (eventIndex) {
    CAMERA_EVENT(28):
    CAMERA_EVENT(29):
    CAMERA_EVENT(32):
    CAMERA_EVENT(94):
        __asm__("" : : "r"(eventIndex));
        JoystickSetCamtrollerModeHang(actor, 1, 0);
        break;
    CAMERA_EVENT(33):
    CAMERA_EVENT(34):
    CAMERA_EVENT(63):
    CAMERA_EVENT(69):
        __asm__("" : : "r"(eventIndex));
        JoystickSetCamtrollerModeHang(actor, 0, 0);
        break;
    CAMERA_EVENT(27): {
        register uintptr_t tag __asm__("$5") = *(uintptr_t *)(actor + 16);
        register uint32_t low __asm__("$2");
        register uint32_t bit __asm__("$4");
        register uint32_t byteOffset __asm__("$2");
        register uint32_t mask __asm__("$3");
        register uint32_t flags __asm__("$2");
        __asm__("" : : "r"(tag) : "$4");
        low = tag & 3;
        bit = 36;
        if (low) {
            low *= 8;
            KEEP(low);
            bit = low + 36;
            tag &= ~3U;
        }
        __asm__("" : "=r"(bit), "=r"(tag) : "0"(bit), "1"(tag));
        byteOffset = ((int32_t)bit >> 5);
        bit &= 31;
        mask = 1;
        __asm__("" : "=r"(byteOffset), "=r"(bit), "=r"(mask) : "0"(byteOffset), "1"(bit), "2"(mask));
        flags = ((uint32_t *)tag)[byteOffset];
        KEEP(flags);
        mask <<= bit;
        KEEP(mask);
        if (flags & mask)
            EGSDisplayDeleteAnim(PTR(PTR(PTR(actor, 32), 224), 0), PTR(actor, 8));
        break;
    }
    CAMERA_EVENT(123): {
        register int32_t yes __asm__("$16");
        frame.position = D_80109E58;
        frame.maxAcceleration = D_80109E68;
        frame.springiness = D_80109E78;
        __asm__("" : : "m"(frame.springiness));
        yes = 1;
        frame.mask.n[0] = yes;
        frame.mask.n[1] = 0;
        frame.mask.n[2] = 0;
        *(CameraVector *)(camera + 176) = frame.position;
        *(CameraVector *)(camera + 196) = frame.mask;
        camera[212] = 1;
        CameraSetTarget(PTR(camera, 164) + 2592, camera + 168);
        frame.mask.n[0] = yes;
        frame.mask.n[1] = yes;
        frame.mask.n[2] = yes;
        gameCameraSetFollowMaxAcceleration(camera, &frame.maxAcceleration, &frame.maxAcceleration, &frame.mask, yes);
        gameCameraSetFollowSpringiness(camera, &frame.springiness, 0, &frame.springiness, &frame.mask, yes);
        GameCameraPushStackValue(camera, 0, 1, 0);
        GameCameraPushStackValue(camera, 0, 3, 0);
        break;
    }
    CAMERA_EVENT(124):
        GameCameraPopStackValue(camera, 1, 0);
        GameCameraPopStackValue(camera, 3, 0);
        EGSDisplayAddAnim(PTR(PTR(PTR(actor, 32), 224), 0), PTR(actor, 8));
        PTR(actor, 8)[8] &= 0xEF;
        break;
    CAMERA_EVENT(131): {
        int32_t targetIndex;
        register int16_t *facing __asm__("$3");
        register int32_t targetY __asm__("$9");
        uint8_t *targetInfo = PTR(actor, 32);
        targetIndex = W32(targetInfo, 20);
        if (targetIndex == -1) {
            CASRequestAction(S16(actor, 2), 117);
            break;
        }
        if (W32(PTR(targetInfo, 224), 308) == 13)
            goto cutBehind;
        target = (uint8_t *)gGobjArray[targetIndex];
        frame.anchor = *(CameraVector *)PTR(target, 12);
        facing = (int16_t *)PTR(PTR(target, 8), 12);
        {
            register uint32_t *from __asm__("$4");
            register uint32_t *to __asm__("$5");
            register int32_t component __asm__("$2");
            register int32_t z __asm__("$3");
            component = facing[2];
            __asm__("la\t%0,%1" : "=r"(from) : "m"(frame.forward), "r"(component));
            frame.forward.n[0] = component;
            component = facing[5];
            __asm__("la\t%0,%1" : "=r"(to) : "m"(frame.normal), "r"(component));
            frame.forward.n[1] = component;
            __asm__("" : : "m"(frame.forward.n[1]));
            z = facing[8];
            __asm__("" : "=r"(component), "=r"(z) : "0"(component), "1"(z));
            frame.forward.n[1] = -component;
            frame.forward.n[2] = z;
            GTEMath_VectorNormal(from, to);
        }
        if (target != gPlayerInfo && target != gOtherPlayerInfo)
            npcCrouchRelease(target);
        frame.offset.n[0] = EGSMathFIXMul(frame.normal.n[0], 160);
        frame.offset.n[1] = EGSMathFIXMul(frame.normal.n[1], 160);
        {
            register int32_t offsetZ __asm__("$2") = EGSMathFIXMul(frame.normal.n[2], 160);
            register uint8_t *setupActor __asm__("$4");
            register int32_t setupFlag __asm__("$5");
            register uint8_t *setupTarget __asm__("$6");
            register CameraVector *setupPosition __asm__("$7");
            register int32_t anchorX __asm__("$3");
            register int32_t offsetX __asm__("$8");
            register int32_t originalY __asm__("$9");
            register int32_t adjustedY __asm__("$3");
            register int32_t adjustedZ __asm__("$8");
            register uint32_t setupStyle __asm__("$2");
            __asm__("" : "=r"(offsetZ) : "0"(offsetZ) : "memory");
            setupActor = actor;
            setupFlag = 1;
            setupTarget = target;
            __asm__("" : "=r"(setupActor), "=r"(setupFlag), "=r"(setupTarget) : "0"(setupActor), "1"(setupFlag), "2"(setupTarget));
            anchorX = frame.anchor.n[0];
            offsetX = frame.offset.n[0];
            originalY = frame.anchor.n[1];
            __asm__("" : "=r"(anchorX), "=r"(offsetX), "=r"(originalY) : "0"(anchorX), "1"(offsetX), "2"(originalY));
            setupPosition = &frame.position;
            KEEP(setupPosition);
            frame.offset.n[2] = offsetZ;
            __asm__("" : : "m"(frame.offset.n[2]));
            frame.position.n[0] = anchorX + offsetX;
            __asm__("" : : "m"(frame.position.n[0]));
            adjustedY = originalY + frame.offset.n[1];
            adjustedZ = frame.anchor.n[2] + offsetZ;
            __asm__("" : "=r"(adjustedY), "=r"(adjustedZ) : "0"(adjustedY), "1"(adjustedZ));
            targetY = originalY + 320;
            KEEP(targetY);
            setupStyle = 1;
            __asm__("" : "=r"(setupStyle) : "0"(setupStyle));
            frame.position.n[1] = adjustedY;
            frame.position.n[2] = adjustedZ;
            __asm__("" : : "m"(frame.position));
            frame.position.n[1] = targetY;
            JoystickSetCamtrollerModeInteraction(setupActor, setupFlag, setupTarget, setupPosition, turnContext, setupStyle);
        }
        frame.normal.n[0] = -frame.normal.n[0];
        frame.normal.n[1] = -frame.normal.n[1];
        frame.normal.n[2] = -frame.normal.n[2];
        frame.offset.n[0] = EGSMathFIXMul(frame.normal.n[0], 64);
        frame.offset.n[1] = EGSMathFIXMul(frame.normal.n[1], 64);
        frame.offset.n[2] = EGSMathFIXMul(frame.normal.n[2], 64);
        frame.position.n[0] = frame.anchor.n[0] + frame.offset.n[0];
        frame.position.n[1] = frame.anchor.n[1] + frame.offset.n[1];
        frame.position.n[2] = frame.anchor.n[2] + frame.offset.n[2];
        __asm__("" : : "m"(frame.position));
        frame.position.n[1] = frame.anchor.n[1];
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, actor, &frame.position, &frame.forward, 0);
        break;
cutBehind:
        JoystickSetCamtrollerModeInteraction(actor, 0, 0, 0, turnContext, 1);
        JoystickCameraRequestCutToBehind(actor);
        break;
    }
    }
#undef KEEP
#undef CAMERA_EVENT
#undef W32
#undef S16
#undef PTR
}

void IRModeCB(int on)
{
    extern struct { char *gobj; char pad[0xd4]; uint32_t interface; char pad2[0x480]; } gPlayerInfo[];
    extern void PlayerCleanupBeforeNastiness(char *);
    extern void ObjectNightVisionSetState(int);
    extern void InterfaceIRView(uint32_t, int);
    uint32_t interface = gPlayerInfo[0].interface;
    InterfaceForceOff(interface, 1);
    InterfaceSetMode(interface, 1);
    PlayerCleanupBeforeNastiness(gPlayerInfo[0].gobj);
    if (on) {
        ObjectNightVisionSetState(1);
        InterfaceIRView(interface, 3);
    } else {
        ObjectNightVisionSetState(0);
        InterfaceIRView(interface, 0);
    }
}

/* PlayerGogglesCASAnimCB: SYPHON.MAP name (port of SF3's match). Goggles animation callback: event 127 queues the
 * infrared mode on (unless already in mode 3), any other event queues it off when it is on. */
void PlayerGogglesCASAnimCB(int id, int event)
{
    extern int gInfraredMode;
    extern void IRModeCB();
    if (event == 127) {
        if (gInfraredMode != 3)
            EGSDisplayQueueInterrupt((SfAddress)IRModeCB, 1, 1);
    } else {
        if (gInfraredMode == 3)
            EGSDisplayQueueInterrupt((SfAddress)IRModeCB, 1, 0);
    }
}

void PlayerGogglesCAS(short gobj, int cas)
{
    extern void PlayerGogglesCASAnimCB(int, int, int);
    PlayerGogglesCASAnimCB(gobj, cas, 0);
}

void playerWeaponActionUpdate(uint8_t *player, uint32_t action)
{
    typedef struct {
        int32_t position[4];
    } Position;
    typedef struct {
        uint8_t pad[74];
        int16_t type;
    } ObjectInfo;
    extern uint8_t **actors __asm__("gGobjArray");
    extern uint8_t *firstActor __asm__("sf2_joystick_actor_0");
    extern uint8_t *secondActor __asm__("sf2_joystick_actor_1");
    extern ObjectInfo *objects __asm__("gameObjectsInfo");
    extern int npcGetActive(int, int);
    extern int TargetViewConeCheck(int, int32_t *, int32_t *, int, int, int32_t *);
    extern void CASRequestAction(int, int);
    struct {
        Position origin, target;
        volatile int32_t axis[4];
        int32_t distance, pad4c;
        volatile int32_t targetAxis[4];
        volatile uint32_t action;
        int32_t pad64;
        int32_t selected;
        int32_t pad6c;
    } scratch;
    register uint8_t *gobj __asm__("$19") = player;
    register int32_t candidate __asm__("$17");
    register int32_t closest __asm__("$20");
    register int32_t unset __asm__("$21");
    register int32_t finishAction __asm__("$22");
    register uint8_t *other __asm__("$16");
    register int32_t offset __asm__("$18");
    register int32_t *targetPos __asm__("$23");
    register int32_t temp __asm__("$8");
    register int32_t absent __asm__("$2");
    register int32_t noCandidate __asm__("$3");
    uint8_t *state;

#define READ_PTR(base, off) (*(uint8_t **)((base) + (off)))
#define READ_S16(base, off) (*(int16_t *)((base) + (off)))
#define READ_I32(base, off) (*(int32_t *)((base) + (off)))
#define RESULT_ONE(result) ({ \
        register int32_t expected __asm__("$8") = 1; \
        __asm__ ("" : "=r"(expected) : "0"(expected)); \
        (result) == expected; \
    })
    temp = -1;
    __asm__ ("" : "=r"(temp), "=r"(gobj) : "0"(temp), "1"(gobj));
    closest = -1;
    __asm__ ("" : "=r"(closest) : "0"(closest) : "$31");
    scratch.action = action;
    *(volatile int32_t *)&scratch.selected = temp;
    {
        register uint8_t *weapon __asm__("$2") = READ_PTR(gobj, 32);
        __asm__ ("" : "=r"(weapon) : "0"(weapon));
        state = weapon + 4;
    }
    if (gMultiPlayerFlag) {
        uint8_t *peer = firstActor;
        if (gobj == peer) {
            register uint8_t *second __asm__("$2") = secondActor;
            __asm__ ("" : "=r"(second) : "0"(second));
            candidate = READ_S16(second, 2);
            __asm__ ("" : "=r"(candidate) : "0"(candidate));
            absent = -1;
        } else {
            candidate = READ_S16(peer, 2);
            __asm__ ("" : "=r"(candidate) : "0"(candidate));
            absent = -1;
        }
    } else {
        candidate = npcGetActive(0, 5);
        absent = -1;
    }
    __asm__ ("" : "=r"(absent) : "0"(absent));
    *(volatile int32_t *)(state + 16) = absent;
    temp = scratch.action;
    __asm__ ("" : "=r"(temp) : "0"(temp));
    finishAction = temp == 19 ? 119 : 117;
    scratch.origin = **(const Position **)(gobj + 12);
    if (candidate < 0) {
        noCandidate = -1;
        goto compare;
    }
    targetPos = scratch.target.position;
    do {
        register int32_t *from __asm__("$4");
        register int32_t range __asm__("$16");
        register uintptr_t otherSlot __asm__("$2");
        unset = READ_I32(state, 16);
        __asm__ ("" : "=r"(unset) : "0"(unset));
        if (unset != -1)
            break;
        offset = candidate * sizeof(uint8_t *);
        __asm__ ("" : "=r"(offset) : "0"(offset));
        otherSlot = offset + (uintptr_t)actors;
        __asm__ ("" : "=r"(otherSlot) : "0"(otherSlot));
        other = *(uint8_t **)otherSlot;
        if (other) {
            if (READ_S16(READ_PTR(other, 24), 8) <= 0)
                goto next_candidate;
            {
                register const uint8_t *matrix __asm__("$3") = READ_PTR(READ_PTR(gobj, 8), 12);
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t *to __asm__("$5");
                from = scratch.origin.position;
                __asm__ ("" : "=r"(from), "=r"(matrix) : "0"(from), "1"(matrix));
                scratch.axis[0] = READ_S16(matrix, 4);
                y = READ_S16(matrix, 10);
                __asm__ ("" : "=r"(y) : "0"(y) : "$5");
                to = targetPos;
                __asm__ ("" : "=r"(to), "=r"(y) : "0"(to), "1"(y));
                scratch.axis[1] = y;
                z = READ_S16(matrix, 16);
                __asm__ ("" : "=r"(z) : "0"(z));
                scratch.axis[1] = -y;
                scratch.axis[2] = z;
                scratch.target = **(const Position **)(other + 12);
                EGSGeometry_GetFuzzyDistancePoint2Point(from, to, &scratch.distance);
            }
            temp = scratch.action;
            __asm__ ("" : "=r"(temp) : "0"(temp));
            if (temp == 19) {
                /* Each object info entry spans 19 words. */
                register uintptr_t index __asm__("$2") = offset + candidate;
                register uintptr_t base __asm__("$3");
                __asm__ ("" : "=r"(index) : "0"(index));
                index = index * 4 - candidate;
                base = (uintptr_t)objects;
                __asm__ ("" : "=r"(index), "=r"(base) : "0"(index), "1"(base));
                index = index * 4 + base;
                __asm__ ("" : "=r"(index) : "0"(index));
                if (((const ObjectInfo *)index)->type != 32) {
                    int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position,
                                                    (int32_t *)scratch.axis, 288, 967, targetPos);
                    if (RESULT_ONE(check)) {
                        finishAction = 119;
                        if (closest == unset || scratch.distance < closest) {
                            closest = scratch.distance;
                            scratch.selected = candidate;
                        }
                        goto next_candidate;
                    }
                    temp = scratch.action;
                    __asm__ ("" : "=r"(temp) : "0"(temp));
                }
            }
            if (temp != 20)
                goto next_candidate;
            {
                register int32_t oppositeYaw __asm__("$5");
                register const uint8_t *anim __asm__("$2") = READ_PTR(other, 8);
                register const uint8_t *matrix __asm__("$3");
                register uint8_t *view __asm__("$4");
                register int32_t y __asm__("$2");
                register int32_t z __asm__("$3");
                register int32_t axisZ __asm__("$4");
                register int32_t axisX __asm__("$5");
                __asm__ ("" : "=r"(anim) : "0"(anim));
                axisZ = scratch.axis[2];
                matrix = READ_PTR(anim, 12);
                axisX = scratch.axis[0];
                __asm__ ("" : "=r"(axisZ), "=r"(matrix), "=r"(axisX)
                            : "0"(axisZ), "1"(matrix), "2"(axisX));
                scratch.targetAxis[0] = READ_S16(matrix, 4);
                y = READ_S16(matrix, 10);
                scratch.targetAxis[1] = y;
                z = READ_S16(matrix, 16);
                __asm__ ("" : "=r"(z) : "0"(z));
                scratch.targetAxis[1] = -y;
                *(int32_t *)&scratch.targetAxis[2] = z;
                offset = ratan2(axisZ, axisX);
                oppositeYaw = ratan2(scratch.targetAxis[2], scratch.targetAxis[0]);
                if (gMultiPlayerFlag)
                    goto alternate;
                view = READ_PTR(gobj, 32);
                __asm__ ("" : "=r"(view) : "0"(view));
                if (!(READ_S16(READ_PTR(READ_PTR(view, 224), 0), 6) & 16) &&
                    READ_PTR(other, 16)[12] != 15 && !READ_I32(view, 516) &&
                    RESULT_ONE(READ_PTR(gobj, 16)[12])) {
                    int32_t difference = offset - oppositeYaw;
                    if (difference < 0)
                        difference = -difference;
                    if (difference < 750) {
                        int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position,
                                                        (int32_t *)scratch.axis, 224, 1536, targetPos);
                        temp = 1;
                        __asm__ ("" : "=r"(temp) : "0"(temp));
                        finishAction = 117;
                        if (check == temp) {
                            finishAction = 131;
                            READ_I32(state, 16) = candidate;
                        }
                        goto next_candidate;
                    }
                }
            }
alternate:
            range = gMultiPlayerFlag ? 160 : 224;
            {
                int check = TargetViewConeCheck(READ_S16(gobj, 2), scratch.origin.position, (int32_t *)scratch.axis,
                                                range, 739, targetPos);
                if (RESULT_ONE(check)) {
                    finishAction = 117;
                    if (closest == -1 || range < closest) {
                        closest = range;
                        scratch.selected = candidate;
                    }
                }
            }
        }
next_candidate:
        candidate = npcGetActive(-1, 5);
    } while (candidate >= 0);
    noCandidate = -1;
compare:
    __asm__ ("" : "=r"(noCandidate) : "0"(noCandidate));
    if (closest != noCandidate && *(volatile int32_t *)(state + 16) == noCandidate) {
        temp = *(volatile int32_t *)&scratch.selected;
        __asm__ ("" : "=r"(temp) : "0"(temp));
        READ_I32(state, 16) = temp;
    }
    if (READ_I32(state, 16) >= 0)
        READ_I32(state, 48) &= ~0x10000;
    CASRequestAction(READ_S16(gobj, 2), 6);
    CASRequestAction(READ_S16(gobj, 2), finishAction);
#undef READ_I32
#undef READ_S16
#undef READ_PTR
#undef RESULT_ONE
}

/* PlayerKnifeTaserCAS: SYPHON.MAP name (SF2 0x8003D89C, 360 bytes; SF3 384). Knife / taser hit step for gobj 'id':
 * on event 119 (taser) fires the gun flash and the taser sound; if the player has a target, damages it (taser: -2 with
 * type 89 and sound 40; knife: 32767 with type 121, sound 8 on event 117 else 9, and in multiplayer counts the hit
 * in the player's record), otherwise plays the weapon's miss sound. */
void PlayerKnifeTaserCAS(int16_t id, int32_t event)
{
    extern SfAddress sf_taser_flash_8012F8F0;
    extern uint8_t gWeaponInfo[];
    extern void EGSAnimGunFlash2(SfAddress anim, int32_t kind, SfAddress flash);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t volume, int32_t *position);
    extern void DamageGOBJ(int32_t source, int32_t weapon, int16_t target, int16_t damage, int16_t type);
    extern void NPCSoundGobj(int32_t sound, int32_t gobj, int32_t *position, int32_t volume);
    uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
    uint8_t *info = *(uint8_t **)(gobj + 32);

    if (event == 119) {
        EGSAnimGunFlash2(*(SfAddress *)(gobj + 8), 3, sf_taser_flash_8012F8F0);
        SysPlaySong(1, 13, 0, 0);
    }
    if (*(int32_t *)(info + 20) != -1) {
        if (event == 119) {
            DamageGOBJ(id, id, *(int32_t *)(info + 20), -2, 89);
            SysPlaySong(1, 40, 0, 0);
        } else {
            if (gMultiPlayerFlag)
                (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 32) + 1324) + 24))++;
            DamageGOBJ(id, id, *(int32_t *)(info + 20), 32767, 121);
            if (event == 117)
                SysPlaySong(1, 8, 0, 0);
            else
                SysPlaySong(1, 9, 0, 0);
        }
    } else {
        NPCSoundGobj(2, id, 0, *(int16_t *)(gWeaponInfo + *(int32_t *)(*(uint8_t **)(gobj + 32) + 204) * 36 + 20));
    }
}

/* Bulk sweep round 35: MAIN routines authored from the retail control flow. Each is compiled with
 * gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest records any
 * assembler flags. */

/* sf_func_8003E1E0: Knife/taser CAS follow-up. When the actor has a live target that is not
 * suppressed, it copies both positions into a line-of-sight query and either drops the target
 * (state 0x10 = -1) or, for an unaware NPC, forces its awareness and flags it. It then marks the
 * state and, for each active player (two in multiplayer), computes the yaw difference to the camera
 * target and writes a +/-20 camera or object nudge, using the D_8011F0DC/D_8011F668 timer.
 * The GNU statement expressions keep the LOS query and yaw vectors in reusable temporary stack
 * slots, as retail does; they emit no extra instructions. */
void sf_func_8003E1E0(uint8_t *gobj)
{
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        void *target;
        int32_t pad_10[3];
        int32_t clear_1c[6];
    } LOSInfo;
    typedef struct { int32_t v[4]; } Vec4;
    typedef struct { uint8_t *gobj_00; uint8_t pad_04[1368]; } Player;
    extern int32_t D_8011F940;
    extern uint8_t *D_801357FC;
    extern int16_t D_8011F960;
    extern int32_t D_8011F668;
    extern uint8_t D_8011F6D0;
    extern int32_t D_8011F0DC;
    extern Player D_8012A574[];
    extern int32_t _LOSPoint2Point(LOSInfo *los);
    extern void npcForceAwarenessLevel(uint8_t *gobj, int32_t level);
    int32_t player = 0;
    int32_t i = 0;
    uint8_t *info = *(uint8_t **)(gobj + 0x20);
    uint8_t *state = info + 4;
    int32_t id = *(int32_t *)(info + 0x14);
    Vec4 from;
    Vec4 to;

    if (id != -1 && !(*(int32_t *)(info + 0x34) & 0x10000)) {
        uint8_t *obj = (uint8_t *)(uintptr_t)gGobjArray[id];

        from = **(Vec4 **)(gobj + 0xc);
        to = **(Vec4 **)(obj + 0xc);
        ({ LOSInfo los;
        los.from = from.v;
        los.to = to.v;
        los.source = gobj;
        los.target = 0;
        los.clear_1c[0] = 0;
        los.clear_1c[1] = 0;
        los.clear_1c[2] = 0;
        los.clear_1c[3] = 0;
        los.clear_1c[4] = 0;
        los.clear_1c[5] = 0;
        _LOSPoint2Point(&los); });
        if ((D_8011F940 == 0 && *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0x204) != 0)
            || (*(int32_t *)(D_801357FC + 0x48) != *(int32_t *)(obj + 8)
                && *(uint32_t *)(D_801357FC + 4) < (uint32_t)D_8011F960)) {
            *(int32_t *)(state + 0x10) = -1;
        } else if (obj[0x26] == 2 && *(int16_t *)(*(uint8_t **)(obj + 0x18) + 8) != 0x7fff) {
            npcForceAwarenessLevel(obj, 0);
            *(int32_t *)(*(uint8_t **)(obj + 0x1c) + 0xc) |= 0x1000;
        }
    }
    *(int32_t *)(state + 0x30) |= 0x10000;
    do {
        uint8_t *pl;
        uint8_t *type;
        int32_t value;

        if (gMultiPlayerFlag) {
            if (i == 0) {
                player = gobj == D_8012A574[0].gobj_00 ? 0 : gobj == D_8012A574[1].gobj_00 ? 1 : -1;
            } else {
                if (player == 0) {
                    player = 1;
                } else {
                    player = 0;
                }
            }
        }
        pl = D_8012A574[player].gobj_00;
        type = *(uint8_t **)(pl + 0x10);
        value = -1;
        if ((*(int32_t *)(type + 8) & 0x80) || type[0xc] == 8) {
            int32_t d;

            ({ int32_t *out = &d; Vec4 a; Vec4 b;
                a = *(Vec4 *)(*(uint8_t **)(pl + 0xc) + 0x80);
                b = *(Vec4 *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x20) + 0xe0) + 0x40);
                *out = (-b.v[1] + a.v[1]) & 0xfff;
                if (*out > 0x800) {
                    *out -= 0x1000;
                }
                *out = abs(*out); });
            if ((d < 1100 && (*(uint8_t **)(pl + 0x10))[0xc] == 8)
                || (d > 1100 && (*(uint8_t **)(pl + 0x10))[0xc] != 8)) {
                value = -20;
            } else {
                D_8011F0DC = D_8011F668;
                value = 20;
            }
        } else if (type[0xc] == 5 || type[0xc] == 10) {
            if ((uint32_t)(D_8011F668 - D_8011F0DC) < 5) {
                value = 20;
            }
        } else {
            if (D_8011F6D0) {
                value = -20;
            }
            D_8011F0DC = 0;
        }
        if (value != -1) {
            uint8_t *cam = **(uint8_t ***)(*(uint8_t **)(gobj + 0x20) + 0xe0);
            if (*(uint8_t **)(pl + 8) == *(uint8_t **)(cam + 0x9c)) {
                *(int16_t *)(cam + 0x1a2) = value;
            } else {
                (*(uint8_t **)(pl + 8))[0x16] = value;
            }
        }
        i++;
    } while (gMultiPlayerFlag && i != 2);
}

/* PlayerKnifeCASAnimCB: SYPHON.MAP name (SF2 0x8003DA04, 80 bytes; SF3 324). CAS callback for the knife/taser
 * animations: on event 117/119 with no parameter, turns the player toward its current target (offset between the two
 * gobj positions at +12) unless the info word +516 is set; on event 117 with parameter other than 2 plays song 7;
 * otherwise runs PlayerKnifeTaserCAS for the gobj and event. */
void PlayerKnifeCASAnimCB(int16_t id, int32_t event, int32_t param)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfKnifeVec;
    extern void SysPlaySong(int32_t a, int32_t song, int32_t c, int32_t d);
    extern void PlayerKnifeTaserCAS(int16_t id, int32_t event);
    if ((event == 117 || event == 119) && param == 0) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[id];
        uint8_t *info = *(uint8_t **)(gobj + 32);
        int32_t target = *(int32_t *)(info + 20);

        if (target != -1 && *(int32_t *)(info + 516) == 0) {
            SfKnifeVec a;
            SfKnifeVec b;
            SfKnifeVec d;
            uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[target];

            a = **(SfKnifeVec **)(gobj + 12);
            b = **(SfKnifeVec **)(other + 12);
            d.vx = b.vx - a.vx;
            d.vy = b.vy - a.vy;
            d.vz = b.vz - a.vz;
            MovementGobjRegisterCharacterFacing(gobj, (const SfOffset4 *)&d);
        }
    } else if (event == 117 && param != 2) {
        SysPlaySong(1, 7, 0, 0);
    } else {
        PlayerKnifeTaserCAS(id, event);
    }
}
