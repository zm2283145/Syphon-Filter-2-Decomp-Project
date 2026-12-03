#include "sf/recovered.h"

/* LosTransformFaceToWorld: SYPHON.MAP name (retail 0x8009A11C after LOSSetupGTE, 548 bytes; ported from SF3 main-b). Transforms the three face vertices with ApplyMatrixLV plus the matrix translation, in place. */

void LosTransformFaceToWorld(SfLosAnimFace *face, SfLosMatrix *matrix)
{
    #define LOS_TRANSFORM_VERTEX(k) \
        v.vx = face->vertex_18[k][0]; \
        v.vy = face->vertex_18[k][1]; \
        v.vz = face->vertex_18[k][2]; \
        ApplyMatrixLV((const uint8_t *)matrix, (const uint32_t *)&v, (uint32_t *)&v); \
        v.vx += matrix->t[0]; \
        v.vy += matrix->t[1]; \
        v.vz += matrix->t[2]; \
        face->vertex_18[k][0] = v.vx; \
        face->vertex_18[k][1] = v.vy; \
        face->vertex_18[k][2] = v.vz
    SfLosVector v;

    LOS_TRANSFORM_VERTEX(0);
    LOS_TRANSFORM_VERTEX(1);
    LOS_TRANSFORM_VERTEX(2);
}
