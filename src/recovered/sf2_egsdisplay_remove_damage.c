#include "sf/recovered.h"

void EGSDisplayRemoveDamage(int object)
{
    extern struct { char pad[0x20]; int active; int object; char pad2[0x10]; } gDamagePolys[];
    int i;
    for (i = 0; i < 60; i++) {
        if (gDamagePolys[i].object == object)
            gDamagePolys[i].active = 0;
    }
}
