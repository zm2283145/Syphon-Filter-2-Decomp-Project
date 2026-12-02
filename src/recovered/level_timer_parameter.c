#include "sf/recovered.h"

extern SfAddress sf_level_timer_target_word;

void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death)
{
    ((uint8_t *)(uintptr_t)sf_level_timer_target_word)[45] = parameter;
    ((uint8_t *)(uintptr_t)sf_level_timer_target_word)[18] = death;
}
