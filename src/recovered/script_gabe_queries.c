#include "sf/recovered.h"

uint32_t ssObjectiveIsEnabled(uint32_t objective)
{
    extern uint8_t *gObjectives;
    uint8_t *state = gObjectives;
    uint32_t result = 0;
    uint32_t mask;
    if (state != 0 && (*(uint32_t *)(state + 12) & (mask = 1u << objective))) {
        result = iObjectiveIsIncomplete(state, mask);
    }
    return result;
}

uint32_t ssBoxIsInUse(uint16_t box)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(box, *(uint32_t *)(*(uint8_t **)(gPlayerInfo + 0x20) + 0x540));
}

uint32_t ssGabeIsRunning(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(3, *(uint32_t *)(gPlayerInfo + 0x10));
}

uint32_t ssGabeIsCrouching(void)
{
    extern uint8_t *gPlayerInfo;
    return iBitArrayTest(0x14, *(uint32_t *)(gPlayerInfo + 0x10));
}
