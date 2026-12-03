#include "sf/recovered.h"

void ssGobjChangeData(uint32_t index, uint32_t data)
{
    extern uint8_t *gameObjectsInfo;
    *(int16_t *)(gameObjectsInfo + (uint16_t)index * 0x4C + 0x4A) = data;
}

void ssGobjShow(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~2;
}

void ssGobjHide(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 2;
}

void ssGobjSetState(uint32_t index, uint32_t bit)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 1 << bit;
}

void ssGobjClearState(uint32_t index, uint32_t bit)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~(1 << bit);
}

void ssGobjRadarBlink(uint32_t index, uint32_t blink)
{
    extern void ObjectSetBlinkingRadar(uint32_t index);
    extern void ObjectClearBlinkingRadar(uint32_t index);
    if (blink) {
        ObjectSetBlinkingRadar((uint16_t)index);
    } else {
        ObjectClearBlinkingRadar((uint16_t)index);
    }
}

void ssGobjDistanceFcn(uint32_t first, uint32_t second)
{
    extern int32_t ssDistGobjToGobj(int32_t first, int32_t second);
    ssData = ssDistGobjToGobj((int16_t)first, (int16_t)second) >> 5;
}

void ssGobjSetDisableNever(uint32_t index, uint32_t never)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    if (never) {
        object[0x27] |= 1;
    } else {
        object[0x27] &= ~1;
    }
}

int32_t ssModelIsLoaded(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    uint8_t *model = *(uint8_t **)(*(uint8_t **)(object + 8) + 0x10);
    return !((*(uint32_t *)(model + 0x28) >> 23) & 1);
}

void ssSectorOp(uint32_t clear, uint32_t sector)
{
    extern struct { uint8_t *info; uint8_t pad[60]; } *gTerrSector;
    uint8_t *entry = gTerrSector[sector].info;
    if (!(uint16_t)clear) {
        entry[8] |= 8;
    } else {
        entry[8] &= ~8;
    }
}

int32_t ssDistGobjToGobj(int16_t first, int16_t second)
{
    extern void ObjectIDGetPosition(int32_t id, int32_t *position);
    int32_t a[4];
    int32_t b[4];
    int32_t distance;
    ObjectIDGetPosition(first, a);
    ObjectIDGetPosition(second, b);
    EGSGeometry_GetFuzzyDistancePoint2Point(a, b, &distance);
    return distance;
}

void ssGobjEnable(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~2;
    SysPostMessage(0x10, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

void ssGobjDisable(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 2;
    SysPostMessage(0x11, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

void ssGobjDamage(int16_t index, int32_t damage)
{
    extern void DamageGOBJ(int32_t source, int32_t weapon, int16_t target, int16_t damage, int16_t type);
    DamageGOBJ(-1, -1, index, damage == 666 ? -2 : (int16_t)damage, 16);
}

void ssGobjLookAt(int16_t index, int16_t target)
{
    extern void MovementGobjTeleport(void);
    extern void movementExecuteResetFunction_ByXZLookAtGobj(void (*function)(void), SfAddress gobj, uint32_t a, SfAddress target, uint32_t b);
    SfAddress g = gGobjArray[(int16_t)index];
    SfAddress t = gGobjArray[(int16_t)target];
    movementExecuteResetFunction_ByXZLookAtGobj(MovementGobjTeleport, g, 0, t, 0);
}
