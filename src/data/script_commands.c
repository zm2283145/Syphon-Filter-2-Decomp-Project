/* Level-script command table (see docs/LEVEL_SCRIPTS.md): handler and two argument kinds.
 * Retail .data 0x8011527C-0x8011567C.
 * Names from the prototype SYPHON.MAP; pointer targets use prototype MAP names of
 * the routines/objects placed in retail, otherwise func_/D_ placeholders; struct layouts
 * are authored from the bytes. */

typedef struct ScriptCommand {
    void *field0;
    short field1a;
    short field1b;
} ScriptCommand;

extern void ssNpcTrackElevator();
extern void ssVarSetInfo();
extern void ssLevelDisableNPCs();
extern void ssLevelDisableGenerators();
extern void ssGobjForceSorting();
extern void ssGobjUseTerrainModel();
extern void ssSectorOp();
extern void ssModelOp();
extern void ssCheatEnable();
extern void ssGabeAddAmmo();
extern void ssGabeForceWalk();
extern void ssGabeTeleport();
extern void ssNpcEnable();
extern void ssNpcDisable();
extern void ssNpcMakeCop();
extern void ssNpcMakeRobber();
extern void ssNpcDeath();
extern void ssNpcSurrender();
extern void ssNpcInvulnerable();
extern void ssNpcRadarBlink();
extern void ssNpcSetAggression();
extern void ssNpcSetAwareness();
extern void ssNpcSetCoverFire();
extern void ssNpcSetFireMode();
extern void ssNpcSetHeadAimingTarget();
extern void ssNpcSetHeadShot();
extern void ssNpcSetHitpoints();
extern void ssNpcSetMissFire();
extern void ssNpcSetOnFire();
extern void ssNpcSetTarget();
extern void ssNpcSetTargetHitProbability();
extern void ssNpcSetTargetNormal();
extern void ssNpcSetVisibilityDistances();
extern void ssNpcSetTargetModifier();
extern void ssNpcSetCluelessAiming();
extern void ssNpcThrowGrenade();
extern void ssNpcChangeWeapon();
extern void ssNpcRun();
extern void ssNpcStop();
extern void ssNpcWalk();
extern void ssNpcCrouch();
extern void ssNpcFollowGabe();
extern void ssNpcMoveNormal();
extern void ssNpcForcePath();
extern void ssNpcDestinationPoint();
extern void ssNpcTeleportToPoint();
extern void ssNpcRadio();
extern void ssNpcGetAmmoCountFcn();
extern void ssNpcBlind();
extern void ssNpcActivateImmediate();
extern void ssNpcRadarVisible();
extern void ssNpcFakeChangeWeapon();
extern void ssNpcFakeSetTargetNormal();
extern void ssNpcFakeSetTarget();
extern void ssNpcFakeSetFireMode();
extern void ssNpcFakeMakeCop();
extern void ssNpcFakeSetMissFire();
extern void ssNpcBeating();
extern void ssNpcCASAction();
extern void ssNpcReport();
extern void ssGeneratorEnable();
extern void ssGeneratorDisable();
extern void ssGeneratorSetMaxActive();
extern void ssGeneratorBegone();
extern void ssGeneratorDeactivate();
extern void ssGobjEnable();
extern void ssGobjDisable();
extern void ssGobjDamage();
extern void ssGobjRadarBlink();
extern void ssGobjSetActivationDist();
extern void ssGobjShow();
extern void ssGobjHide();
extern void ssGobjSetState();
extern void ssGobjClearState();
extern void ssGobjSetDisableNever();
extern void ssGobjDistanceFcn();
extern void ssGobjLookAt();
extern void ssGobjChangeData();
extern void ssGobjMessage();
extern void ssHumanSetDirection();
extern void ssObjectiveCompleted();
extern void ssObjectiveFailed();
extern void ssObjectiveAdd();
extern void ssObjectiveFailedFlag();
extern void ssCheckpoint();
extern void ssParameterFailed();
extern void ssParameterAdd();
extern void ssParameterRemove();
extern void ssScriptEnable();
extern void ssScriptDisable();
extern void ssBoxEnable();
extern void ssBoxDisable();
extern void ssVarInc();
extern void ssVarDec();
extern void ssVarAdd();
extern void ssVarSub();
extern void ssVarSet();
extern void ssVarSetPoint();
extern void ssVarSetRandom();
extern void ssNpcGetHitpointsFcn();
extern void ssXAPlayGobj();
extern void ssXAPlay();
extern void ssXARadio();
extern void ssXAPlayGobjLow();
extern void ssXAPlayLow();
extern void ssXAAttenuate();
extern void ssXAStop();
extern void ssXASetTimer();
extern void ssMonitorLink();
extern void ssMonitorOn();
extern void ssCameraSector();
extern void ssCameraObjectOn();
extern void ssCameraObjectOff();
extern void ssCameraLens();
extern void ssTimerSet();
extern void ssDo();
extern void ssNightVision();
extern void ssFogTerrain();
extern void ssFogObjects();
extern void ssSceneryOp();
extern void ssMoviePlay();
extern void ssSndSetReverb();
extern void ssHelicopterAttachNpc();
extern void ssOnScreenTimerStop();
extern void ssOnScreenTimerStart();
extern void ssOnScreenTimerSetParameterAndDeath();
extern void ssNpcFlashlight();

ScriptCommand ssCmdArray[128] = {
    { ssCheatEnable, 36, 255 },
    { ssVarSet, 4, 254 },
    { ssTimerSet, 10, 254 },
    { ssNpcSetHeadShot, 0, 254 },
    { ssNpcSetMissFire, 0, 254 },
    { ssNpcSetCoverFire, 0, 254 },
    { ssNpcEnable, 0, 255 },
    { ssNpcDisable, 0, 255 },
    { ssObjectiveCompleted, 13, 255 },
    { ssObjectiveFailed, 13, 255 },
    { ssObjectiveAdd, 13, 254 },
    { ssScriptEnable, 9, 255 },
    { ssScriptDisable, 9, 255 },
    { ssBoxEnable, 3, 255 },
    { ssBoxDisable, 3, 255 },
    { ssVarInc, 4, 255 },
    { ssVarDec, 4, 255 },
    { ssGeneratorEnable, 1, 255 },
    { ssGeneratorDisable, 1, 255 },
    { ssNpcSetTarget, 0, 0 },
    { ssNpcSetFireMode, 0, 12 },
    { ssNpcSetTargetNormal, 0, 255 },
    { ssXAPlayGobj, 11, 0 },
    { ssXAPlay, 11, 255 },
    { ssGobjUseTerrainModel, 0, 23 },
    { ssNpcForcePath, 0, 26 },
    { ssNpcDestinationPoint, 0, 26 },
    { ssNpcCrouch, 0, 254 },
    { ssNpcMoveNormal, 0, 255 },
    { ssObjectiveFailedFlag, 13, 255 },
    { ssParameterFailed, 14, 255 },
    { ssParameterAdd, 14, 255 },
    { ssParameterRemove, 14, 255 },
    { ssNpcStop, 0, 255 },
    { ssNpcSetHitpoints, 0, 254 },
    { ssNpcGetHitpointsFcn, 0, 255 },
    { ssGobjEnable, 0, 255 },
    { ssGobjDisable, 0, 255 },
    { ssGobjDamage, 0, 254 },
    { ssGobjMessage, 0, 15 },
    { ssDo, 17, 255 },
    { ssXARadio, 11, 254 },
    { ssNpcThrowGrenade, 0, 26 },
    { ssNpcChangeWeapon, 0, 16 },
    { ssGeneratorDeactivate, 1, 255 },
    { ssGobjSetDisableNever, 0, 254 },
    { ssNpcFollowGabe, 0, 26 },
    { ssNpcDeath, 0, 18 },
    { ssCheckpoint, 255, 255 },
    { ssNightVision, 254, 255 },
    { ssGabeAddAmmo, 16, 254 },
    { ssNpcSurrender, 0, 254 },
    { ssNpcInvulnerable, 0, 255 },
    { ssGeneratorBegone, 1, 255 },
    { ssGobjRadarBlink, 0, 254 },
    { ssNpcRadarBlink, 254, 255 },
    { ssGobjSetActivationDist, 0, 255 },
    { ssNpcMakeCop, 0, 255 },
    { ssNpcMakeRobber, 0, 255 },
    { ssNpcFakeChangeWeapon, 0, 16 },
    { ssNpcFakeSetTargetNormal, 0, 255 },
    { ssNpcFakeSetTarget, 0, 0 },
    { ssNpcFakeSetFireMode, 0, 12 },
    { ssNpcFakeMakeCop, 0, 254 },
    { ssFogTerrain, 254, 254 },
    { ssFogObjects, 254, 254 },
    { ssNpcSetAwareness, 0, 22 },
    { ssNpcWalk, 0, 254 },
    { ssNpcRun, 0, 254 },
    { ssGobjShow, 0, 255 },
    { ssGobjHide, 0, 255 },
    { ssNpcSetOnFire, 0, 255 },
    { ssMonitorLink, 0, 0 },
    { ssMonitorOn, 0, 254 },
    { ssXAAttenuate, 254, 255 },
    { ssCameraSector, 0, 23 },
    { ssCameraObjectOn, 0, 0 },
    { ssCameraObjectOff, 0, 0 },
    { ssCameraLens, 0, 254 },
    { ssGobjSetState, 0, 24 },
    { ssGobjClearState, 0, 24 },
    { ssSceneryOp, 25, 254 },
    { ssNpcSetAggression, 0, 254 },
    { ssNpcSetHeadAimingTarget, 0, 0 },
    { ssGeneratorSetMaxActive, 1, 254 },
    { ssGabeForceWalk, 254, 255 },
    { ssNpcTeleportToPoint, 0, 26 },
    { ssLevelDisableNPCs, 255, 255 },
    { ssLevelDisableGenerators, 255, 255 },
    { ssNpcSetTargetHitProbability, 0, 254 },
    { ssVarAdd, 4, 254 },
    { ssVarSub, 4, 254 },
    { ssVarSetPoint, 4, 255 },
    { ssVarSetRandom, 4, 254 },
    { ssNpcSetVisibilityDistances, 254, 254 },
    { ssNpcFakeSetMissFire, 0, 254 },
    { ssGabeTeleport, 0, 23 },
    { ssVarSetPoint, 4, 255 },
    { ssNpcRadio, 0, 254 },
    { ssGobjDistanceFcn, 0, 0 },
    { ssNpcSetTargetModifier, 0, 254 },
    { ssNpcGetAmmoCountFcn, 0, 16 },
    { ssSndSetReverb, 254, 254 },
    { ssNpcBlind, 0, 254 },
    { ssNpcBeating, 0, 255 },
    { ssGobjLookAt, 0, 0 },
    { ssXAStop, 255, 255 },
    { ssHumanSetDirection, 0, 0 },
    { ssHelicopterAttachNpc, 0, 0 },
    { ssOnScreenTimerStop, 255, 255 },
    { ssOnScreenTimerStart, 254, 255 },
    { ssOnScreenTimerSetParameterAndDeath, 254, 254 },
    { ssMoviePlay, 31, 255 },
    { ssNpcActivateImmediate, 0, 255 },
    { ssNpcTrackElevator, 0, 0 },
    { ssNpcRadarVisible, 0, 254 },
    { ssNpcFlashlight, 0, 254 },
    { ssNpcCASAction, 0, 18 },
    { ssNpcReport, 0, 254 },
    { ssXAPlayGobjLow, 11, 0 },
    { ssXAPlayLow, 11, 255 },
    { ssModelOp, 29, 0 },
    { ssNpcSetCluelessAiming, 0, 254 },
    { ssGobjChangeData, 0, 254 },
    { ssSectorOp, 30, 23 },
    { ssXASetTimer, 254, 255 },
    { ssGobjForceSorting, 0, 34 },
    { ssVarSetInfo, 4, 35 },
};
