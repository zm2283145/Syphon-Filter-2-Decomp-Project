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
