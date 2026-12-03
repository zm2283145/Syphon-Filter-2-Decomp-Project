#include "sf/recovered.h"

int32_t _LOSPointAlongDirection(void *los_arg)
{
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        void *target;
        int32_t *direction;
        void *opaque_14;
        int32_t distance;
    } LOSInfo;
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t _LOSPoint2Point(LOSInfo *los);
    LOSInfo *los = los_arg;
    int32_t end[3];
    int32_t delta[3];
    int32_t *p = delta;

    p[0] = EGSMathFIXMul(los->direction[0], los->distance);
    p[1] = EGSMathFIXMul(los->direction[1], los->distance);
    p[2] = EGSMathFIXMul(los->direction[2], los->distance);
    end[0] = los->from[0] + delta[0];
    end[1] = los->from[1] + delta[1];
    end[2] = los->from[2] + delta[2];
    los->to = end;
    return (uint8_t)_LOSPoint2Point(los);
}
