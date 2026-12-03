#include "sf/recovered.h"

/* SF2 mission overlay routines (agent ovl-b). Function, global and callee
 * names are the January 2000 prototype SYPHON.MAP names of the matching
 * mission-overlay / main-executable symbols. Struct type and field names are
 * authored observations, not original names, types or layouts. */

void GulagInit(void)
{
}

void Moscow2Init(void)
{
    extern uint32_t fogScrim;
    EGSDisplayRegisterFogScrim((uint32_t)&fogScrim);
}

void iBridgeDamageDestroyedCallback(int16_t index)
{
    extern SF2PlayerInfoView gPlayerInfo;
    extern void InterfaceCountdownAbort(SfAddress value);
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 1
        && ((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 1)
        InterfaceCountdownAbort(gPlayerInfo.countdown_d8);
}

void iDiscoDamageDestroyedCallback(int16_t index, int16_t target)
{
    extern void ObjectIDGetPosition(int16_t index, SfOffset4 *out);
    extern void DamageExplosion(int16_t target, SfOffset4 *position, int32_t flags);
    SfOffset4 position;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 93) {
        ObjectIDGetPosition(index, &position);
        DamageExplosion(target, &position, 0);
    }
}

void iWreckFinishInit(SF2MissionActor *actor)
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

void iTrainDamageDestroyedCallback(int16_t index)
{
    extern void LevelGetPathInfo(int16_t index, int32_t *count,
                                 SF2MissionRecord12 **records);
    extern void NPCShortScream(int16_t id, int32_t mode);
    int32_t count;
    SF2MissionRecord12 *records;
    if (((SF2MissionEntry76 *)gameObjectsInfo)[index].kind == 1) {
        SF2MissionActor *actor = (SF2MissionActor *)gGobjArray[index];
        LevelGetPathInfo(index, &count, &records);
        if (((records[actor->info->record].flags & 0xF00) >> 8) == 7) {
            actor->state[258] = 5;
            NPCShortScream(actor->id, 2);
        }
        if (actor->info->flags & 0x80)
            actor->info->body->value_37 = 20;
        actor->info->body->value_2e = -1;
    }
}

void iColoTimerEndCallback(void)
{
    extern int32_t gLevelGameObjCount;
    extern SF2PlayerInfoView gPlayerInfo;
    extern uint8_t mColoTimerRunning;
    extern void ObjectExplosion(SfVector3Words12 *position, int32_t radius);
    extern void InterfaceCountdownAbort(SfAddress value);
    extern void LevelObjectiveComplete(int32_t value);
    SfVector3Words12 position;
    int32_t found = -1;
    int32_t i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        uint8_t kind = ((SF2MissionEntry76 *)gameObjectsInfo)[i].kind;
        if (kind == 112 || kind == 11) {
            SF2MissionActor *actor;
            if (kind == 11)
                found = i;
            actor = (SF2MissionActor *)gGobjArray[i];
            actor->health->current = -1;
            actor->flags_27 |= 2;
        }
    }
    if (found != -1) {
        SfMatrixTranslation32View *frame = ((SF2MissionActor *)gGobjArray[found])->node->frame;
        position.word[0] = frame->translation.word[0];
        position.word[1] = frame->translation.word[1];
        position.word[2] = frame->translation.word[2];
        position.word[1] = -position.word[1];
        ObjectExplosion(&position, 0x1800);
    }
    InterfaceCountdownAbort(gPlayerInfo.countdown_d8);
    mColoTimerRunning = 0;
    LevelObjectiveComplete(3);
}