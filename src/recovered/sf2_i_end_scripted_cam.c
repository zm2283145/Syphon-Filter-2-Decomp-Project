#include "sf/recovered.h"

/* iEndScriptedCam: SYPHON.MAP name (ported from the SF3 main-a match) (iGameCamFadeEndCB, iEndScriptedCam, CAMERAObjDispatch; SF2 retail 308
 * bytes = SF3, prototype 328). Ends a scripted camera: while the fade flag is set it only re-arms itself as the interface done
 * callback (iGameCamFadeEndCB, interface mode 11, remembering the object); otherwise it returns the player's camera to scripted-controller mode,
 * requests a get-behind if the joystick mode was 18, restores the interface mode, clears the scripted-camera state,
 * re-adds the use strings and runs (once) the pending end callback. Globals use the MAP names. */

void iEndScriptedCam(uint8_t *gobj, uint8_t flag)
{
    extern uint8_t *gPlayerInfo;
    extern int32_t mFadeGobjID;    /* MAP name */
    extern uint8_t mFadeCameraFlag;   /* MAP name */
    extern int32_t mScriptedCamInUse;     /* MAP name */
    extern int32_t mStartCamID;    /* MAP name */
    extern void (*gGameCamScriptEndCallback)(void); /* MAP name */
    extern void JoystickSetCamtrollerModeScripted(uint8_t *a, int32_t b, uint8_t *c, uint8_t *d, uint8_t e);
    extern void JoystickCameraRequestGetBehind(uint8_t *gobj);
    extern void UseReAddUseStringsAfterScriptCamEnd(int32_t id);
    extern void iGameCamFadeEndCB(uint8_t *gobj, uint8_t flag);
    uint8_t *player = gPlayerInfo;
    uint8_t *joy = *(uint8_t **)(*(uint8_t **)(player + 32) + 220);
    uint8_t getBehind = *(int32_t *)(joy + 472) == 18;
    void (*cb)(void);

    if (mFadeCameraFlag) {
        joy[20] = 1;
        if (mFadeGobjID == -1)
            mFadeGobjID = *(int16_t *)(gobj + 2);
        InterfaceSetMode(0, 11);
        InterfaceSetDoneCallback(0, (SfAddress)iGameCamFadeEndCB);
        return;
    }
    if (gobj[0])
        flag = 1;
    JoystickSetCamtrollerModeScripted(player, 0, player, player, flag);
    if (getBehind)
        JoystickCameraRequestGetBehind(player);
    InterfaceSetMode(*(int32_t *)(*(uint8_t **)(player + 32) + 216), 1);
    mScriptedCamInUse = 0;
    mStartCamID = -1;
    UseReAddUseStringsAfterScriptCamEnd(((struct { int16_t type; int16_t id; } *)player)->id);
    cb = gGameCamScriptEndCallback;
    if (cb != 0) {
        gGameCamScriptEndCallback = 0;
        cb();
    }
}