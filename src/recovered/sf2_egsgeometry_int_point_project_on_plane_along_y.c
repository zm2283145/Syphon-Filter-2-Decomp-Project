#include "sf/recovered.h"

/* EGSGeometryINT_PointProjectOnPlaneAlongY: SYPHON.MAP name (ported from the SF3 main-a match) (follows
 * EGSGeometryINT_PointProjectOnFacePlaneAlongZ; 320 bytes in both games). Builds two in-plane edge vectors from the
 * plane normal's dominant axis and projects point onto the plane (origin, normal) with
 * iEGSGeometryINT_PointProjectOnPlaneAlongY (abs via __builtin_abs reproduces the in-place negate). EGSPlane layout and parameter names are guesses. */

uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY(void *point, void *plane, void *out)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { VECTOR origin; VECTOR normal; } EGSPlane; /* layout guess */
    extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR normal;
    int32_t vx, vy, vz;
    int32_t ax, ay, az, m, t;

    origin = ((EGSPlane *)plane)->origin;
    normal = ((EGSPlane *)plane)->normal;
    vy = normal.vy;
    vx = normal.vx;
    vz = normal.vz;
    ay = __builtin_abs(vy);
    ax = __builtin_abs(vx);
    az = __builtin_abs(vz);
    t = ay;
    if (ay < az)
        t = az;
    m = ax;
    if (m < t)
        m = t;
    if (m == ax) {
        e1.vx = -vy;
        e1.vy = vx;
        e1.vz = 0;
        e2.vx = -vz;
        e2.vy = 0;
        e2.vz = vx;
    } else if (m == ay) {
        e1.vx = 0;
        e1.vy = -vz;
        e1.vz = vy;
        e2.vx = vy;
        e2.vy = -vx;
        e2.vz = 0;
    } else {
        e1.vx = vz;
        e1.vy = 0;
        e1.vz = -vx;
        e2.vx = 0;
        e2.vy = vz;
        e2.vz = -vy;
    }
    return iEGSGeometryINT_PointProjectOnPlaneAlongY((VECTOR *)point, &origin, &e1, &e2, (VECTOR *)out);
}
