#include "sf/recovered.h"

uint32_t EGSDebugInit(uint32_t value)
{
    sf2_debug_flags.flag_02 = (uint8_t)value;
    return 0;
}

uint32_t EGSDeviceCounterInitSystemClock(void)
{
    sf2_clock_counter_word = 0;
    gCounterCallbackList = 0;
    gIsCounterCallbackCodeInProgress = 0;
    VSyncCallback((SfAddress)(uintptr_t)sf2_clock_callback_entry);
    return 0;
}

void SYSRelocInit(void)
{
    int32_t index;
    for (index = 0; index < 132; index++) {
        SfDispatchWord20View *entry =
            (SfDispatchWord20View *)(uintptr_t)gDispatchFunctions[index];
        if (entry->word_14 == 1)
            entry->word_14 = 0;
    }
}
