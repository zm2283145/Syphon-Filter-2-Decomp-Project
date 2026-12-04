#include "sf/recovered.h"

/* checkStreamReadyCallback: SYPHON.MAP name. Periodic counter callback registered by EGSFileStreamPlay: once the CD
 * reports ready (CdSync status 2) it unregisters itself, seeks to the stream start (stream file +12, CdlSetloc) and
 * starts CdRead2 (mode 0xC0 for sound-only streams, else 0x1C0), retrying up to 10 times; on failure it raises
 * file error 37 and pauses the stream, otherwise sound-only streams get checkEndOfStreamCallback every 3 ticks. */
void checkStreamReadyCallback(void)
{
    extern uint8_t gPlaySoundOnlyFlag;
    extern uint32_t gCheckEndOfStreamCallbackID;
    extern uint32_t gCheckStreamReadyCallbackID;
    extern int32_t EGSDeviceCounterUnsetPeriodicCallback(uint32_t id);
    extern int32_t CdRead2(int32_t mode);
    extern void checkEndOfStreamCallback(void);
    uint8_t result[8];
    int32_t status = 0;
    int32_t tries = 0;

    CdSync(1, result);
    if (result[0] != 2)
        return;
    if (gCheckStreamReadyCallbackID != 0)
        EGSDeviceCounterUnsetPeriodicCallback(gCheckStreamReadyCallbackID);
    gCheckStreamReadyCallbackID = 0;
    while (status == 0) {
        if (++tries > 10)
            break;
        status = CdControl(2, (SfCdLocation *)((uint8_t *)gStreamFilePointer + 12), 0);
        if (status == 1)
            status = CdRead2(gPlaySoundOnlyFlag == 1 ? 192 : 448);
    }
    if (status == 0) {
        fileCallErrorCallback(37);
        EGSFileStreamPause(1);
        return;
    }
    if (gPlaySoundOnlyFlag == 1 && gCheckEndOfStreamCallbackID == 0)
        EGSDeviceCounterSetPeriodicCallback((SfAddress)checkEndOfStreamCallback, 3, &gCheckEndOfStreamCallbackID);
}