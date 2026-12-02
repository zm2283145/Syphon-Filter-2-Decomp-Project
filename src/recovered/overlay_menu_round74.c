#include "sf/recovered.h"

int32_t MenuFunction_036E4(void)
{
    extern int32_t menuSelection_8014AC40;
    extern uint8_t menuItems_8014B1F8[];
    extern uint8_t menuEnabled_8011F694;
    extern void MenuCallee_801437B4(uint8_t *item, int32_t state, int32_t mode);
    extern void InitCallee_8008D21C(int32_t sound, int32_t value, int32_t a, int32_t b);
    extern int32_t MenuCallee_801455E0(int32_t selection);
    int32_t selection = menuSelection_8014AC40;
    uint8_t *item = menuItems_8014B1F8 + selection * 12;
    int32_t type = *(int32_t *)item;
    if (type == 2 || type == 3) {
        int32_t status;
        MenuCallee_801437B4(item, 0, 1);
        InitCallee_8008D21C(5, 2, 0, 0);
        status = MenuCallee_801455E0(menuSelection_8014AC40);
        if (status == 2) {
            menuEnabled_8011F694 = 0;
        }
        return 1;
    }
    return 0;
}
