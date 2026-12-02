#include "sf/recovered.h"

void NPCInitData(void)
{
    extern uint8_t npcData_8013490C[];
    extern uint32_t npcSlots_801340D4[];
    extern uint8_t npcFlag_8011F8D0;
    extern int16_t npcIndex_8011F8AC;
    extern void InitCallee_800875C4(int32_t value);
    extern void InitCallee_800875D4(int32_t value);
    int16_t *first;
    int16_t *second;
    uint32_t *third;
    uint8_t *base;
    int32_t i;
    int16_t sentinel;
    uint8_t active;
    int32_t slotSentinel;
    i = 0;
    sentinel = -1;
    active = 2;
    base = npcData_8013490C;
    third = (uint32_t *)(base + 0x20);
    second = (int16_t *)(base + 0xC);
    first = (int16_t *)base;
    for (; i < 6; i++) {
        *first = sentinel;
        *second = 0;
        npcData_8013490C[0x18 + i] = active;
        *third = 0;
        ++third;
        ++second;
        ++first;
    }
    InitCallee_800875C4(0);
    InitCallee_800875D4(0);
    npcFlag_8011F8D0 = 0;
    npcIndex_8011F8AC = -1;
    slotSentinel = -1;
    for (i = 4; i >= 0; --i) {
        npcSlots_801340D4[i] = slotSentinel;
    }
}
