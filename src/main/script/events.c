#include "sf/recovered.h"

void ssXARadio(uint16_t xa, uint32_t radio)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern int16_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAAttenuation;
    extern void PlayerRequestRadio(uint32_t xa, uint32_t radio, uint32_t value);
    uint8_t *script;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    PlayerRequestRadio(xa, radio, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0);
    ssXAAttenuation = 0x50;
}

void ssXAPlayGobjLow(xa, gobj) uint16_t xa; int16_t gobj;
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern int16_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAAttenuation;
    extern SfAddress *gGobjArray_far[] __asm__("gGobjArray");
    void SysPlayXA();
    uint8_t *script;
    SfAddress object;
    uint32_t cue;
    uint32_t id;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    id = xa;
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    object = gGobjArray_far[0][gobj];
    if (xa & 0x1000) {
        cue = (*(uint16_t **)(script + 12))[(uint8_t)xa];
    } else {
        cue = 0;
    }
    SysPlayXA(id, object, 0, cue, ssXAAttenuation);
    ssXAAttenuation = 80;
}

void ssXAPlayLow(uint16_t xa)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern int16_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAAttenuation;
    extern void SysPlayXA(uint32_t xa, SfAddress gobj, uint32_t priority, uint32_t value, int32_t attenuation);
    uint8_t *script;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    SysPlayXA(xa, 0, 0, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0, ssXAAttenuation);
    ssXAAttenuation = 0x50;
}

void ssXAAttenuate(uint32_t value)
{
    extern int16_t ssXAAttenuation;
    ssXAAttenuation = value;
}

void ssXAStop(void)
{
    extern void SysStopXA(void);
    SysStopXA();
}

void ssXASetTimer(uint32_t frames)
{
    SysXASetFrameCB((uint16_t)frames);
}

void ssMonitorLink(uint32_t npc, uint32_t link)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)npc];
    *(uint32_t *)(object + 4) = link;
}

void ssMonitorOn(uint32_t monitor, uint32_t on)
{
    SysPostMessage(on ? 0x10 : 0x11, 2, 0xFFFE, (uint16_t)monitor, 0, 0, 0, 0);
}

void ssCameraSector(uint32_t sector, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x8000, (uint16_t)sector, 0, 0, 0, 0);
}

void ssCameraObjectOn(uint32_t object, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x2000, (uint16_t)object, 0, 0, 0, 0);
}

void ssCameraObjectOff(uint32_t object, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x1000, (uint16_t)object, 0, 0, 0, 0);
}

void ssCameraLens(uint32_t lens, uint32_t camera)
{
    SysPostMessage(15, 2, camera | 0x800, (uint16_t)lens, 0, 0, 0, 0);
}

void ssTimerSet(uint32_t timer, uint32_t value)
{
    extern uint8_t *ssCurrentScript;
    (*(int16_t **)(ssCurrentScript + 16))[(uint16_t)timer] = value;
}

void ssDo(void)
{
}

void ssNightVision(uint32_t on)
{
    extern uint8_t *sf_gPlayerInfo_221 __asm__("gPlayerInfo");
    extern void CASRequestAction(int32_t index, uint32_t action);
    if ((uint16_t)on) {
        CASRequestAction(*(int16_t *)(sf_gPlayerInfo_221 + 2), 0x7F);
    } else {
        CASRequestAction(*(int16_t *)(sf_gPlayerInfo_221 + 2), 0x80);
    }
}

void ssFogTerrain(uint32_t near, uint32_t far)
{
    extern uint32_t gTerrainFog[];
    gTerrainFog[0] = (far << 16) | (uint16_t)near;
}

void ssFogObjects(uint32_t near, uint32_t far)
{
    extern uint32_t gObjectFog[];
    gObjectFog[0] = (far << 16) | (uint16_t)near;
}

void ssSceneryOp(uint32_t op, uint32_t value)
{
    extern int16_t ssSceneryId;
    if (ssSceneryId >= 0) {
        SysPostMessage(15, 2, ((uint16_t)op << 12) | value, ssSceneryId, 0, 0, 0, 0);
    }
}

void ssMoviePlay(uint32_t movie)
{
    extern void SysScriptPlayMovie(uint32_t movie);
    SysScriptPlayMovie((uint16_t)movie);
}

void ssSndSetReverb(uint32_t depth, uint32_t value)
{
    SysSoundSetReverbDepth((uint16_t)depth, value);
}

void ssHelicopterAttachNpc(uint32_t npc, uint32_t helicopter)
{
    SysPostMessage(0x12, 5, helicopter, (uint16_t)npc, 0, 0, 0, 0);
}

void ssOnScreenTimerStop(void)
{
    extern uint8_t gPlayerInfo[];
    extern void InterfaceCountdownAbort(SfAddress countdown);
    InterfaceCountdownAbort(*(SfAddress *)(gPlayerInfo + 0xD8));
}

void ssOnScreenTimerStart(uint32_t seconds)
{
    extern void LevelTimerEndCallback(void);
    extern void InterfaceStartCountdown(uint32_t a, int32_t seconds, uint32_t c, void (*callback)(void));
    InterfaceStartCountdown(0, (int16_t)seconds, 0, LevelTimerEndCallback);
}

void ssOnScreenTimerSetParameterAndDeath(uint32_t parameter, uint32_t death)
{
    extern void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death);
    LevelTimerSetParameterAndDeath((uint16_t)parameter, death);
}

void ssNpcFlashlight(uint32_t npc, uint32_t on)
{
    extern void NPCFlashlightToggle(SfAddress gobj, uint32_t on);
    NPCFlashlightToggle(gGobjArray[(int16_t)npc], (uint8_t)on);
}
