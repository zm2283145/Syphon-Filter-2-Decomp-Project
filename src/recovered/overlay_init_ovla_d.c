#include "sf/recovered.h"

/* INIT.OVL routines recovered by agent ovl-a (round 2); names from SYPHON.MAP unless marked AUTHORED. */

void EGSDisplayReinitCameras(void)
{
    typedef struct { SfAddress head; uint32_t word[2]; } SfDisplayInterrupt;
    extern SfAddress gDisplayInterruptList;
    extern SfAddress gTextureAnimationList;
    extern SfAddress gFlashlightList;
    extern SfAddress gFlashlightFrame;
    extern uint8_t gFlashlightHeadFlag;
    extern SfAddress gFlashEffect;
    extern SfAddress gPointSourceList;
    extern SfAddress gScrimModel;
    extern uint8_t gRearViewFlag;
    extern uint8_t gFogScrimFlag;
    extern SfAddress gInfraredMode;
    extern SfAddress gMonitorCam;
    extern SfDisplayInterrupt gDisplayInterruptArray[12];
    extern SfAddress gPointSourceCount;
    extern int16_t masterAnimCount;
    extern void InitImages(void);
    extern void InitDamagePolys(void);
    int32_t i;
    gCameraID = 0;
    gHMDVertTriplets = 0;
    gDisplayInterruptList = 0;
    gTextureAnimationList = 0;
    gFlashlightList = 0;
    gFlashlightFrame = 0;
    gFlashlightHeadFlag = 1;
    gFlashEffect = 0;
    gPointSourceList = 0;
    gScrimModel = 0;
    gRearViewFlag = 0;
    gFogScrimFlag = 0;
    gInfraredMode = 0;
    gMonitorCam = 0;
    for (i = 132; i >= 0; i -= 12) {
        *(SfAddress *)((uint8_t *)gDisplayInterruptArray + i) = 0;
    }
    gPointSourceCount = 0;
    masterAnimCount = -1;
    InitImages();
    InitDamagePolys();
}

void iLevFileMovies(uint8_t *file)
{
    typedef struct { char buffer[120]; int16_t id; char *name; } SfLevelMovie;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *text);
    SfLevelMovie movie;
    int32_t count = *(int16_t *)file;
    int32_t i = 0;
    uint8_t *cursor;

    movie.name = movie.buffer;
    if (i < count) {
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, &movie.id);
        {
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            movie.name = *(char * volatile *)(file + 4);
            i++;
            length = strlen(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
        if (i < count)
            goto next;
    }
}
