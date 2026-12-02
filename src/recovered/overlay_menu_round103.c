#include "sf/recovered.h"

void iCheckForSwappedCD(void)
{
    typedef struct MenuBytePair { uint8_t first, second; } MenuBytePair;
    extern uint8_t MenuGlobal_8014AEF8;
    extern MenuBytePair MenuTable_8014B388[];
    extern int8_t MenuGlobal_8011F608;
    extern void MenuCallee_800A41AC(void);
    extern void MenuCallee_8014A1AC(void);
    extern void MenuCallee_8002C8A0(void);
    extern void MenuCallee_8002A338(int32_t disc, int32_t first, int32_t second);
    int32_t disc = MenuTable_8014B388[MenuGlobal_8014AEF8 - 1].second;
    int32_t selected = 0;
    if (disc >= 8 && disc != 21) {
        selected = disc < 23;
    }
    MenuCallee_800A41AC();
    if (MenuGlobal_8011F608 == selected) {
        MenuCallee_8014A1AC();
        MenuCallee_8002C8A0();
        MenuCallee_8002A338(disc, 1, 1);
    }
}
