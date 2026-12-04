#include "sf/recovered.h"

/* SysStopXA (SYPHON.MAP 0x8008C4B8, same 240-byte size): stops the playing XA stream - posts the end-of-stream
 * messages for its gobj and for its owner/target pair - then resets the first XA callback record. Field names
 * authored. */

void SysStopXA(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void snd_StopXA(void);
    extern void SysFlushXAId(int32_t id) __asm__("SysFlushXA");
    SfSndCBInfo *cb = mSndCallbackInfo;

    if (mSndCallbackInfo[0].id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo[0].id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    if (mSndCallbackInfo[0].a != -1 && mSndCallbackInfo[0].b != -1) {
        SysPostMessage(mSndCallbackInfo[0].a, 4, 0xFFFF, mSndCallbackInfo[0].b, 0, 0, 0, 0);
    }
    snd_StopXA();
    SysFlushXAId(cb->id);
    cb->state = -1;
    cb->id = -1;
    cb->a = -1;
    cb->b = -1;
    cb->c = 0xFF;
    cb->d = 0x50;
}
