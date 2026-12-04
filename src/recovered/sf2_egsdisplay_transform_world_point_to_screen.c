#include "sf/recovered.h"

/* EGSDisplayTransformWorldPointToScreen: SYPHON.MAP name. Transforms a world point into the camera's (+0 frame) view
 * space and projects it: x' = (x/z) * focal, y' = ((y/z) * 4h / 3w) * focal (focal: camera +4, 12-bit fixed point).
 * Returns 7 when the resolution is unknown or the point is at depth 0, else 1. */
int32_t EGSDisplayTransformWorldPointToScreen(int32_t *world, void *camera_, int32_t *out)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfMat;
    typedef struct { void *frame; uint16_t focal; } SfProjCam;
    extern uint32_t GetResolution_l(int16_t *w, int16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
    extern int32_t GetMatrix_l(void *frame, void *relative, SfMat *m) __asm__("EGSFrameGetMatrix");
    extern int ReverseTransform_l(int32_t *point, SfMat *m, int32_t *out) __asm__("EGSGeometry_ReverseTransformPoint");
#define camera ((SfProjCam *)camera_)
    SfMat m;
    int16_t w;
    int16_t h;
    int32_t v;

    GetResolution_l(&w, &h);
    GetMatrix_l(camera->frame, 0, &m);
    ReverseTransform_l(world, &m, out);
    if (w == 0 || out[2] == 0)
        return 7;
    out[0] = EGSMathFIXMul(*&v = EGSMathFIXDiv(out[0], out[2]), camera->focal);
    v = EGSMathFIXDiv(out[1], out[2]);
    v = v * (h << 2) / (w * 3);
    out[1] = EGSMathFIXMul(v, camera->focal);
    return 1;
#undef camera
}