#include "sf/recovered.h"

/* Small mission-overlay routines.  Function and global names come from the
 * prototype SYPHON.MAP where a counterpart exists;names marked AUTHORED
 * have no map counterpart. */

/* AIRBASE.OVL +0x28; registered by AirbaseInit via UseSetLevSpecObjCallback. */
void iAirbaseLevSpecObjCallback(int16_t index)
{
    extern uint8_t *gameObjectsInfo;
    extern SfAddress gPlayerInfo;
    extern void InterfaceCountdownAbort(SfAddress arg);
    extern void WeaponSelect(SfAddress player, int32_t weapon, int32_t flags);
    uint8_t kind = (gameObjectsInfo + index * 76)[42];
    if (kind == 49) {
        InterfaceCountdownAbort((&gPlayerInfo)[54]);
    } else if (kind == 73) {
        WeaponSelect(gPlayerInfo, 19, 0);
    }
}

/* CHINBOSS.OVL +0x28; installed by ChinbossInit. */
void iChinbossFinishInit(uint8_t *object, int32_t event)
{
    extern uint8_t *gameObjectsInfo;
    if (event == 1) {
        int32_t index = *(int16_t *)(object + 2);
        if (*(int16_t *)(gameObjectsInfo + index * 76 + 74) == event) {
            *(uint32_t *)(uintptr_t)*(SfAddress *)(object + 28) |= 0x2000000;
            *(uint32_t *)(uintptr_t)*(SfAddress *)(object + 28) |= 0x800000;
        }
    }
}

/* MOSCOW.OVL +0x28; registered by MoscowInit via DamageSetDestroyedCallback. */
void iMoscowDamageDestroyedCallback(int16_t index)
{
    extern uint8_t *gameObjectsInfo;
    extern void ObjectIDGetPosition(int32_t index, int32_t *out);
    extern void ParticleFireShow(int32_t index, int32_t *position, int32_t value, int32_t mode);
    extern void ParticleFireFade(int32_t index);
    int32_t position[4];
    if (gameObjectsInfo[index * 76 + 42] == 93) {
        ObjectIDGetPosition(index, position);
        ParticleFireShow(index, position, 2048, 2);
        ParticleFireFade(index);
    }
}

/* ARENA1.OVL +0x90 = first arena1.text routine, Arena1Init in the map.
 * Prototype arena1.bss holds mRandXAFlags then mDeadGobj; retail adds one
 * word before them (AUTHORED name arena1Word_8014C9A8). */
void Arena1Init(void)
{
    extern int32_t arena1Word_8014C9A8;
    extern int32_t mRandXAFlags;
    extern int32_t mDeadGobj;
    arena1Word_8014C9A8 = 0;
    mRandXAFlags = 0;
    mDeadGobj = -1;
    SysSoundSetExciteConstant(100);
}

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

/* AIRBASE.OVL +0xA8 (map AirbaseInit). */
void AirbaseInit(void)
{
    UseSetLevSpecObjCallback((uint32_t)(uintptr_t)iAirbaseLevSpecObjCallback);
}

/* CHINBOSS.OVL +0xA4 (map ChinbossInit). */
void ChinbossInit(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    gLevelSpecificFinishGobjInitCallback = iChinbossFinishInit;
}

/* MOSCOW.OVL +0xA4 (map MoscowInit). */
void MoscowInit(void)
{
    DamageSetDestroyedCallback((uint32_t)(uintptr_t)iMoscowDamageDestroyedCallback);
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

/* MOSCOW3.OVL +0x6EC (map Moscow3Init).  +0x600 is iMoscow3FinishInit. */
void Moscow3Init(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    extern void iMoscow3FinishInit(uint8_t *object, int32_t event);
    extern uint8_t fogScrim[];
    extern int16_t numRemainingLights;
    gLevelSpecificFinishGobjInitCallback = iMoscow3FinishInit;
    numRemainingLights = 0;
    EGSDisplayRegisterFogScrim((uint32_t)(uintptr_t)fogScrim);
}

/* GARAGE.OVL +0xF64 (map GarageInit).  +0xE2C is iGarageFinishInit and +0xB8C
 * is iGarageDamageDestroyedCallback; garageByte_8014C920 is an AUTHORED name. */
void GarageInit(void)
{
    extern void (*gLevelSpecificFinishGobjInitCallback)(uint8_t *, int32_t);
    extern void iGarageFinishInit(uint8_t *object, int32_t event);
    extern void iGarageDamageDestroyedCallback(int16_t index);
    extern uint8_t garageByte_8014C920;
    extern uint8_t gSndChopperFlag;
    gLevelSpecificFinishGobjInitCallback = iGarageFinishInit;
    DamageSetDestroyedCallback((uint32_t)(uintptr_t)iGarageDamageDestroyedCallback);
    garageByte_8014C920 = 0;
    gSndChopperFlag = 1;
}