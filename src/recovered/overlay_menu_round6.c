#include "sf/recovered.h"

void MenuFunction_021D4(void)
{
    extern uint16_t menuSourcePair_8011EDE0[2];
    extern uint16_t menuDestinationPair_8014AC40[2];
    extern void MenuCallee_801434C8(void);
    menuDestinationPair_8014AC40[0] = menuSourcePair_8011EDE0[0];
    menuDestinationPair_8014AC40[1] = menuSourcePair_8011EDE0[1];
    MenuCallee_801434C8();
}
