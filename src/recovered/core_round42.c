#include "sf/recovered.h"

void EGSListInit(void)
{
    int32_t i;
    listCount = 0;
    for (i = 0; i < 880; ++i) {
        if (i < 879)
            tempList[i].next = (SfAddress)(uintptr_t)&tempList[i + 1];
        else
            tempList[i].next = 0;
        if (i)
            tempList[i].previous = (SfAddress)(uintptr_t)&tempList[i - 1];
        else
            tempList[i].previous = 0;
        tempList[i].value = 0;
    }
    listCache = (SfAddress)(uintptr_t)tempList;
    __asm__ volatile ("" : : : "memory");
}

void snd_SetGlobalExcite(int32_t value)
{
    if (value >= 128)
        value = 127;
    if (value < 0)
        value = 0;
    sf2_global_excite = value;
    __asm__ volatile ("" : : : "memory");
}

int32_t snd_GetGlobalExcite(void)
{
    return sf2_global_excite;
}
