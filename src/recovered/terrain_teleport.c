#include "sf/recovered.h"

void TerrainFuckWithMyHead(uint32_t a, uint32_t b, uint32_t c)
{
    extern void MovementGobjTeleport(void);
    extern void movementExecuteResetFunction_ByDirection(void (*function)(void), uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, a, b, c, 0);
}
