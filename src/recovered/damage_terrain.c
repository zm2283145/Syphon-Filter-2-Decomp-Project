#include "sf/recovered.h"

void DamageTerrain(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    extern SfAddress gPlayerInfo[];
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    int32_t type;
    if (gobj == (uint8_t *)gPlayerInfo[0] || gobj == (uint8_t *)gPlayerInfo[0x157])
        type = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    else
        type = *(uint16_t *)(gameObjectsInfo_far[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    iDamageHandleCrossbowEffect(0, type, &effect);
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}

void DamageTerrainWithBulletHole(int32_t index, int32_t a1, int32_t a2, int32_t a3, int32_t effect)
{
    extern SfAddress gPlayerInfo[];
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iDamageTerrain(int32_t, uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void iDamageHandleCrossbowEffect(uint8_t *, int32_t, int32_t *);
    extern void DamageShowTerrainBulletHole(int32_t, int32_t, int32_t, int32_t);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    int32_t type;
    if (gobj == (uint8_t *)gPlayerInfo[0] || gobj == (uint8_t *)gPlayerInfo[0x157])
        type = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    else
        type = *(uint16_t *)(gameObjectsInfo_far[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    if (effect != 25) {
        if (type != 17)
            DamageShowTerrainBulletHole(a1, a2, a3, effect);
        else
            iDamageHandleCrossbowEffect(0, 17, &effect);
    }
    iDamageTerrain(index, gobj, type, a1, a2, a3, effect);
}
