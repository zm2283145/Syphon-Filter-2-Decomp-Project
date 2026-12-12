#include "sf/recovered.h"

/* SF2 mission overlay init/finish routines (agent ovl-b), round 6. Function,
 * callee and global names are January 2000 prototype SYPHON.MAP names (module
 * order and sizes agree with the retail overlays). gLevelFlag_8011F6D8,
 * mDiscoState_1008, mLabs1Value_262 and iHwaySetup_384 have no map counterpart and are
 * AUTHORED names. Struct field use is an authored observation. */

void AirbasexInit(void)
{
    extern uint8_t gLevelFlag_8011F6D8;
    gLevelFlag_8011F6D8 = 1;
}

void BridgeInit(void)
{
    DamageSetDestroyedCallback((uint32_t)iBridgeDamageDestroyedCallback);
}

void DiscoInit(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern int32_t mDiscoState_1008;
    extern void iDiscoFinishInit(SF2MissionActor *, int32_t);
    DamageSetDestroyedCallback((uint32_t)iDiscoDamageDestroyedCallback);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iDiscoFinishInit;
    mDiscoState_1008 = 0;
}

void FLOORDISCOObjDispatch(void *object)
{
    extern void LevelCreateGOBJ(int16_t id, int32_t mode);
    SF2MissionActor *actor =
        (SF2MissionActor *)gGobjArray[((int32_t *)object)[2]];
    actor->kind = 0;
    LevelCreateGOBJ(actor->id, 0);
    actor->flags_27 |= 2;
}

void iLabs1FinishInit(SF2MissionActor *actor, int32_t kind)
{
    if (kind == 79)
        ((uint8_t *)actor)[36] |= 0x40;
}

void Labs1Init(int32_t mode)
{
    extern int16_t mLabs1Value_262;
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern int32_t npcCluelessVisibilityOverride;
    extern void iLabs1FinishInit(SF2MissionActor *actor, int32_t kind);
    if (mode != 8) {
        mLabs1Value_262 = 2048;
        gLevelSpecificFinishGobjInitCallback = (SfAddress)iLabs1FinishInit;
        npcCluelessVisibilityOverride = 480;
    }
}

void iSlums2FinishInit(SF2MissionActor *actor, int32_t kind)
{
    extern void LevelGetPathInfo(int16_t index, int32_t *count,
                                 SF2MissionRecord12 **records);
    int32_t count;
    SF2MissionRecord12 *records;
    if (kind == 79) {
        LevelGetPathInfo(actor->id, &count, &records);
        if (records)
            ((uint8_t *)actor)[36] |= 0x40;
    }
}

void Slums2Init(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern void iSlums2FinishInit(SF2MissionActor *actor, int32_t kind);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iSlums2FinishInit;
}
void iWreckFinishInit(SF2MissionActor *actor, int32_t kind)
{
    if (kind == 1
        && ((SF2MissionEntry76 *)gameObjectsInfo)[actor->id].group != 0) {
        ((uint32_t *)actor->info)[1] |= 0x800000;
        npcSetupHooks(actor->id, (SfAddress)wreckBossAction, 0, 0);
    }
}

void WreckInit(void)
{
    extern SF2PlayerInfoView gPlayerInfo;
    extern uint8_t gUsingSndBigFire;
    extern uint8_t gLevelFlag_8011F6D8;
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern void CASRequestAction(int16_t id, int32_t action);
    extern void iWreckFinishInit(SF2MissionActor *actor, int32_t kind);
    if (gContinueLevel[0] == 0)
        CASRequestAction((*(int16_t **)&gPlayerInfo)[1], 114);
    gUsingSndBigFire = 1;
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iWreckFinishInit;
    gLevelFlag_8011F6D8 = 1;
}
void iHwayFinishTGTSpecialInit(SF2MissionActor *actor, int32_t kind)
{
    extern int32_t gLevelGameObjCount;
    if (kind == 93) {
        int32_t group = ((SF2MissionEntry76 *)gameObjectsInfo)[actor->id].group;
        int32_t i;
        for (i = 0; i < gLevelGameObjCount; i++) {
            SF2MissionActor *other = (SF2MissionActor *)gGobjArray[i];
            if (other && other->health->current > 0 && other->kind == 5
                && ((SF2MissionEntry76 *)gameObjectsInfo)[i].group == group) {
                other->flags_27 |= 2;
                other->health->current = -1;
            }
        }
    }
}

void HwayInit(void)
{
    extern SfAddress gLevelSpecificFinishGobjInitCallback;
    extern void iHwayFinishTGTSpecialInit(SF2MissionActor *actor, int32_t kind);
    extern void iHwaySetup_384(void);
    extern void iHwayDamageDestroyedCallback(int16_t index, int16_t killer);
    DamageSetDestroyedCallback((uint32_t)iHwayDamageDestroyedCallback);
    gLevelSpecificFinishGobjInitCallback = (SfAddress)iHwayFinishTGTSpecialInit;
    iHwaySetup_384();
}