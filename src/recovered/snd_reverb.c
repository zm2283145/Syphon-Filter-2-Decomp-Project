#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), reverb. Names from SYPHON.MAP. */

void snd_SetReverbDepth(int16_t left, int16_t right)
{
    extern int16_t gReverbDepthL;
    extern int16_t gReverbDepthR;
    extern uint32_t gAwaitingReverbChange;
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    gReverbDepthL = left;
    gReverbDepthR = right;
    if (gAwaitingReverbChange == 0)
        SpuSetReverbModeDepth(left, right);
}

int32_t snd_SetReverbType(int32_t type)
{
    extern int32_t gReverbType;
    extern int32_t gRevRamUse[];
    extern uint32_t gAwaitingReverbChange;
    void snd_SRAMFree(uint32_t address, uint32_t size);
    int32_t snd_SRAMMarkUsed(uint32_t address, uint32_t size);
    uint8_t *snd_FindMatchingEvent(uint32_t handle, uint32_t sound, int16_t kind);
    void snd_RemoveEvent(uint8_t *event);
    void SpuSetReverbModeDepth(int16_t left, int16_t right);
    void SpuSetReverbModeType(int32_t type);
    int32_t SpuClearReverbWorkArea(int32_t type);
    int32_t SpuSetReverb(int32_t on);
    if (gReverbType)
        snd_SRAMFree(0x80000 - gRevRamUse[gReverbType], gRevRamUse[gReverbType]);
    if (type && snd_SRAMMarkUsed(0x80000 - gRevRamUse[type], gRevRamUse[type]) == 0) {
        if (gReverbType)
            snd_SRAMMarkUsed(0x80000 - gRevRamUse[gReverbType], gRevRamUse[gReverbType]);
        return -15;
    }
    gAwaitingReverbChange = 1;
    snd_RemoveEvent(snd_FindMatchingEvent(0, 1, 10));
    snd_RemoveEvent(snd_FindMatchingEvent(0, 1, 11));
    snd_UnlockEventProcessing();
    SpuSetReverbModeDepth(0, 0);
    SpuSetReverbModeType(type);
    if (type) {
        SpuClearReverbWorkArea(type);
        SpuSetReverb(1);
    } else {
        SpuClearReverbWorkArea(gReverbType);
        SpuSetReverb(0);
    }
    gReverbType = type;
    return 0;
}
