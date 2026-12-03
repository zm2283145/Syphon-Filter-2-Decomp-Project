#include "sf/recovered.h"

/* GameSysLevelStop: SYPHON.MAP name (adapted from SF3's match). Clears gContinueLevel, hides the interfaces, stops songs
 * and sound, stops the level display (and in level 14 clears camera 3's bit 0), clears the display, flushes the running
 * stream requests, zeroes both 1372-byte gPlayerInfo records and resets the interfaces. */
void GameSysLevelStop(void)
{
    typedef struct { uint8_t pad0[6]; uint16_t flags; uint8_t pad8[472]; } EGSCamera;
    extern uint8_t gPlayerInfo[];
    extern uint8_t *gInterface[];
    extern int16_t gSysInfo[];
    extern EGSCamera gCameraArray_v[] __asm__("gCameraArray");
    extern EGSCamera gCameraArray_w[] __asm__("gCameraArray+0");
    extern void EGSDisplayStopLevel(void);
    extern void *memset(void *, int, unsigned int);

    gContinueLevel[0] = 0;
    InterfaceForceOff(0, 0);
    SysStopAllSongs();
    SysStopSound();
    EGSDisplayStopLevel();
    if (gSysInfo[0] == 14)
        gCameraArray_w[3].flags = gCameraArray_v[3].flags & ~1;
    EGSDisplayClear();
    FlushStreamReqList(&gStreamReqListRun);
    memset(gPlayerInfo, 0, 2744);
    if (gInterface[0] != 0) {
        *(int32_t *)(gInterface[0] + 32) = 0;
    }
    gInterface[1] = 0;
}