#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* AUTHORED name: TRAIN2.OVL +0x38.  No prototype counterpart: Train2Init registers
 * the routine at +0x7C (iTrain2DamageDestroyedCallback), not this one. */
void SF2Mission_Train2ActorHook(uint8_t *object)
{
    extern void NPCShortScream(int32_t index, int32_t value);
    uint8_t *actor = (uint8_t *)(uintptr_t)*(SfAddress *)(object + 12);
    if (*(uint32_t *)(actor + 340) & 0x40000) {
        actor[258] = 5;
        NPCShortScream(*(int16_t *)(object + 2), 2);
    }
}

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

/* TRAIN2.OVL +0x1D4 (map Train2Init).  The 16-byte initializer at +0x28 is
 * anonymous read-only data in the original (AUTHORED name train2ShakeInit);
 * mShakeInfo is the function-local static "mShakeInfo.390" of the map. */
void Train2Init(void)
{
    extern SfOffset4 train2ShakeInit;
    extern uint8_t mShakeInfo[];
    extern SfAddress gPlayerInfo;
    extern int32_t windForParticles;
    extern int32_t particleWind;
    extern uint8_t externalWindFlag;
    extern uint8_t gSndChopperFlag;
    extern void GameCameraShakeStart(SfAddress camera, uint8_t *info, int32_t duration,
                                     int32_t mode, SfOffset4 *vector, int32_t a, int32_t b);
    extern void snd_SetMIDIRegister(int32_t reg, int32_t value);
    SfOffset4 shake = train2ShakeInit;
    GameCameraShakeStart(*(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)(gPlayerInfo + 32) + 224),
                         mShakeInfo, -1, 3, &shake, 0, 0);
    externalWindFlag = 1;
    (&particleWind)[0] = (&windForParticles)[0];
    (&particleWind)[1] = (&windForParticles)[1];
    (&particleWind)[2] = (&windForParticles)[2];
    DamageSetDestroyedCallback((uint32_t)(uintptr_t)iTrain2DamageDestroyedCallback);
    snd_SetMIDIRegister(5, 1);
    gSndChopperFlag = 1;
}
