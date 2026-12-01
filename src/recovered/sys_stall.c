#include "sf/recovered.h"

void StallOverlayCallback(void)
{
    gStallLoaded = 1;
}

void SysStall(const char *name, uint32_t unused, SfAddress callback)
{
    char buffer[24];

    if (sf2_system_state != 9) {
        SysStatePush(9);
        gStallLoaded = 0;
        InterfaceSetMode(0, 11);
        if (sf2_system_state - 11u < 2u) {
            gStallFaded = 1;
        } else {
            InterfaceSetDoneCallback(0, (SfAddress)(uintptr_t)StallFadeCallback);
            gStallFaded = 0;
        }
        gStallCallback = callback;
        gStallTicks = 0;
        SysPauseXA(1);
        if (name) {
            sprintf(buffer, &sf2_stall_name_format, name);
            strcpy(gStallName, buffer);
            SysStreamTextureCacheOverlay(buffer,
                                        (SfAddress)(uintptr_t)StallOverlayCallback);
        } else {
            gStallLoaded = 1;
        }
    }
}

void SysStallCheck(void)
{
    gStallTicks = (int16_t)((uint16_t)gStallTicks + 1u);
    if (!gStallFaded && gStallTicks > 30) {
        gStallFaded = 1;
    } else if (gStallTicks > 75) {
        SysLoadOverlay(gStallName, sf2_texture_cache_base, 0);
        gStallLoaded = 1;
    }
    if (gStallLoaded && gStallFaded) {
        ((void (*)(void))(uintptr_t)gStallCallback)();
    }
}
