#include "sf/recovered.h"

unsigned char MovementGobjBasicInit(int gobj)
{
    extern unsigned char MovementGobjInit(int, int, int, int, int);
    return MovementGobjInit(gobj, 0, 0, 0, 0);
}
