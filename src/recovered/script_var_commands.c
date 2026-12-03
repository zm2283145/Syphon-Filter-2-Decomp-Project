#include "sf/recovered.h"

void ssVarSet(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] = value;
}

uint32_t ssVarIsZero(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == 0;
}

uint32_t ssVarIsNonZero(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] != 0;
}

uint32_t ssVarIsGreaterThan(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] > value;
}

uint32_t ssVarIsLessThan(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] < value;
}

uint32_t ssVarIsEqual(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == value;
}

uint32_t ssWeaponIsEqual(uint16_t var, uint32_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    return (*(uint16_t **)(script + 12))[(uint8_t)var] == value;
}

void ssVarInc(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] += 1;
}

void ssVarDec(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] -= 1;
}

void ssVarAdd(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] += value;
}

void ssVarSub(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] -= value;
}

void ssVarSetPoint(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] = ssData;
}
