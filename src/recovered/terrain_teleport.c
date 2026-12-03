#include "sf/recovered.h"

void TerrainFuckWithMyHead(uint32_t a, uint32_t b, uint32_t c)
{
    extern void MovementGobjTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, a, b, c, 0);
}

void TerrainZoomAndOrient(SfAddress gobj, uint32_t a, uint32_t b, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), SfAddress gobj, uint32_t a, uint32_t b, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom || force) {
        movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, a, b, 0);
    } else {
        movementExecuteResetFunction_ByDirection(MovementGobjRequestTeleport, gobj, a, b, 0);
    }
    if (*(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom) {
        iTerrainZoom(gobj, zoom);
    }
}

void TerrainZoom(SfAddress gobj, uint32_t rotation, int32_t zoom, uint8_t force)
{
    extern uint8_t gPlayerInfo[];
    extern void SysStopXA(void);
    extern void MovementGobjTeleport(void);
    extern void MovementGobjRequestTeleport(void);
    extern void movementExecuteResetFunction_ByRotation(void (*function)(void), SfAddress gobj, uint32_t rotation, uint32_t c);
    extern void iTerrainZoom(SfAddress gobj, int32_t zoom);
    int32_t changed = *(int16_t *)(**(uint8_t ***)(gPlayerInfo + 0xE0) + 0x1A0) != zoom;
    if (changed) {
        SysStopXA();
    }
    if (changed || force) {
        movementExecuteResetFunction_ByRotation(MovementGobjTeleport, gobj, rotation, 0);
    } else {
        movementExecuteResetFunction_ByRotation(MovementGobjRequestTeleport, gobj, rotation, 0);
    }
    if (changed) {
        iTerrainZoom(gobj, zoom);
    }
}
