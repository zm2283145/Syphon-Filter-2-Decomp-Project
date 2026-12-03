#include "sf/recovered.h"

void iTargetCameraUpdate(uint8_t *player)
{
    extern void JoystickSetCamtrollerModeTarget(uint8_t *, int, uint8_t *, int);
    extern int JoystickSetMode(uint8_t *, int);
    uint8_t *cam = *(uint8_t **)(player + 32);
    int mode = *(int *)(*(uint8_t **)(cam + 220) + 8);
    short id;
    if (cam[1352] && (id = **(short **)(player + 20)) >= 0
        && (!gMultiPlayerFlag || (**(int **)(player + 20) & 0x800000)))
        JoystickSetCamtrollerModeTarget(player, 1, (uint8_t *)gGobjArray[id], 0);
    else
        JoystickSetCamtrollerModeTarget(player, 0, 0, 0);
    if (mode == 6)
        JoystickSetMode(*(uint8_t **)(*(uint8_t **)(player + 32) + 220), 6);
}
