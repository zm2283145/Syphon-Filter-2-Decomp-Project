#include "sf/recovered.h"

int32_t InitFunction_0AE08(void *object, int32_t value)
{
    extern uint8_t InitCallee_8008F844(void *object, SfAddress *out);
    SfAddress selected;
    uint8_t status = InitCallee_8008F844(object, &selected);
    if (selected == 0 || status == 0) {
        return 0;
    }
    *(int32_t *)(uintptr_t)(selected + 0x134) = value;
    return 1;
}
