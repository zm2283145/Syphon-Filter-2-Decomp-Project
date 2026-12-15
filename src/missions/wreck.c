#include "sf/recovered.h"

void wreckBossAction(SF2MissionActor *actor)
{
    SfVector3Words12 position;
    SfMatrixTranslation32View *frame = actor->node->frame;
    position.word[0] = frame->translation.word[0];
    position.word[1] = frame->translation.word[1];
    position.word[2] = frame->translation.word[2];
    position.word[1] = -position.word[1];
    if (actor->health->current > 0 && actor->state[258] != 5)
        actor->state[258] = 4;
    else
        actor->state[258] = 5;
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
