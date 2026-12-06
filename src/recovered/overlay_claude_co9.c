#include "sf/recovered.h"

/* Claude overlay matcher round co9: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* FinishSettingUpGameObjects: Finishes every created GOBJ: runs the level-specific finish callback and iFinishGobjInit (0x801621D4) with the object type, then flags (+0x27 |= 0x40) objects whose type and subtype appear in the object-string table. */
void FinishSettingUpGameObjects(void)
{
    struct StrTable { int32_t count; int16_t ids[4]; int16_t ids2[4]; char *str[4]; };
    struct Rt { char pad[0x27]; uint8_t f27; };
    struct GOI { char pad[0x2a]; uint8_t f2a; char pad2[0x4a - 0x2b]; int16_t f4a; };
    extern struct StrTable gObjectStringTable;
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Rt **gRtArray __asm__("gGobjArray");
    extern int32_t gLevelGameObjCount;
    extern void (*gLevelSpecificFinishGobjInitCallback)(struct Rt *rt, int32_t type);
    int32_t n;
    int32_t i;
    int32_t j;
    struct Rt *rt;
    int32_t type;
    int32_t sub;

    n = gObjectStringTable.count;
    for (i = 0; i < gLevelGameObjCount; i++) {
        rt = gRtArray[i];
        if (rt) {
            type = gGOI[i].f2a;
            sub = gGOI[i].f4a;
            if (gLevelSpecificFinishGobjInitCallback)
                gLevelSpecificFinishGobjInitCallback(rt, type);
            func_801621D4(rt, type);
            for (j = 0; j < n; j++) {
                if (gObjectStringTable.ids[j] == type && (gObjectStringTable.ids2[j] == sub || gObjectStringTable.ids2[j] == -1))
                    rt->f27 |= 0x40;
            }
        }
    }
}

/* LevelSpecificInit: Level-specific init for a load phase: phase 8 resets the level callbacks and flags and starts the level countdown when the level data asks for one; other phases set the level alert, start the ambient sounds (now or after the start-of-level movie), call the per-level init hook from the table at 0x80158954, then finish the game objects. */
void LevelSpecificInit(int32_t phase)
{
    struct LevData2 { char pad[0x29]; uint8_t f29; uint16_t f2a; uint8_t f2c; };
    extern struct LevData2 *gLevData2;
    extern int16_t gSysInfo;
    extern uint8_t D_8011F65C;
    extern uint8_t gAddingObjectiveViaQuip;
    extern int32_t D_8011F610;
    extern void *gLevelSpecificFinishGobjInitCallback;
    extern void *D_8011F55C;
    extern uint8_t gUsingSndBigFire;
    extern int16_t gNightVisionGobjID;
    extern int16_t gSneakFailObjID;
    extern int16_t D_8011F6B0;
    extern uint8_t AirbasexLeafActive;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mGameOverFadeFlag;
    extern uint8_t sf_sys_demo_flag_8011F684;
    extern void *gSysMovieDoneCallback;
    extern void (*D_80158954[])(int32_t phase);
    extern void LevelTimerEndCallback();
    extern void SoundStartAmbientsAfterSOLM();
    if (phase == 8) {
        DamageSetDamagedCallback(0);
        DamageSetDestroyedCallback(0);
        D_8011F65C = 1;
        gAddingObjectiveViaQuip = 0;
        D_8011F610 = 0;
        gLevelSpecificFinishGobjInitCallback = 0;
        D_8011F55C = 0;
        gUsingSndBigFire = 0;
        gNightVisionGobjID = -1;
        gSneakFailObjID = -1;
        D_8011F6B0 = -1;
        AirbasexLeafActive = 0;
        mMissionFailedMsgFlag = 0;
        mGameOverMsgFlag = 0;
        mGameOverFadeFlag = 0;
        if (gLevData2->f29 && gLevData2->f2a) {
            D_8011F55C = LevelTimerEndCallback;
            InterfaceStartCountdown(0, (int16_t)gLevData2->f2a, 0, LevelTimerEndCallback);
        }
        return;
    }
    if (gLevData2->f2c)
        npcSetLevelAlert();
    iLevelSoundStartAmbients();
    if (phase == 3 || sf_sys_demo_flag_8011F684)
        SoundStartAmbientsAfterSOLM();
    else
        gSysMovieDoneCallback = SoundStartAmbientsAfterSOLM;
    if (D_80158954[gSysInfo])
        D_80158954[gSysInfo](phase);
    func_8015DF74();
    func_8015E850();
}
