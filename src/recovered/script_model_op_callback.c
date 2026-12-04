#include "sf/recovered.h"

/* ssModelOpCallback: SYPHON.MAP name (SF2 port of the SF3 main-b source; SF2 has no second HMD block). Stream-complete
   callback for script model op 1/2: registers the streamed HMD on the waiting gobj's model record and posts message 1/2. */

void ssModelOpCallback(void)
{
    struct SfMocHeader {
        uint8_t pad_00[16];
        int32_t word_10;
        int32_t pad_14;
        int32_t word_18;
        uint8_t pad_1c[12];
    };
    struct SfMocModel {
        uint8_t pad_00[32];
        uint8_t *hmd_20;
        uint8_t *hmd2_24;
        uint32_t flags_28;
    };
    extern int16_t gStreamingModelGobjID;
    extern int16_t gStreamingModelSlot;
    extern SfHog gStreamingHog;
    extern uint8_t *gStreamingModel;
    extern struct SfMocHeader gModelHeaders[];
    extern void EGSDisplayRegisterHMD(uint8_t *hmd);
    struct SfMocModel *model = *(struct SfMocModel **)(*(uint8_t **)((uint8_t *)gGobjArray[gStreamingModelGobjID] + 8) + 16);
    uint8_t *hmd;

    EGSHogGetBlock(&gStreamingHog, 0, (SfAddress *)&gStreamingModel);
    hmd = gStreamingModel;
    EGSDisplayRegisterHMD(hmd);
    model->hmd_20 = gStreamingModel;
    model->flags_28 &= ~0x800000;
    *(int32_t *)(hmd + 16) = gModelHeaders[gStreamingModelSlot].word_10;
    *(int32_t *)(hmd + 24) = gModelHeaders[gStreamingModelSlot].word_18;
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)gStreamingModelGobjID | 0x200000, 0, 0, 0);
}