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

void ssGeneratorBegone(uint32_t index)
{
    extern void NPCGeneratorDeactivateNPCsImmediate(uint32_t index);
    index = (uint16_t)index;
    NPCDisableGenerator(index);
    NPCGeneratorDeactivateNPCsImmediate(index);
}

void ssLevelDisableGenerators(void)
{
    extern int32_t gNPCGeneratorCount;
    int32_t i;
    for (i = 0; i < gNPCGeneratorCount; i++) {
        NPCDisableGenerator(i);
    }
}

int32_t ssGeneratorIsDead(uint32_t index)
{
    extern uint32_t NPCGetGeneratorNumAlive(uint32_t index);
    int32_t dead = 0;
    index = (uint16_t)index;
    if (NPCGetGeneratorNumRemaining(index) == 0) {
        dead = NPCGetGeneratorNumAlive(index) == 0;
    }
    return dead;
}
