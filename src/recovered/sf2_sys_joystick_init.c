#include "sf/recovered.h"

/* SysJoystickInit: SYPHON.MAP name (port of SF3 main-a; SF2 player records are 1372 bytes, mapping table at +220).
 * Resets gDemoJoyIndex, fills each player's control-mapping table (entry gJoyMap[i][j] + 7 = j for the 9 actions)
 * and re-installs the six joystick modes. */
void SysJoystickInit(void)
{
    extern int32_t gDemoJoyIndex;
    extern int32_t gJoyMap[2][9];
    extern uint8_t gPlayerInfo[2744];
    extern void iJoystickSetDefaultMode(int32_t player);
    extern void iJoystickSetFixedMode(int32_t player);
    extern void iJoystickSetHangMode(int32_t player);
    extern void iJoystickSetSniperMode(int32_t player);
    extern void iJoystickSetWeaponSelMode(int32_t player);
    extern void iJoystickSetDeactivateDirInputMode(int32_t player);
    int32_t i;
    int32_t off;
    int32_t *map;

    gDemoJoyIndex = -1;
    for (i = 0, map = gJoyMap[0], off = 0; i < 2; i++, off += 1372) {
        int32_t *table = *(int32_t **)(gPlayerInfo + off + 220);
        if (table != 0) {
            int32_t j;
            for (j = 0; j < 9; j++)
                table[map[j] + 7] = j;
        }
        iJoystickSetDefaultMode(i);
        iJoystickSetFixedMode(i);
        iJoystickSetHangMode(i);
        iJoystickSetSniperMode(i);
        iJoystickSetWeaponSelMode(i);
        iJoystickSetDeactivateDirInputMode(i);
        map += 9;
    }
}

