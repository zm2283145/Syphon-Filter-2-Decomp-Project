#include "sf/recovered.h"

void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t mMstrVol[];
    extern void snd_SetMasterVolume(int32_t, int32_t);
    if (volume <= 0)
        volume = 1;
    else if (volume >= 0x80)
        volume = 0x7F;
    mMstrVol[index] = volume;
    snd_SetMasterVolume(index, volume);
}

void SysPauseXA(uint32_t value)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void iSndXACB();
    extern void SysStopXA();
    extern void snd_PauseXA(int32_t);
    SfSndCBInfo *cb = &mSndCallbackInfo[0];
    uint8_t mode = value;
    if (mode == 2) {
        if (cb->state == -5)
            SysStopXA();
    } else if (mode != 0) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            cb->state = -5;
            snd_PauseXA(1);
        }
    } else if (cb->state == -5) {
        cb->state = -6;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
}

void SysSoundClearCBINFO(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    SfSndCBInfo *p;
    int32_t i;
    for (i = 0; i < 3; i++) {
        p = &mSndCallbackInfo[i];
        p->state = -1;
        p->id = -1;
        p->a = -1;
        p->b = -1;
        p->c = 0xFF;
        p->d = 0x50;
    }
}

void SysSoundQueueXA(int16_t id)
{
    extern uint8_t mSndCallbackInfo[];
    extern void iSndQueueXACB();
    *(int32_t *)(mSndCallbackInfo + 0x10) = -3;
    *(int16_t *)(mSndCallbackInfo + 0x14) = -1;
    *(int16_t *)(mSndCallbackInfo + 0x16) = -1;
    mSndCallbackInfo[0x1C] = 0xFF;
    *(int16_t *)(mSndCallbackInfo + 0x18) = id;
    mSndCallbackInfo[0x1D] = 0x50;
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 100, 0);
}

int32_t SysSoundPlayQueuedXA(int32_t gobj_id, int32_t index)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern SfAddress *gGobjArray_far;
    extern void SysPlayXA(int32_t, SfAddress, int32_t, int32_t, int32_t);
    if (mSndCallbackInfo[1].state != -3) {
        if (gobj_id != -1)
            SysPostMessage(gobj_id, 4, 0xFFFF, index, 0, 0, 0, 0);
        mSndCallbackInfo[1].a = -1;
        mSndCallbackInfo[1].b = -1;
        mSndCallbackInfo[1].c = 0xFF;
        mSndCallbackInfo[1].d = 0x50;
        return 0;
    }
    mSndCallbackInfo[1].state = -4;
    mSndCallbackInfo[1].a = gobj_id;
    mSndCallbackInfo[1].c = 1;
    mSndCallbackInfo[1].d = 0x50;
    mSndCallbackInfo[1].b = index;
    SysPlayXA(mSndCallbackInfo[1].id, gGobjArray_far[index], 1, 0, 0x50);
    return 1;
}
