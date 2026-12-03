#include "sf/recovered.h"

void EGSDisplaySetupTransformWorldToScreen(char *camera)
{
    struct matrix32 { int w[8]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(char *);
    extern char gEGSIdentityMatrix[];
    extern void EGSDisplaySetupGTE(char *);
    *(int *)(camera + 0x18) = 0;
    *(struct matrix32 *)(camera + 0x1c) = **(struct matrix32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 0x68);
    EGSDisplaySetupGTE(gEGSIdentityMatrix);
}
