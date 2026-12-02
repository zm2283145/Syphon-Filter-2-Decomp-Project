#include "sf/recovered.h"

void NPCDisableGenerator(uint32_t index)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    uint32_t mask = 0xffff7fff;
    uint32_t base = (uint32_t)sf_npc_generator_table_8011f5b8;
    index = (index << 4) + base;
    *(uint32_t *)index &= mask;
}
