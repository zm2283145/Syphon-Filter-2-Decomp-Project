#include "sf/recovered.h"

void GameSysUpdate(void)
{
    extern void TerrainUpdateActivation(int);
    extern void TerrainGetCollisionSector(int);
    extern struct { uint8_t *gobj; uint8_t unknown_04[0xdc]; int *sector; uint8_t unknown_e4[0x478]; } gPlayerInfo[];
    SF_SCRATCHPAD_CALL(TerrainUpdateActivation(0));
    if (gMultiPlayerFlag)
        TerrainGetCollisionSector(*gPlayerInfo[1].sector);
    CheckStreamRequests(0);
    SysPostMessage(15, 0, 0xfffe, 0xfffe, 0, 0, 0, 0);
}
