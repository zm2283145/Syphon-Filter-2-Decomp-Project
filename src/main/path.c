#include "sf/recovered.h"

int32_t PhysicsGobjBasicInit(uint8_t *gobj, uint32_t parameter, uint32_t mode)
{
    struct SfPhysicsBasic {
        uint8_t unknown_00[0x104];
        unsigned int flags_low : 9;
        unsigned int basic_mode : 1;
        unsigned int flags_high : 22;
        uint8_t unknown_108[0x18];
        uint32_t parameter_120;
    } *physics;
    if (gobj != 0) {
        physics = *(struct SfPhysicsBasic **)(gobj + 12);
        if (physics != 0)
            goto initialize_state;
    }
    return 0;

initialize_state:
    physics->parameter_120 = parameter;
    (*(struct SfPhysicsBasic **)(gobj + 12))->basic_mode = mode;
    return 1;
}

int PhysicsGobjUpdate(char *gobj)
{
    extern int gPhysicsGravityAcceleration[];
    char *physics;
    if (gobj == 0)
        return 0;
    physics = *(char **)(gobj + 12);
    if (physics == 0)
        return 0;
    if (*(int *)(physics + 0x15c) == 0)
        return 0;
    if (*(int *)(physics + 0x104) & 0x200) {
        *(int *)(*(char **)(gobj + 12) + 0x70) += gPhysicsGravityAcceleration[0];
        *(int *)(*(char **)(gobj + 12) + 0x74) += gPhysicsGravityAcceleration[1];
        *(int *)(*(char **)(gobj + 12) + 0x78) += gPhysicsGravityAcceleration[2];
    }
    return 1;
}

void PhysicsGobjRegisterForce(uint8_t *gobj, int *force)
{
    int v[3];
    int *p;
    int mass;
    if (!gobj || !*(uint8_t **)(gobj + 12))
        return;
    mass = *(int *)(*(uint8_t **)(gobj + 12) + 288);
    if (mass <= 0)
        return;
    if (mass != 4096) {
        p = v;
        p[0] = EGSMathFIXDiv(force[0], mass);
        p[1] = EGSMathFIXDiv(force[1], mass);
        p[2] = EGSMathFIXDiv(force[2], mass);
        *(int *)(*(uint8_t **)(gobj + 12) + 112) += v[0];
        *(int *)(*(uint8_t **)(gobj + 12) + 116) += v[1];
        *(int *)(*(uint8_t **)(gobj + 12) + 120) += v[2];
    } else {
        *(int *)(*(uint8_t **)(gobj + 12) + 112) += force[0];
        *(int *)(*(uint8_t **)(gobj + 12) + 116) += force[1];
        *(int *)(*(uint8_t **)(gobj + 12) + 120) += force[2];
    }
}

void PhysicsGobjTriggerRotation(uint8_t *gobj, int32_t *a, int32_t *b, int32_t scale)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    extern void OuterProduct12(int32_t *a, int32_t *b, Vec *out);
    extern int32_t SquareRoot12(int32_t value);
    extern int32_t ratan2(int32_t y, int32_t x);
    Vec axis;
    Vec rot;
    struct { int32_t x, y, z, pad[3]; } t;
    int32_t m;
    int32_t one;
    int32_t dot;
    int32_t sq;
    int32_t ang;
    uint8_t *info;

    OuterProduct12(a, b, &axis);
    GTEMath_VectorNormal((uint32_t *)&axis, (uint32_t *)&axis);
    dot = EGSMathFIXMul(a[0], b[0]) + EGSMathFIXMul(a[1], b[1]) + EGSMathFIXMul(a[2], b[2]);
    t.x = dot;
    t.z = dot;
    one = 4096;
    if (dot > one)
        t.z = one;
    else if (dot < -4096)
        t.z = -4096;
    else
        t.z = dot;
    sq = t.z * t.z / 4096;
    m = 4096;
    if (sq < 4096)
        m = sq;
    ang = ratan2(SquareRoot12(4096 - m), t.z);
    rot.x = axis.x * ang;
    rot.y = axis.y * ang;
    rot.z = axis.z * ang;
    rot.x = EGSMathFIXMul(rot.x, scale);
    rot.y = EGSMathFIXMul(rot.y, scale);
    rot.z = EGSMathFIXMul(rot.z, scale);
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 240) += rot.x;
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 244) += rot.y;
    info = *(uint8_t **)(gobj + 12);
    *(int32_t *)(info + 248) += rot.z;
}

void PhysicsGobjDampenRotation(const uint8_t *object, uint32_t coefficient)
{
    register const uint8_t *owner __asm__("$17") = object;
    register uint32_t factor __asm__("$16");
    uint32_t sum[3];
    uint32_t change[3];
    register const uint8_t *first __asm__("$2");
    register const uint8_t *input __asm__("$3");
    register uint8_t *output __asm__("$4");
    first = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[0] = *(const uint32_t *)(first + 0xe0)
        + *(const uint32_t *)(first + 0xf0);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[1] = *(const uint32_t *)(input + 0xe4)
        + *(const uint32_t *)(input + 0xf4);
    input = (const uint8_t *)(uintptr_t)
        *(const volatile SfAddress *)(owner + 0x0c);
    sum[2] = *(const uint32_t *)(input + 0xe8)
        + *(const uint32_t *)(input + 0xf8);
    factor = 0u - coefficient;
    change[0] = (uint32_t)EGSMathFIXMul((int32_t)sum[0], (int32_t)factor);
    change[1] = (uint32_t)EGSMathFIXMul((int32_t)sum[1], (int32_t)factor);
    change[2] = (uint32_t)EGSMathFIXMul((int32_t)sum[2], (int32_t)factor);
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf0) += change[0];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf4) += change[1];
    output = (uint8_t *)(uintptr_t)*(const volatile SfAddress *)(owner + 0x0c);
    *(uint32_t *)(output + 0xf8) += change[2];
}

/* PathGetVelocity: SYPHON.MAP name (port of SF3's match). Velocity of the path object's level path (path id at +2). */
int32_t PathGetVelocity(uint8_t *path)
{
    typedef struct { int16_t x, y, z, unknown_06; } SfPathPoint8;
    typedef struct { int32_t count; SfPathPoint8 *points; } SfPathInfoView;
    extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);    int32_t velocity;
    SfPathInfoView *info = 0;

    LevelGetPathInfo(*(int16_t *)(path + 2), &velocity, &info);
    return velocity;
}

/* PathGetNumPoints: SYPHON.MAP name (port of SF3's match). Point count of the path object's level path. */
int32_t PathGetNumPoints(uint8_t *path)
{
    typedef struct { int16_t x, y, z, unknown_06; } SfPathPoint8;
    typedef struct { int32_t count; SfPathPoint8 *points; } SfPathInfoView;
    extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);    int32_t velocity;
    SfPathInfoView *info = 0;

    LevelGetPathInfo(*(int16_t *)(path + 2), &velocity, &info);
    return info->count;
}

/* PathGetPoint: SYPHON.MAP name (port of SF3's match). Copies path point 'point' (int16 x/y/z) to position. */
void PathGetPoint(uint8_t *path, int32_t point, int32_t *position)
{
    typedef struct { int16_t x, y, z, unknown_06; } SfPathPoint8;
    typedef struct { int32_t count; SfPathPoint8 *points; } SfPathInfoView;
    extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);    int32_t velocity;
    SfPathInfoView *info = 0;
    SfPathInfoView *found;

    LevelGetPathInfo(*(int16_t *)(path + 2), &velocity, &info);
    found = info;
    position[0] = found->points[point].x;
    position[1] = found->points[point].y;
    position[2] = found->points[point].z;
}

void PathSetPositionToPoint(char *path, int point)
{
    extern void PathGetPoint(char *, int, uint32_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    uint32_t position[4];
    SfFrame *frame = *(SfFrame **)(*(char **)(path + 8) + 12);
    PathGetPoint(path, point, position);
    EGSFrameSetPosition(frame, 0, position);
    EGSFrameUpdateHierarchy(frame);
}

int32_t PathObjectIsAtClosestPoint(uint8_t *path, uint8_t *object, int16_t first, int16_t second, uint8_t fallback)
{
#define PATH_DISTANCE(from, to) ({ int32_t to_ = (to), from_ = (from), d_; if (from_ < to_) d_ = to_ - from_; else d_ = from_ - to_; d_; })
    extern void PathGetPoint(uint8_t *path, int16_t index, int32_t *point);
    int32_t here[4], point_a[4], point_b[4], there[4];
    int32_t d1, d2, d3, d4;
    SfFrame *frame = *(SfFrame **)(*(uint8_t **)(path + 8) + 12);

    here[0] = frame->x_14;
    here[1] = frame->y_18;
    here[2] = frame->z_1c;
    here[1] = -here[1];
    PathGetPoint(path, first, point_a);
    PathGetPoint(path, second, point_b);
    if (here[1] != point_a[1] && here[1] != point_b[1])
        return fallback;
    frame = *(SfFrame **)(*(uint8_t **)(object + 8) + 12);
    there[0] = frame->x_14;
    there[1] = frame->y_18;
    there[2] = frame->z_1c;
    there[1] = -there[1];
    d1 = PATH_DISTANCE(here[1], point_a[1]);
    d2 = PATH_DISTANCE(here[1], point_b[1]);
    d3 = PATH_DISTANCE(there[1], point_a[1]);
    d4 = PATH_DISTANCE(there[1], point_b[1]);
    return (d1 >= d2) != (d3 < d4);
#undef PATH_DISTANCE
}

/* Adapted under MIT from Syphon-Filter-3-Decomp-Project, src/recovered/path_handle_ex.c
 * at 38a8eff9b3f130c800bd268c2ee981f5769d47bf, with SF2 retail bindings. */
int32_t PathHandleEx(uint8_t *object, int32_t unused, int32_t updateOrientation, int32_t endMode,
                     int32_t first, int32_t last, uint8_t *endResult)
{
    typedef struct {
        int16_t x, y, z, pad;
    } PathPoint;

    typedef struct {
        int32_t count;
        PathPoint *points;
    } PathInfo;

    typedef struct {
        uint8_t pad_000[0x124];
        int32_t index;
        int32_t ticks;
        int32_t reverse;
        uint8_t pad_130[0x10];
        int32_t speed;
        int32_t delta[3];
    } PathState;
    extern int32_t LevelGetPathInfo(int32_t id, int32_t *mode, PathInfo **info);
    extern int32_t EGSGeometryINT_GetDistancePointToPoint(uint32_t *a, uint32_t *b, int32_t *out);
    extern void PathSetPositionToPoint(uint8_t *object, int32_t point);
    extern int32_t EGSFrameSetOrientation(void *frame, void *relative, int32_t *direction, int32_t roll);
    extern void GameSysRequestMove(int32_t object);
    uint32_t position[4];
    uint32_t target[4];
    uint32_t normalized[4];
    int32_t speed;
    PathInfo *info;
    SfAddress frame;
    int32_t distance;
    PathState *path;
    const volatile int32_t *targetIndex;
    register int32_t firstIndex __asm__("$6");
    register int32_t lastIndex __asm__("$5");
    register int32_t firstShort __asm__("$3");
    register int32_t firstMask __asm__("$2");
    register int32_t lastCount __asm__("$2");
    register int32_t lastShift __asm__("$2");
    register int32_t noIndex __asm__("$4");
    register int32_t firstArgument __asm__("$20");
    register int32_t lastArgument __asm__("$21");
    register uint8_t *reachedEnd __asm__("$19");
    register int32_t *speedOut __asm__("$5");
    register int32_t pathId __asm__("$4");
    const SfAnim *anim;

    speedOut = &speed;
    __asm__ ("" : "=r"(speedOut) : "0"(speedOut));
    pathId = *(int16_t *)(object + 2);
    __asm__ ("" : "=r"(pathId) : "0"(pathId), "r"(speedOut) : "memory");
    firstArgument = *(volatile int32_t *)&first;
    lastArgument = *(volatile int32_t *)&last;
    reachedEnd = *(uint8_t *volatile *)&endResult;
    __asm__ volatile ("" : "=r"(firstArgument), "=r"(lastArgument), "=r"(reachedEnd)
                      : "0"(firstArgument), "1"(lastArgument), "2"(reachedEnd) : "memory");
    info = 0;
    frame = 0;
    path = *(PathState **)(object + 12);
    targetIndex = &path->index;
    LevelGetPathInfo(pathId, speedOut, &info);
    anim = *(const SfAnim **)(object + 8);
    speed = path->speed;
    if (EGSAnimGetFrame(anim, &frame) != 0)
        return 0;
    if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, position) != 0)
        return 0;

    target[0] = info->points[*targetIndex].x;
    target[1] = info->points[*targetIndex].y;
    target[2] = info->points[*targetIndex].z;
    EGSGeometryINT_GetDistancePointToPoint(position, target, &distance);
    __asm__ ("" : "=r"(firstArgument), "=r"(lastArgument) : "0"(firstArgument), "1"(lastArgument));
    firstShort = (int16_t)firstArgument;
    __asm__ ("" : "=r"(firstShort) : "0"(firstShort));
    noIndex = -1;
    __asm__ volatile ("" : "=r"(noIndex), "=r"(firstShort) : "0"(noIndex), "1"(firstShort));
    firstMask = -(firstShort != -1);
    __asm__ ("" : "=r"(firstMask) : "0"(firstMask), "r"(noIndex));
    firstIndex = firstShort & firstMask;
    __asm__ ("" : "=r"(firstIndex) : "0"(firstIndex));
    lastShift = (uint32_t)lastArgument << 16;
    __asm__ ("" : "=r"(lastShift) : "0"(lastShift));
    lastIndex = lastShift >> 16;
    __asm__ ("" : "=r"(lastIndex), "=r"(noIndex) : "0"(lastIndex), "1"(noIndex));
    *reachedEnd = 0;
    if (lastIndex == noIndex) {
        lastCount = info->count;
        __asm__ ("" : "=r"(lastCount) : "0"(lastCount));
        lastIndex = lastCount - 1;
    }

    if (distance <= speed) {
        int32_t index;
        path->ticks = 0;
        if (endMode == 0) {
            if (!path->reverse) {
                index = path->index + 1;
                path->index = index;
                if (index > lastIndex) {
                    *reachedEnd = 1;
                    path->index = lastIndex;
                    path->reverse = 1;
                }
            } else {
                index = path->index - 1;
                path->index = index;
                if (index < firstIndex) {
                    *reachedEnd = 1;
                    path->index = firstIndex;
                    path->reverse = 0;
                }
            }
        } else {
            register int32_t pastEnd __asm__("$2");
            if (!path->reverse) {
                index = path->index + 1;
                path->index = index;
                __asm__ ("" : "=r"(index) : "0"(index) : "memory");
                pastEnd = index > lastIndex;
                __asm__ ("" : "=r"(pastEnd) : "0"(pastEnd));
                if (pastEnd) {
                    *reachedEnd = 1;
                    path->index = firstIndex;
                    if (endMode != 2)
                        goto success;
                    PathSetPositionToPoint(object, firstIndex);
                    return 1;
                }
            } else {
                index = path->index - 1;
                path->index = index;
                __asm__ ("" : "=r"(index) : "0"(index) : "memory");
                pastEnd = index < firstIndex;
                __asm__ ("" : "=r"(pastEnd) : "0"(pastEnd));
                if (pastEnd) {
                    *reachedEnd = 1;
                    path->index = lastIndex;
                    if (endMode != 2)
                        goto success;
                    PathSetPositionToPoint(object, lastIndex);
                    return 1;
                }
            }
            if (EGSFrameGetPosition((const SfFrame *)(uintptr_t)frame, 0, position) != 0)
                return 0;
        }
        EGSGeometryINT_GetDistancePointToPoint(position, target, &distance);
    } else {
        ++path->ticks;
    }

    if (*reachedEnd) {
        path->delta[0] = target[0] - position[0];
        path->delta[1] = target[1] - position[1];
        path->delta[2] = target[2] - position[2];
    } else {
        normalized[0] = target[0] - position[0];
        normalized[1] = target[1] - position[1];
        normalized[2] = target[2] - position[2];
        GTEMath_VectorNormal(normalized, normalized);
#define SCALE_AXIS(i) do { \
        register int32_t measured __asm__("$2") = distance; \
        register int32_t limit __asm__("$3") = speed; \
        register int32_t factor __asm__("$5"); \
        __asm__ ("" : "=r"(measured), "=r"(limit) : "0"(measured), "1"(limit)); \
        factor = measured; \
        __asm__ ("" : "=r"(factor) : "0"(factor)); \
        if (limit < factor) \
            factor = limit; \
        path->delta[i] = EGSMathFIXMul(normalized[i], factor); \
    } while (0)
        SCALE_AXIS(0);
        SCALE_AXIS(1);
        SCALE_AXIS(2);
#undef SCALE_AXIS
    }
    if (path->delta[0] || path->delta[1] || path->delta[2]) {
        if (updateOrientation == 2)
            EGSFrameSetOrientation(*(void **)(*(uint8_t **)(object + 8) + 12), 0, path->delta, 0);
        GameSysRequestMove((int32_t)(uintptr_t)object);
    }
success:
    return 1;
}
