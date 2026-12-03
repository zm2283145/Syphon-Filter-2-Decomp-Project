#include "sf/recovered.h"

int32_t ssGeneratorIsEmpty(uint32_t index)
{
    return NPCGetGeneratorNumRemaining((uint16_t)index) == 0;
}

int32_t ssGeneratorIsInactive(uint32_t index)
{
    extern uint32_t NPCGetGeneratorNumAlive(uint32_t index);
    return NPCGetGeneratorNumAlive((uint16_t)index) == 0;
}

void ssGeneratorEnable(uint32_t index)
{
    extern void NPCEnableGenerator(uint32_t index);
    NPCEnableGenerator((uint16_t)index);
}

void ssGeneratorDisable(uint32_t index)
{
    NPCDisableGenerator((uint16_t)index);
}

void ssGeneratorSetMaxActive(uint32_t index, uint32_t limit)
{
    NPCSetGeneratorMaxActive((uint16_t)index, limit);
}

void ssGeneratorDeactivate(uint32_t index)
{
    extern void NPCGeneratorDeactivateNPCsImmediate(uint32_t index);
    NPCGeneratorDeactivateNPCsImmediate((uint16_t)index);
}
