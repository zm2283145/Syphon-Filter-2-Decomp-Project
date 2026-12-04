#include "sf/recovered.h"

/* TRAIN2.OVL +0x7C: destroyed-object callback registered by Train2Init. */
void iTrain2DamageDestroyedCallback(int16_t index)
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
            if (((SF2MissionEntry76 *)gameObjectsInfo)[index].group == 13)
                npcSetupHooks(index, (SfAddress)SF2Mission_Train2ActorHook, 0, 0);
            else {
                actor->state[258] = 5;
                NPCShortScream(actor->id, 2);
            }
        }
        if (actor->info->flags & 0x80)
            actor->info->body->value_37 = 20;
        actor->info->body->value_2e = -1;
    }
}
