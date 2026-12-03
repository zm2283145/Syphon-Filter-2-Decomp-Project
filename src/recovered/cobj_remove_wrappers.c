#include "sf/recovered.h"

int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x2C);
    return 1;
}

int32_t CobjRemoveWindowGobj(uint8_t *gobj)
{
    extern uint8_t gCobjDummySector_Gobj[];
    extern void iCobjRemove(uint8_t *gobj, uint8_t *list);
    iCobjRemove(gobj, gCobjDummySector_Gobj + 0x30);
    return 1;
}

void CobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj)
{
    extern void iCobjForceExitFromHotboxesInActiveSectors(uint8_t *gobj, int32_t all);
    iCobjForceExitFromHotboxesInActiveSectors(gobj, 0);
}

int32_t iCobjInfoAdd(uint8_t *info, uint8_t **list)
{
    uint8_t *entry = *list;
    while (entry && entry != info) {
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == info) {
        return 0;
    }
    *(uint8_t **)(info + 0x10) = *list;
    *list = info;
    return 1;
}
