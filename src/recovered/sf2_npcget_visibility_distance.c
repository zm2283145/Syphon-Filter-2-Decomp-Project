#include "sf/recovered.h"

int NPCGetVisibilityDistance(int combat)
{
    extern int ObjectNightVisionGetState(void);
    extern short gSysInfo[];
    extern int npcCluelessVisibilityOverride;
    extern int npcCombatVisibilityOverride;
    extern int npcVisibilityDistance;
    int d, x;
    if (ObjectNightVisionGetState() && gSysInfo[0] != 8) {
        d = 480;
    } else if (!combat) {
        if (npcCluelessVisibilityOverride > 0) {
            d = npcCluelessVisibilityOverride;
        } else {
            x = (((npcVisibilityDistance - 160) * 6) >> 4) + 160;
            d = npcVisibilityDistance - x;
        }
        if (d > 2560)
            d = 2560;
    } else {
        if (npcCombatVisibilityOverride > 0)
            d = npcCombatVisibilityOverride;
        else
            d = npcVisibilityDistance - 160;
    }
    return d;
}
