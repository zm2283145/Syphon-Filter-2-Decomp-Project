#include "sf/recovered.h"

void EGSAnimHideDetailDef(char *def)
{
    extern void EGSAnimInitBox(char *, int);
    char *anim;
    def[10] &= ~4;
    anim = *(char **)(def + 0x10);
    EGSAnimInitBox(anim, *(int *)(anim + 0x20));
}
