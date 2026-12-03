#include "sf/recovered.h"

void ssXAPlay(uint16_t xa)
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
    SysPlayXA(xa, 0, 1, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0, ssXAAttenuation);
    ssXAAttenuation = 0x50;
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

void ssXAPlayGobj(xa, gobj) uint16_t xa; int16_t gobj;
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
    SysPlayXA(id, object, 1, cue, ssXAAttenuation);
    ssXAAttenuation = 80;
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
