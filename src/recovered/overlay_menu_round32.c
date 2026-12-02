#include "sf/recovered.h"

void MenuFunction_03AB4(void)
{
    extern void MenuCallee_8008D7A0(int32_t mode);
    extern void MenuCallee_8008E0A0(int32_t mode);
    extern uint8_t MenuCallee_8008D804(void);
    extern void MenuCallee_8008D4B8(int32_t a, int32_t b);
    extern int8_t menuFlag_8011F608;
    extern void MenuCallee_8008DBE4(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    int32_t choice;
    MenuCallee_8008D7A0(0);
    MenuCallee_8008E0A0(2);
    if (MenuCallee_8008D804() == 0) {
        MenuCallee_8008D4B8(1, 0x17);
        choice = 0x17B;
        if (menuFlag_8011F608 == 0) {
            choice = 0xB;
        }
        MenuCallee_8008DBE4(choice, 0, 0, 0, 0x50);
    }
}
