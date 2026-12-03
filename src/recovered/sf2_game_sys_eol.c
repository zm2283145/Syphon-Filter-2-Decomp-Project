#include "sf/recovered.h"

void GameSysEOL(void)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern short gSysInfo[];
    extern int gPlayerHitpoints;
    extern int gPlayerArmor;
    extern int gCheatInfo;
    extern void SaveEOL(void);
    extern void GameSysLevelStop(void);
    short *info;
    EGSDeviceControllerVibrate(2, 0, 0, 0);
    EGSDeviceControllerVibrate(2, 4, 0, 0);
    TextInitialize(0);
    info = gSysInfo;
    if (info[0] < 20) {
        if (*(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) <= 0) {
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 8) = gPlayerHitpoints;
            *(short *)(*(uint8_t **)(gPlayerInfo[0].gobj + 24) + 6) = gPlayerArmor;
        }
        SaveEOL();
        GameSysLevelStop();
        info[0]++;
        SysSaveScreen(1);
    } else {
        SaveEOL();
        GameSysLevelStop();
        SysHalt(5);
        gCheatInfo |= 0xb;
    }
}
