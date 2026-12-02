#include "sf/recovered.h"

int32_t MenuFunction_00BE4(void)
{
    extern SfAddress menuContext_8012A654;
    extern int32_t MenuFunction_00B80(void);
    SfAddress context = menuContext_8012A654;
    int32_t mode = *(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)context + 0x1A0);
    if (mode < 6) {
        return MenuFunction_00B80();
    }
    if (mode < 9) {
        return 2;
    }
    if (mode >= 19) {
        return MenuFunction_00B80();
    }
    if (mode >= 17) {
        return 2;
    }
    return MenuFunction_00B80();
}
