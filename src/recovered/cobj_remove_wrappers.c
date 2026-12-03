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

int32_t iCobjRemove(SfAddress gobj, uint8_t **list)
{
    extern uint8_t *mCobjInfoUnusedList;
    uint8_t *entry = *list;
    uint8_t *previous = 0;
    uint8_t *unused;
    while (entry) {
        if (*(SfAddress *)entry == gobj) {
            break;
        }
        previous = entry;
        entry = *(uint8_t **)(entry + 0x10);
    }
    if (entry == 0) {
        return 0;
    }
    if (previous == 0) {
        *list = *(uint8_t **)(entry + 0x10);
    } else {
        *(uint8_t **)(previous + 0x10) = *(uint8_t **)(entry + 0x10);
    }
    if (entry[7] == 1) {
        unused = mCobjInfoUnusedList;
        mCobjInfoUnusedList = entry;
        *(uint8_t **)(entry + 0x10) = unused;
    } else {
        *(uint8_t **)(entry + 0x10) = 0;
    }
    return 1;
}

void InitBxv(SfAddress gobj)
{
    extern void InitBxv2(SfAddress faces, SfAddress gobj, int32_t damage, uint32_t flags);
    InitBxv2(gobj + 48, gobj, (*(uint32_t *)(uintptr_t)(gobj + 0x28u) & 0x8000) ? 666 : 0, 0);
}
