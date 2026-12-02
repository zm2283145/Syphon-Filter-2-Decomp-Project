#include "sf/recovered.h"

int32_t MenuFunction_00C44(void)
{
    extern SfAddress menuState_8011F570;
    extern int32_t MenuCallee_80142CD0(void);
    SfAddress state = menuState_8011F570;
    if (state != 0 && (*(uint32_t *)(uintptr_t)(state + 4) & 1) != 0) {
        return MenuCallee_80142CD0();
    }
    return 0;
}
