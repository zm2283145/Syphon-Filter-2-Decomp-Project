#include "sf/recovered.h"

void EGSFrameSetLocalAxes(int frame, int relative, int *x, int *y, int *z)
{
    extern void EGSFrameSetRotationMatrix(int, int, short *);
    short m[16];
    m[0] = x[0];
    m[3] = x[1];
    m[6] = x[2];
    m[1] = y[0];
    m[4] = y[1];
    m[7] = y[2];
    m[2] = z[0];
    m[5] = z[1];
    m[8] = z[2];
    EGSFrameSetRotationMatrix(frame, relative, m);
}
