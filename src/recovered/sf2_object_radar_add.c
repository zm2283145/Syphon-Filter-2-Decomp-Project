#include "sf/recovered.h"

void ObjectRadarAdd(int id)
{
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gPlayerInfo[];
    extern void InterfaceRadarAddGobj(void *interface, int id);
    extern void InterfaceRadarRemoveGobj(void *interface, int id);
    if (!gMultiPlayerFlag) {
        InterfaceRadarAddGobj(*(void **)(gPlayerInfo + 216), id);
    }
}

