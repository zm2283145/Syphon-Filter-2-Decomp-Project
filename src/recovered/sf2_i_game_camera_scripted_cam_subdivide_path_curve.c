#include "sf/recovered.h"

void iGameCameraScriptedCamSubdividePathCurve(int16_t **ctrl, int16_t *out, int32_t *count, int32_t depth)
{
    typedef struct { int16_t x, y, z, w; } PathPoint;
    extern void GetMid_l(PathPoint *a, PathPoint *b, PathPoint *mid) __asm__("iGameCameraScriptedCamGetMidPoint");
    PathPoint m01;
    PathPoint mid;
    PathPoint m12;
    PathPoint *sub[3];

    if (depth >= 2) {
        ((PathPoint *)out)[(*count)++] = *(PathPoint *)ctrl[1];
    } else {
        GetMid_l((PathPoint *)ctrl[1], (PathPoint *)ctrl[0], &m01);
        m01.w = -1;
        GetMid_l((PathPoint *)ctrl[2], (PathPoint *)ctrl[1], &m12);
        m12.w = -1;
        GetMid_l(&m12, &m01, &mid);
        mid.w = ((PathPoint *)ctrl[1])->w;
        sub[0] = (PathPoint *)ctrl[0];
        sub[1] = &m01;
        sub[2] = &mid;
        iGameCameraScriptedCamSubdividePathCurve((int16_t **)sub, out, count, depth + 1);
        ((PathPoint *)out)[(*count)++] = mid;
        sub[0] = &mid;
        sub[1] = &m12;
        sub[2] = (PathPoint *)ctrl[2];
        iGameCameraScriptedCamSubdividePathCurve((int16_t **)sub, out, count, depth + 1);
    }
}
