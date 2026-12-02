#include "sf/recovered.h"

int32_t MenuFunction_00B0C(void)
{
    extern SfAddress menuState_8012A574;
    const SfAddress *state = (const SfAddress *)(uintptr_t)menuState_8012A574;
    SfOffset4 values = *(const SfOffset4 *)(uintptr_t)state[3];
    if ((uint32_t)(values.word[0] - 0x899) < 0xD47 &&
        (uint32_t)(values.word[2] + 0xE0F) < 0xE0F) {
        return 2;
    }
    return 1;
}
