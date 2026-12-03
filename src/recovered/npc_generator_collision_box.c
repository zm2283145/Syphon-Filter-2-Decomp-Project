#include "sf/recovered.h"

uint32_t NPCGetGeneratorNumRemaining(uint32_t index)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    index = (index << 4) + (uint32_t)sf_npc_generator_table_8011f5b8;
    return *(uint32_t *)index & 0x7ff;
}

void NPCSetGeneratorMaxActive(uint32_t index, uint32_t limit)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    index = (index << 4) + (uint32_t)sf_npc_generator_table_8011f5b8;
    *(uint32_t *)index = (*(uint32_t *)index & 0xffffc7ffu) | ((limit & 7u) << 11);
}

void NPCSetGeneratorForceFlag(uint32_t index, uint32_t flag)
{
    extern uint8_t *sf_npc_generator_table_8011f5b8;
    index = (index << 4) + (uint32_t)sf_npc_generator_table_8011f5b8;
    *(uint32_t *)index = (*(uint32_t *)index & 0xffffbfffu) | ((flag & 1u) << 14);
}

void iCollisionGobjGetLowCeilingBox(void *gobj, void **out)
{
    uint8_t *model = *(uint8_t **)((uint8_t *)gobj + 12);
    uint8_t *box = *(uint8_t **)(model + 0x160);
    *out = box + 0x160;
}
