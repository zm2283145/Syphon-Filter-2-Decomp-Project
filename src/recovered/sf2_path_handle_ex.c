#include "sf/recovered.h"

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
