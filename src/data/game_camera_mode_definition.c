/* Game camera mode definition. Retail .data 0x8010DB74-0x8010DB84.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

extern void iGameCameraModeInit();
extern void iGameCameraModeUpdateTargets();
extern void iGameCameraModeUpdateDisplay();
extern char mGameCameraCoordDefinition[];

void *mGameCameraModeDefinition[4] = {
    iGameCameraModeInit, iGameCameraModeUpdateTargets, iGameCameraModeUpdateDisplay, mGameCameraCoordDefinition,
};
