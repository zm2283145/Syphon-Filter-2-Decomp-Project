#include "sf/recovered.h"

void EGSDisplaySetupTransformLocalToScreen(uint8_t *camera, uint8_t *matrix)
{
    struct m32 { int w[8]; };
    struct mat { short m[3][3]; int t[3]; };
    extern void GsSetProjection(int);
    extern void GsSetView2(uint8_t *);
    extern void EGSDisplaySetupGTE(struct mat *);
    struct mat *m = (struct mat *)matrix;
    *(int *)(camera + 24) = 0;
    *(struct m32 *)(camera + 28) = **(struct m32 **)camera;
    GsSetProjection(*(unsigned short *)(camera + 4));
    GsSetView2(camera + 104);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
    EGSDisplaySetupGTE(m);
    m->m[0][1] = -m->m[0][1];
    m->m[1][0] = -m->m[1][0];
    m->m[1][2] = -m->m[1][2];
    m->m[2][1] = -m->m[2][1];
    m->t[1] = -m->t[1];
}
