#include "sf/recovered.h"

int iCameraScale(uint8_t **camera)
{
    extern void EGSFrameSetLocalAxes(uint8_t *, int, int *, int *, int *);
    int x[4];
    int y[4];
    int z[4];
    int w[1];
    uint8_t *frame = *(uint8_t **)*camera;
    EGSFrameGetLocalAxes(frame, 0, x, y, z);
    x[0] = EGSMathFIXMul(x[0], 27648);
    x[1] = EGSMathFIXMul(x[1], 27648);
    x[2] = EGSMathFIXMul(x[2], 27648);
    y[0] = EGSMathFIXMul(y[0], 27648);
    y[1] = EGSMathFIXMul(y[1], 27648);
    y[2] = EGSMathFIXMul(y[2], 27648);
    EGSFrameSetLocalAxes(frame, 0, x, y, z);
    *(unsigned short *)(*camera + 4) = (*(unsigned short *)(*camera + 4) << 12) / 27648;
    return 1;
}
