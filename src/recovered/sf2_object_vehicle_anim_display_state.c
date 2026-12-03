#include "sf/recovered.h"

void ObjectVehicleAnimDisplayState(char *object, int show)
{
    extern int ObjectVehiclePartsCheck();
    extern void ObjectForceAnimDisplayState();
    extern void ObjectHierarchialPartsProcessing(char *, int, void *, void *);
    ObjectHierarchialPartsProcessing(object, show, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
    if (show)
        *(*(unsigned char **)(object + 8) + 8) &= ~8;
    else
        *(*(unsigned char **)(object + 8) + 8) |= 8;
}
