#include "sf/recovered.h"

int NPCDoNoDamage(int index)
{
    SfAddress gobj = gGobjArray[index];
    int flags = *(int *)(*(SfAddress *)(gobj + 0x1c) + 4) & 0x10;
    return flags ? 1 : 0;
}
