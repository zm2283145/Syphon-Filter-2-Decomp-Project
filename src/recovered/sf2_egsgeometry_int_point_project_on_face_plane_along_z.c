#include "sf/recovered.h"

uint8_t EGSGeometryINT_PointProjectOnFacePlaneAlongZ(void *point_arg, void *face_arg, void *out_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } VECTOR;
    typedef struct { int32_t flags; VECTOR v[3]; } EGSFace;
    extern uint8_t iEGSGeometryINT_PointProjectOnPlaneAlongY(VECTOR *point, VECTOR *origin, VECTOR *e1, VECTOR *e2, VECTOR *out);
    VECTOR *point = point_arg;
    EGSFace *face = face_arg;
    VECTOR *out = out_arg;
    VECTOR origin;
    VECTOR e1;
    VECTOR e2;
    VECTOR p;
    int32_t t;

    origin = face->v[1];
    e1.vx = face->v[2].vx - origin.vx;
    e1.vy = face->v[2].vy - origin.vy;
    e1.vz = face->v[2].vz - origin.vz;
    e2.vx = face->v[0].vx - origin.vx;
    e2.vy = face->v[0].vy - origin.vy;
    e2.vz = face->v[0].vz - origin.vz;
    p.vx = point->vy;
    p.vy = point->vz;
    p.vz = point->vx;
    t = origin.vx; origin.vx = origin.vy; origin.vy = origin.vz; origin.vz = t;
    t = e1.vx; e1.vx = e1.vy; e1.vy = e1.vz; e1.vz = t;
    t = e2.vx; e2.vx = e2.vy; e2.vy = e2.vz; e2.vz = t;
    return iEGSGeometryINT_PointProjectOnPlaneAlongY(&p, &origin, &e1, &e2, out);
}
