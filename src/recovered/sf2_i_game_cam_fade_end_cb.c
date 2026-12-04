#include "sf/recovered.h"

/* iGameCamFadeEndCB: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCamFadeStartCB, iGameCamFadeEndCB, iEndScriptedCam; SF2 retail
 * 180 bytes = SF3, prototype 156). Fade-end callback of a scripted camera: clears the player's joystick flag, restores
 * interface mode 1, clears the scripted-camera flag, posts message 1/2 with 0x22 << 16 | object while the player is
 * alive (SF3 addition), ends the scripted camera on the object (iEndScriptedCam),
 * clears a second flag (SF3 addition) and forgets the object. Globals use the MAP names (sf_camera_fade_flag_8011f650 is authored). */

void iGameCamFadeEndCB(void)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID;     /* MAP name */
    extern uint8_t mFadeCameraFlag;    /* MAP name */
    extern uint8_t sf_camera_fade_flag_8011f650[]; /* authored name (no MAP counterpart identified) */
    extern void iEndScriptedCam(uint8_t *gobj, int32_t flag);
    uint8_t *player = gPlayerInfo;
    int32_t hp;

    (*(uint8_t **)(*(uint8_t **)(player + 32) + 220))[20] = 0;
    InterfaceSetMode(0, 1);
    hp = *(int16_t *)(*(uint8_t **)(player + 24) + 8);
    mFadeCameraFlag = 0;
    if (hp > 0)
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)mFadeGobjID | 0x220000, 0, 0, 0);
    iEndScriptedCam((uint8_t *)gGobjArray[mFadeGobjID], 1);
    sf_camera_fade_flag_8011f650[0] = 0;
    mFadeGobjID = -1;
}