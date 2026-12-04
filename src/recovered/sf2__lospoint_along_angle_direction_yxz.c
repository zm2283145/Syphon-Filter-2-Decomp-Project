#include "sf/recovered.h"

/* _LOSPointAlongAngleDirectionYXZ: SYPHON.MAP name. Line-of-sight test along a direction given as YXZ angles: the unit
 * Z vector (sf_los_unit_z_8010A460, AUTHORED name) is rotated by the angles (+20), scaled by the distance (+24) and
 * added to the start point; the end point goes to +4, the target id (+12) is cleared to -1 and _LOSPoint2Point runs. */
int32_t _LOSPointAlongAngleDirectionYXZ(void *los_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfLosVec;
    typedef struct {
        int32_t *from;
        int32_t *to;
        void *source;
        int32_t target;
        int32_t *direction;
        void *angles;
        int32_t distance;
    } LOSInfo;
    extern const SfLosVec sf_los_unit_z_8010A460;
    extern int32_t EGSGeometry_VectorRotateYXZ(void *v, void *angles, void *out);
    extern int32_t EGSMathFIXMul(int32_t a, int32_t b);
    extern int32_t _LOSPoint2Point(LOSInfo *los);
#define los ((LOSInfo *)los_arg)
    int32_t end[4];
    SfLosVec dir = sf_los_unit_z_8010A460;
    int32_t *p = &dir.vx;

    EGSGeometry_VectorRotateYXZ(&dir, los->angles, &dir);
    p[0] = EGSMathFIXMul(dir.vx, los->distance);
    p[1] = EGSMathFIXMul(dir.vy, los->distance);
    p[2] = EGSMathFIXMul(dir.vz, los->distance);
    end[0] = los->from[0] + dir.vx;
    end[1] = los->from[1] + dir.vy;
    end[2] = los->from[2] + dir.vz;
    los->to = end;
    los->target = -1;
    return (uint8_t)_LOSPoint2Point(los);
#undef los
}