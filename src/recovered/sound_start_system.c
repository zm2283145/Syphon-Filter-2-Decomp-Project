#include "sf/recovered.h"

/* SysSoundStartSystem: SYPHON.MAP name by position (between DamageGasCloud's module and iSndRegisterXA) with the same
 * SF2 references (snd_StartSoundSystem, snd_MIDIFunctionsNeeded, snd_AMEFunctionsNeeded, snd_XAFunctionsNeeded,
 * mXAScenesCDLoc, mXADisc, mXAScenes, mXATrash); also calls snd_SetXAStreamMode (SF2 0x800F9F5C; SF3 project's guessed
 * name) and clears mStereoModeFlag (SF3 name). Port of SF3 main-b. */

void SysSoundStartSystem(void)
{
    extern int32_t mXAScenesCDLoc;
    extern int32_t mXADisc;
    extern int32_t mXAScenes;
    extern uint8_t *mXATrash;
    extern uint8_t mStereoModeFlag;
    extern void snd_StartSoundSystem(int32_t mode);
    extern void snd_MIDIFunctionsNeeded(void);
    extern void snd_AMEFunctionsNeeded(void);
    extern void snd_XAFunctionsNeeded(void);
    extern void snd_SetXAStreamMode(int32_t mode);
    snd_StartSoundSystem(0);
    snd_MIDIFunctionsNeeded();
    snd_AMEFunctionsNeeded();
    snd_XAFunctionsNeeded();
    snd_SetXAStreamMode(4);
    mXAScenesCDLoc = -1;
    mXADisc = -1;
    mXAScenes = 0;
    mXATrash = 0;
    mStereoModeFlag = 0;
}