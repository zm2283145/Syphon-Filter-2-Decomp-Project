#include "sf/recovered.h"

/* Follow a path segment, damping pitch and reporting approach and stop.
 * Register bindings and empty barriers preserve the PSY-Q scheduling.
 * $s7 is the heap module base and stays reserved across all calls. */
int32_t OBJ_VEH_1358(uint8_t *object, int32_t kind, uint32_t options, void *unused,
                     int32_t mode, int32_t action, int32_t startIndex, int32_t endIndex,
                     uint8_t *reached, uint8_t *done, int32_t threshold)
{
    typedef struct { int16_t x, y, z, pad; } Point;
    typedef struct { int32_t count; Point *points; } Path;
    typedef struct { int16_t x, y, z, pad; } Angles;
    typedef SfSpVec Vec;
    extern int32_t LevelGetPathInfo(int32_t, int32_t *, Path **);
    extern int32_t EGSMath_VectorModulus(void *, int32_t *);
    extern void OBJ_VEH_1308(uint8_t *, int32_t, int32_t);
    extern void EGSGeometryFIX_VectorGetAngleFromXZPlane(Vec *, Vec *);
    extern void RotMatrixYXZ(Angles *, SfSpMatrix *);
    extern void EGSGeometry_PointProjectOnPlane(Vec *, SfSpPlane *, Vec *);
    extern void EGSFrameSetRotationMatrix(void *, void *, SfSpMatrix *);
    extern void GameSysRequestMove(uint8_t *);
    extern void PathSetPositionToPoint(uint8_t *, int32_t);
    Vec start, end, unit, angles;
    SfSpMatrix matrix;
    Vec position, size;
    struct { int32_t count; Path *path; } pathInfo;
#define path pathInfo.path
#define countOut pathInfo.count
    Vec initial, distance;
    struct { int32_t along, pad; } projection;
#define along projection.along
    Vec velocity;
    struct { int32_t speed, pad; } magnitude;
#define speed magnitude.speed
    Vec front;
    struct { int32_t dot, pad; } alignment;
#define dot alignment.dot
    union { Vec projected; struct { Angles rotation, temp; } angle; } output;
    SfSpPlane plane;
    Vec delta;
    struct { int32_t kind, pad; } saved;
#define pathKind saved.kind
    int32_t from;
    int32_t divisor;
    register int32_t first __asm__("$16") = startIndex;
    register int32_t last __asm__("$17") = endIndex;
    register uint8_t *obj __asm__("$18") = object;
    uint32_t flags = options;
    register uint8_t *movement __asm__("$21");
    register uint8_t *frame __asm__("$20");
    uint8_t fast;
    uint8_t reverse;
    int32_t to;
    int32_t cutoff;
    int32_t next;
    int32_t accel;
    int32_t x, y, z, offset, sizeY, ticks;
    int32_t limit;
    Vec *bounds;
#define PTR(p,n) (*(uint8_t **)((p)+(n)))
#define W(p,n) (*(int32_t *)((p)+(n)))
#define S(p,n) (*(int16_t *)((p)+(n)))
#define V(p,n) (*(Vec *)((p)+(n)))
#define MOVE PTR(obj, 12)
#define GEAR ((*(uint32_t *)(obj+4) & 0xff0000) >> 16)
#define SET_GEAR(v) (*(uint32_t *)(obj+4) = (*(uint32_t *)(obj+4) & ~0xff0000u) | (((v)<<16)&0xff0000u))
#define GETPOS(v) do {                                \
    (v).x = W(frame, 20);                             \
    (v).y = W(frame, 24);                             \
    __asm__ volatile("" : : "m"((v).y));              \
    (v).z = W(frame, 28);                             \
    (v).y = -(v).y;                                   \
} while(0)
#define SIGN(v) ((v)>0 ? 1 : (v)>>31)
    __asm__("" : : "r"(first));
    __asm__("" : : "r"(flags), "r"(obj));
    fast = 0;
    pathKind = kind;

    path = 0;
    movement = MOVE;
    if (sf2_level_index[0] != 18)
        fast = sf2_level_index[0] != 2 && sf2_level_index[0] != 3;
    LevelGetPathInfo(S(obj, 2), &countOut, &path);
    {
        register int32_t index __asm__("$3") = (int16_t)first;
        register int32_t mask __asm__("$2");
        int32_t missing;
        __asm__("" : "=r"(index) : "0"(index));
        missing = -1;
        __asm__("" : "=r"(index), "=r"(missing) : "0"(index), "1"(missing));
        mask = -(index != -1);
        __asm__("" : "=r"(mask) : "0"(mask), "r"(missing));
        index &= mask;
        __asm__("" : "=r"(index) : "0"(index));
        {
            register int32_t shifted __asm__("$2") = (uint32_t)last << 16;
            __asm__("" : "=r"(shifted), "=r"(index) : "0"(shifted), "1"(index));
            from = index;
            {
                register uint8_t *anim __asm__("$3") = PTR(obj,8);
                __asm__("" : "=r"(anim), "=r"(shifted) : "0"(anim), "1"(shifted));
                frame = PTR(anim,12);
            }
            shifted >>= 16;
            __asm__("" : "=r"(shifted), "=r"(missing) : "0"(shifted), "1"(missing));
            to = shifted == missing ? path->count - 1 : shifted;
        }
    }
    if (W(movement,0x124) == from) {
        GETPOS(initial);
        W(MOVE,0x80) = 0;
        W(MOVE,0x84) = 0;
        W(MOVE,0x88) = 0;
        W(movement,0x124)++;
    }
    {
        register int32_t firstX __asm__("$2") = W(frame,20);
        register Path *route __asm__("$5") = path;
        __asm__("" : "=r"(route), "=r"(firstX) : "0"(route), "1"(firstX));
        position.x = firstX;
        position.y = W(frame,24);
        __asm__ volatile("" : : "m"(position.y));
        position.z = W(frame,28);
        position.y = -position.y;
        end.x = route->points[to].x;
        end.y = route->points[to].y;
        end.z = route->points[to].z;
        start.x = route->points[from].x;
        start.y = route->points[from].y;
        start.z = route->points[from].z;
    }
    unit.x = end.x - start.x;
    unit.y = end.y - start.y;
    unit.z = end.z - start.z;
    GTEMath_VectorNormal((uint32_t *)&unit, (uint32_t *)&unit);
    distance.x = end.x - position.x;
    distance.y = end.y - position.y;
    distance.z = end.z - position.z;
    x = EGSMathFIXMul(distance.x, unit.x);
    y = EGSMathFIXMul(distance.y, unit.y);
    z = EGSMathFIXMul(distance.z, unit.z);

    bounds = *(Vec **)(PTR(obj,8)+16);
    size.x = bounds[1].x - bounds[0].x;
    size.y = bounds[1].y - bounds[0].y;
    size.z = bounds[1].z - bounds[0].z;
    along = x+y+z;
    limit = W(movement,0x140) << 12;
    velocity = V(MOVE,0x70);
    EGSMath_VectorModulus(&velocity,&speed);
    __asm__("" : : "r"(flags));
    if (!fast) {
        register int32_t scale __asm__("$2") = 11;
        __asm__("" : "=r"(scale) : "0"(scale));
        __asm__("" : : "r"(flags) : "$19", "$22");
        scale = limit * scale;
        divisor = 12;
        cutoff = scale / 8192;
    } else {
        divisor = 1;
        cutoff = 0;
    }

    __asm__("" : : "r"(flags));
    if ((along < cutoff || along <= 0) && action != 2) {
        uint32_t gear;

        next = speed - (W(movement,0x140)<<12)/divisor;
        {
            int32_t clamped = speed;
            if (next < clamped)
                clamped = next;
            next = clamped;
        }
        {
            register int32_t positive __asm__("$2") = next > 0;
            __asm__("" : "=r"(positive) : "0"(positive));
            next &= -positive;
        }
        accel = next - speed;
        gear = GEAR;
        if (gear) {
            if (gear==3)
                OBJ_VEH_1308(obj,pathKind,flags);
            {
                register uint32_t old __asm__("$3") = *(uint32_t *)(obj+4);
                register uint32_t clear __asm__("$5") = ~0xff0000u;
                register uint32_t lowered __asm__("$2") = old & 0xff0000u;
                old &= clear;
                lowered = (lowered - 0x10000) & 0xff0000u;
                old |= lowered;
                *(uint32_t *)(obj+4) = old;
            }
        }
    } else {
        int32_t top = W(movement,0x140) << 12;
        accel = top - speed;
        if (flags & 2) {
            register int32_t requested __asm__("$3") = accel;
            __asm__("" : "=r"(requested) : "0"(requested));
            if (top < requested)
                requested = top;
            accel = requested;
        } else {
            register int32_t requested __asm__("$5") = accel;
            __asm__("" : "=r"(requested) : "0"(requested));
            if (top/60 < requested)
                requested = top/60;
            accel = requested;
        }
        next = speed + accel;
        if (!(obj[0] & 128)) {
            if (GEAR<16 && !(flags&4)) {
                uint32_t raised = GEAR+1;
                SET_GEAR(raised);
                if (GEAR==16)
                    obj[0] |= 128;
            }
        } else if (GEAR >= 4) {
            uint32_t lowered = GEAR-1;
            SET_GEAR(lowered);
        }
    }
    {
        int32_t pitch, rate, previous, step;
        register int32_t signPitch __asm__("$3");
        register int32_t signRate __asm__("$2");
        int32_t force;
        rate = W(MOVE,0xa0);
        pitch = W(MOVE,0x80);
        front.x = S(frame,4);
        front.y = S(frame,10);
        front.z = S(frame,16);
        front.y = -front.y;
        dot = front.x*unit.x + front.y*unit.y + front.z*unit.z;
        reverse = dot < 0;

        force = (-7 * accel)/8;
        if (reverse)
            force = -force;
        __asm__("" : "=r"(force) : "0"(force) : "$5");
        force += -((pitch<<12)+rate+force)/4;
        previous = force;
        force += -(rate + force)/64;
        if (!force)
        {
            register int32_t sign __asm__("$2") = SIGN(previous);
            __asm__("" : "=r"(sign) : "0"(sign));
            force = sign;
        }
        rate = (W(MOVE,0xa0) += force);
        step = rate/4096;
        {
            register int32_t sign __asm__("$2") = SIGN(pitch);
            __asm__("" : "=r"(sign) : "0"(sign));
            signPitch = sign;
        }
        {
            register int32_t sign __asm__("$2") = SIGN(rate);
            __asm__("" : "=r"(sign) : "0"(sign));
            signRate = sign;
        }
        if (!step && pitch && signRate != signPitch)
            step = signRate;
        W(MOVE,0x80) += step;
    }
    angles.y = ratan2(unit.x, unit.z);
    EGSGeometryFIX_VectorGetAngleFromXZPlane(&unit,&angles);
    angles.z = 0;
    if (reverse)
        angles.y = -angles.y;
    angles.x = W(MOVE,0x80);
    memset(&output.angle.temp,0,8);
    output.angle.temp.x = angles.x;
    output.angle.temp.y = angles.y;
    output.angle.temp.z = angles.z;
    output.angle.rotation = output.angle.temp;
    RotMatrixYXZ(&output.angle.rotation,&matrix);
    V(MOVE,0xc0) = V(MOVE,0x80) = angles;
    {
        register int32_t largest __asm__("$3") = size.y;
        register int32_t depth __asm__("$4") = size.z;
        register int32_t width __asm__("$5") = size.x;
        __asm__("" : "=r"(largest), "=r"(depth), "=r"(width) : "0"(largest), "1"(depth), "2"(width));
        sizeY = width;
        if (largest < depth)
            largest = depth;
        if (sizeY < largest)
            sizeY = largest;
    }
    {
        register int32_t product __asm__("$2");
        if (rsin(angles.x)>=0) {
            product = sizeY * rsin(angles.x);
        } else {
            product = sizeY * -rsin(angles.x);
        }

        offset = product / 2;
    }
    offset /= 8;
    offset /= 4096;
    plane.point = position;
    plane.normal = unit;
    EGSGeometry_PointProjectOnPlane(&end,&plane,&output.projected);
    offset = output.projected.y + offset - position.y;
    delta.x = EGSMathFIXMul(unit.x,next);
    delta.y = EGSMathFIXMul(unit.y,next);
    delta.z = EGSMathFIXMul(unit.z,next);
    V(MOVE,0x70) = delta;
    delta.x /= 4096;
    delta.y /= 4096;
    delta.z /= 4096;
    delta.y = offset;
    V(movement,0x144) = delta;
    EGSFrameSetRotationMatrix(frame,0,&matrix);
    GameSysRequestMove(obj);
    *reached = 0;
    *done = 0;
    if (action==2 && along<=0) {
        *reached = 1;
        *done = 1;
        PathSetPositionToPoint(obj,from);
        return 1;
    }
    {
        int32_t top = W(movement,0x140)<<12;
        if (along > cutoff) {
            ticks = ((along-cutoff)<<12)/top;
            ticks += divisor;
        } else if (speed)
            ticks = ((along<<13)/speed)/4096 + 1;
        else
            ticks = 0;
    }
    if ((along<=cutoff && !speed) || threshold >= ticks)
        *reached = 1;
    if (along<=cutoff && !speed) {
        int32_t rate = W(MOVE,0xa0);
        if (rate<0) rate = -rate;
        if (rate<922) {
            int32_t pitch = W(MOVE,0x80);
            if (pitch<0) pitch = -pitch;
            if (pitch<2) {
                *done = 1;
                W(MOVE,0xa0) = 0;
                W(MOVE,0xa4) = 0;
                W(MOVE,0xa8) = 0;
            }
        }
    }
    return 1;
#undef pathKind
#undef countOut
#undef path
#undef along
#undef speed
#undef dot
#undef SIGN
#undef GETPOS
#undef SET_GEAR
#undef GEAR
#undef MOVE
#undef V
#undef S
#undef W
#undef PTR
}
