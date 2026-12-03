/* CAS animation frame-callback tables: {frame, callback} pairs ending in {-1, 0}.
 * Retail .data 0x8010DD44-0x8010E3AC. Table names from the prototype SYPHON.MAP; the
 * pair layout and the CASAnimCallback type name are authored from the bytes. Callback
 * names are prototype MAP names of the routines placed in retail by signature. */

typedef struct CASAnimCallback {
    int frame;
    void (*callback)();
} CASAnimCallback;

extern void PlayerLandCASAnimCB();
extern void PlayerRightFootCASAnimCB();
extern void PlayerLeftFootCASAnimCB();
extern void PlayerFootCASAnimCB();
extern void PlayerJumpUpPrepareCASAnimCB();
extern void PlayerJumpCASAnimCB();
extern void PlayerEdgeGrabCASAnimCB();
extern void PlayerOpenDoorCASAnimCB();
extern void func_8003DB68();
extern void func_8003E60C();
extern void PlayerShootCASAnimCB();
extern void PlayerGrenadeStartCASAnimCB();
extern void PlayerGrenadeContinueCASAnimCB();
extern void PlayerGrenadeReleaseCASAnimCB();
extern void PlayerRollSndCASAnimCB();
extern void PlayerBeatCASAnimCB();
extern void PlayerPeekCASAnimCB();
extern void GameCamDeathViewCASAnimCB();
extern void WeaponPlayReloadSndCASAnimCB();
extern void MovementLongJumpCASAnimCB();

CASAnimCallback iCallbackPeekREL[11] = {
    { 1, PlayerPeekCASAnimCB },
    { 2, PlayerPeekCASAnimCB },
    { 3, PlayerPeekCASAnimCB },
    { 4, PlayerPeekCASAnimCB },
    { 5, PlayerPeekCASAnimCB },
    { 6, PlayerPeekCASAnimCB },
    { 7, PlayerPeekCASAnimCB },
    { 8, PlayerPeekCASAnimCB },
    { 9, PlayerPeekCASAnimCB },
    { 10, PlayerPeekCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackBEAT[2] = {
    { 25, PlayerBeatCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackAIM[2] = {
    { 1, PlayerShootCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackJP1[16] = {
    { 1, PlayerJumpUpPrepareCASAnimCB },
    { 2, PlayerJumpUpPrepareCASAnimCB },
    { 3, PlayerJumpUpPrepareCASAnimCB },
    { 4, PlayerJumpUpPrepareCASAnimCB },
    { 5, PlayerJumpUpPrepareCASAnimCB },
    { 6, PlayerJumpUpPrepareCASAnimCB },
    { 7, PlayerJumpUpPrepareCASAnimCB },
    { 8, PlayerJumpUpPrepareCASAnimCB },
    { 9, PlayerJumpUpPrepareCASAnimCB },
    { 10, PlayerJumpCASAnimCB },
    { 11, PlayerFootCASAnimCB },
    { 12, PlayerFootCASAnimCB },
    { 13, PlayerFootCASAnimCB },
    { 14, PlayerFootCASAnimCB },
    { 15, PlayerFootCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackPUL4[3] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { 8, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackPUL8[2] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackCLIMBA[5] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { 9, PlayerEdgeGrabCASAnimCB },
    { 20, PlayerEdgeGrabCASAnimCB },
    { 26, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSHIML[3] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { 7, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSHIMR[3] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { 7, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackIDLE13[2] = {
    { 1, PlayerEdgeGrabCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSTLOB[20] = {
    { 1, PlayerGrenadeStartCASAnimCB },
    { 2, PlayerGrenadeContinueCASAnimCB },
    { 3, PlayerGrenadeContinueCASAnimCB },
    { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB },
    { 6, PlayerGrenadeContinueCASAnimCB },
    { 7, PlayerGrenadeContinueCASAnimCB },
    { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB },
    { 10, PlayerGrenadeContinueCASAnimCB },
    { 11, PlayerGrenadeContinueCASAnimCB },
    { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB },
    { 14, PlayerGrenadeContinueCASAnimCB },
    { 15, PlayerGrenadeContinueCASAnimCB },
    { 16, PlayerGrenadeContinueCASAnimCB },
    { 17, PlayerGrenadeContinueCASAnimCB },
    { 18, PlayerGrenadeContinueCASAnimCB },
    { 19, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackWKLOB[15] = {
    { 1, PlayerGrenadeStartCASAnimCB },
    { 2, PlayerGrenadeContinueCASAnimCB },
    { 3, PlayerGrenadeContinueCASAnimCB },
    { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB },
    { 6, PlayerGrenadeContinueCASAnimCB },
    { 7, PlayerGrenadeContinueCASAnimCB },
    { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB },
    { 10, PlayerGrenadeContinueCASAnimCB },
    { 11, PlayerGrenadeContinueCASAnimCB },
    { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB },
    { 14, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackRNLOB[15] = {
    { 1, PlayerGrenadeStartCASAnimCB },
    { 2, PlayerGrenadeContinueCASAnimCB },
    { 3, PlayerGrenadeContinueCASAnimCB },
    { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB },
    { 6, PlayerGrenadeContinueCASAnimCB },
    { 7, PlayerGrenadeContinueCASAnimCB },
    { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB },
    { 10, PlayerGrenadeContinueCASAnimCB },
    { 11, PlayerGrenadeContinueCASAnimCB },
    { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB },
    { 14, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackKNLOB[28] = {
    { 1, PlayerGrenadeStartCASAnimCB },
    { 2, PlayerGrenadeContinueCASAnimCB },
    { 3, PlayerGrenadeContinueCASAnimCB },
    { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB },
    { 6, PlayerGrenadeContinueCASAnimCB },
    { 7, PlayerGrenadeContinueCASAnimCB },
    { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB },
    { 10, PlayerGrenadeContinueCASAnimCB },
    { 11, PlayerGrenadeContinueCASAnimCB },
    { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB },
    { 14, PlayerGrenadeContinueCASAnimCB },
    { 15, PlayerGrenadeContinueCASAnimCB },
    { 16, PlayerGrenadeContinueCASAnimCB },
    { 17, PlayerGrenadeContinueCASAnimCB },
    { 18, PlayerGrenadeContinueCASAnimCB },
    { 19, PlayerGrenadeContinueCASAnimCB },
    { 20, PlayerGrenadeContinueCASAnimCB },
    { 21, PlayerGrenadeContinueCASAnimCB },
    { 22, PlayerGrenadeContinueCASAnimCB },
    { 23, PlayerGrenadeContinueCASAnimCB },
    { 24, PlayerGrenadeContinueCASAnimCB },
    { 25, PlayerGrenadeContinueCASAnimCB },
    { 26, PlayerGrenadeContinueCASAnimCB },
    { 27, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackCWLOB[17] = {
    { 1, PlayerGrenadeStartCASAnimCB },
    { 2, PlayerGrenadeContinueCASAnimCB },
    { 3, PlayerGrenadeContinueCASAnimCB },
    { 4, PlayerGrenadeContinueCASAnimCB },
    { 5, PlayerGrenadeContinueCASAnimCB },
    { 6, PlayerGrenadeContinueCASAnimCB },
    { 7, PlayerGrenadeContinueCASAnimCB },
    { 8, PlayerGrenadeContinueCASAnimCB },
    { 9, PlayerGrenadeContinueCASAnimCB },
    { 10, PlayerGrenadeContinueCASAnimCB },
    { 11, PlayerGrenadeContinueCASAnimCB },
    { 12, PlayerGrenadeContinueCASAnimCB },
    { 13, PlayerGrenadeContinueCASAnimCB },
    { 14, PlayerGrenadeContinueCASAnimCB },
    { 15, PlayerGrenadeContinueCASAnimCB },
    { 16, PlayerGrenadeReleaseCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackWK[3] = {
    { 11, PlayerLeftFootCASAnimCB },
    { 23, PlayerRightFootCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackCW[3] = {
    { 3, PlayerLeftFootCASAnimCB },
    { 13, PlayerRightFootCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackRN[3] = {
    { 7, PlayerLeftFootCASAnimCB },
    { 14, PlayerRightFootCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackLAND[2] = {
    { 1, PlayerLandCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackKIKDR[2] = {
    { 21, PlayerOpenDoorCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackDEATHCAM[2] = {
    { 1, GameCamDeathViewCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackLONGJUMP[2] = {
    { 3, MovementLongJumpCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackHANDTASER[3] = {
    { 1, func_8003E60C },
    { 9, func_8003E60C },
    { -1, 0 },
};

CASAnimCallback iCallbackSLASH_STAND[5] = {
    { 1, func_8003E60C },
    { 9, func_8003E60C },
    { 12, func_8003E60C },
    { 15, func_8003E60C },
    { -1, 0 },
};

CASAnimCallback iCallbackSLASH_KNEEL[5] = {
    { 1, func_8003E60C },
    { 12, func_8003E60C },
    { 15, func_8003E60C },
    { 18, func_8003E60C },
    { -1, 0 },
};

CASAnimCallback iCallbackSLIT[2] = {
    { 15, func_8003E60C },
    { -1, 0 },
};

CASAnimCallback iCallbackGOGGLES_ON[2] = {
    { 13, func_8003DB68 },
    { -1, 0 },
};

CASAnimCallback iCallbackGOGGLES_OFF[2] = {
    { 9, func_8003DB68 },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDSTRLD1B[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB },
    { 19, WeaponPlayReloadSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDRN1RLD[3] = {
    { 5, WeaponPlayReloadSndCASAnimCB },
    { 9, WeaponPlayReloadSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDST2RLD_RN2RLD_KN2RLD[3] = {
    { 4, WeaponPlayReloadSndCASAnimCB },
    { 11, WeaponPlayReloadSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDWK1RLD_WK2RLD[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB },
    { 18, WeaponPlayReloadSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDCW2RLD[3] = {
    { 6, WeaponPlayReloadSndCASAnimCB },
    { 15, WeaponPlayReloadSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDRNLUN0[2] = {
    { 16, PlayerRollSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDRNLUN2[2] = {
    { 14, PlayerRollSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDSTROL0[2] = {
    { 10, PlayerRollSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDSTROL2[2] = {
    { 12, PlayerRollSndCASAnimCB },
    { -1, 0 },
};

CASAnimCallback iCallbackSNDKNROL[2] = {
    { 9, PlayerRollSndCASAnimCB },
    { -1, 0 },
};
