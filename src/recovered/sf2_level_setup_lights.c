#include "sf/recovered.h"

void LevelSetupLights(void)
{
    extern struct { char pad[0xe0]; uint8_t **display; char pad2[0x478]; } gPlayerInfo[];
    extern uint8_t *gLevData;
    if (*gLevData) {
        EGSDisplayFogOn(*gPlayerInfo[0].display);
        if (gMultiPlayerFlag)
            EGSDisplayFogOn(*gPlayerInfo[1].display);
        EGSDisplaySetFogColor(*gPlayerInfo[0].display, gLevData + 4);
        if (gMultiPlayerFlag)
            EGSDisplaySetFogColor(*gPlayerInfo[1].display, gLevData + 4);
    }
}
