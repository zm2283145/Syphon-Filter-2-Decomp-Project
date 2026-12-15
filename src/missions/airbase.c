#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* AIRBASE.OVL +0x28; registered by AirbaseInit via UseSetLevSpecObjCallback. */
void iAirbaseLevSpecObjCallback(int16_t index)
{
    extern uint8_t *gameObjectsInfo;
    extern SfAddress gPlayerInfo;
    extern void InterfaceCountdownAbort(SfAddress arg);
    extern void WeaponSelect(SfAddress player, int32_t weapon, int32_t flags);
    uint8_t kind = (gameObjectsInfo + index * 76)[42];
    if (kind == 49) {
        InterfaceCountdownAbort((&gPlayerInfo)[54]);
    } else if (kind == 73) {
        WeaponSelect(gPlayerInfo, 19, 0);
    }
}

/* AIRBASE.OVL +0xA8 (map AirbaseInit). */
void AirbaseInit(void)
{
    UseSetLevSpecObjCallback((uint32_t)(uintptr_t)iAirbaseLevSpecObjCallback);
}
