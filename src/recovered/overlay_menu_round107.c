#include "sf/recovered.h"

void iInitializeLevel(void)
{
    typedef struct MenuLevelEntry { SfAddress flag, first, second; } MenuLevelEntry;
    extern MenuLevelEntry MenuTable_8014B288;
    extern uint32_t MenuSource_8014B128;
    extern uint32_t MenuSource_801385D4;
    extern int16_t MenuShort_8012B02C;
    extern int32_t MenuGlobal_8014AC40;
    MenuLevelEntry *entry;
    uint32_t *first;
    uint32_t *second;
    int32_t index;
    entry = &MenuTable_8014B288;
    index = 0;
    second = &MenuSource_8014B128;
    first = &MenuSource_801385D4;
    do {
        entry->flag = 0;
        entry->first = (SfAddress)(uintptr_t)first;
        entry->second = (SfAddress)(uintptr_t)second;
        entry++;
        second++;
        index++;
        first++;
    } while (index < 21);
    MenuGlobal_8014AC40 = MenuShort_8012B02C;
}
