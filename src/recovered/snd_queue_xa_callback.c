#include "sf/recovered.h"

/* iSndQueueXACB (SYPHON.MAP): flushes the queued-XA record mSndCallbackInfo[1], posting its end message first if it holds
 * an id. SF2 port of SF3 main-b snd_queue_xa_callback.c (-G16 keeps every access a separate lui/at address). */


/* mSndCallbackInfo1 = mSndCallbackInfo[1] (SYPHON.MAP array, 16-byte records), the queued-XA record, declared as
 * its own 16-byte object so that -G16 keeps every access a separate lui/at address (no address CSE). */

void iSndQueueXACB(void)
{
    typedef struct SfSndCBInfo {
        int32_t state;
        int16_t a;
        int16_t b;
        int16_t id;
        int16_t pad;
        uint8_t c;
        uint8_t d;
        uint8_t pad2[2];
    } SfSndCBInfo;

    extern SfSndCBInfo mSndCallbackInfo1;
    if (mSndCallbackInfo1.id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo1.id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    mSndCallbackInfo1.id = -1;
    mSndCallbackInfo1.a = -1;
    mSndCallbackInfo1.b = -1;
    mSndCallbackInfo1.c = 0xFF;
    mSndCallbackInfo1.state = -1;
    mSndCallbackInfo1.d = 0x50;
}


