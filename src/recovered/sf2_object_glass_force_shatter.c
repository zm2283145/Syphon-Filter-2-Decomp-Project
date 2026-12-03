#include "sf/recovered.h"

void ObjectGlassForceShatter(int object, unsigned char *glass, int c, int d, int e)
{
    extern void iDamageShowParticle(int, unsigned char *, int, int, int);
    short *pane;
    glass[1] &= 0x7f;
    pane = *(short **)(glass + 0x18);
    pane[4] = pane[3];
    iDamageShowParticle(object, glass, c, d, e);
    (*(short **)(glass + 0x18))[4] = -1;
    glass[1] |= 0x80;
}
