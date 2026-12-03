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
