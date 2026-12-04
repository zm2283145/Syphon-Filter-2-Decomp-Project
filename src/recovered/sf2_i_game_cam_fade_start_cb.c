#include "sf/recovered.h"

/* iGameCamFadeStartCB: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCameraScriptedCamUpdatePath, iGameCamFadeStartCB,
 * iGameCamFadeEndCB; SF3 168 bytes = SF2 retail, prototype 140). Fade-start callback of a scripted camera: clears the player's
 * joystick flag (+20), switches the interface to mode 10 and posts message 16/4 for the scripted-camera object and,
 * while the player is alive (SF3 addition), message 1/2 with 0x21 << 16 | object. Globals use the MAP names. */

void iGameCamFadeStartCB(void)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID; /* MAP name */
    uint8_t *player = gPlayerInfo;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 220))[20] = 0;
    InterfaceSetMode(0, 10);
    SysPostMessage(16, 4, mFadeGobjID, mFadeGobjID, 0, 0, 0, 0);
    if (*(int16_t *)(*(uint8_t **)(player + 24) + 8) > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)mFadeGobjID | 0x210000, 0, 0, 0);
}