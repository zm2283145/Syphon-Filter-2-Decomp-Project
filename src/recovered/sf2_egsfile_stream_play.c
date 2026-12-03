#include "sf/recovered.h"

/* EGSFileStreamPlay: SYPHON.MAP name (port of SF3's match). Starts streaming 'file' (pausing a running stream first),
 * records the end-of-stream callback and sound-only flag and registers checkStreamReadyCallback as a periodic
 * counter callback. Returns 1 for no file, else the first non-zero status, else 0. */
int32_t EGSFileStreamPlay(SfAddress file, uint8_t soundOnly, SfAddress endCallback)
{
    extern uint8_t gPlaySoundOnlyFlag;
    extern SfAddress gEndOfStreamCallback;
    extern int32_t gCheckStreamReadyCallbackID;
    extern void checkStreamReadyCallback(void);
    int status;

    if (file == 0)
        return 1;
    if (gIsStreamingFlag == 1) {
        status = EGSFileStreamPause(0);
        if (status)
            return status;
    }
    gStreamFilePointer = file;
    gEndOfStreamCallback = endCallback;
    gPlaySoundOnlyFlag = soundOnly;
    gIsStreamingFlag = 1;
    status = EGSDeviceCounterSetPeriodicCallback((SfAddress)checkStreamReadyCallback, 1, (SfAddress *)&gCheckStreamReadyCallbackID);
    if (status)
        return status;
    return 0;
}