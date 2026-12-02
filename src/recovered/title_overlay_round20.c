#include "sf/recovered.h"

void iTitleInit(uint32_t *data)
{
    int32_t index;

    EGSMiscMemset(data, 0, 0x1F1D4);
    for (index = 0; index < 7; index++)
        *(int32_t *)((uint8_t *)data + 0x8004 + index * 4) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A90) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A94) = -1;
    *(int32_t *)((uint8_t *)data + 0x9A7C) = 6;
}
