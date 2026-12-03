#include "sf/recovered.h"

/* EGSDisplayMalloc: SYPHON.MAP name. Allocates the display memory: the sort info ((gHMDVertTriplets + 4) * 36 bytes),
 * each camera's ordering tables (EGSDisplayCameraMalloc, 480-byte cameras; the HMD ordering table before the last one
 * unless flagged), then splits what is left of size (less 2 KB) into the two packet buffers. Returns the packet count
 * (bytes per buffer / 40), also stored in gMaxPackets. */
int32_t EGSDisplayMalloc(int32_t size, uint8_t flag)
{
    extern int16_t gHMDVertTriplets_s __asm__("gHMDVertTriplets");
    extern uint8_t *gInitHeap;
    extern SfAddress gSortInfo;
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern int32_t gPacketAreaMallocSize;
    extern uint8_t *gOutPacket[2];
    extern int16_t gMaxPackets;
    extern int32_t HMDInitOT(void);
    int32_t used;
    int32_t half;
    int32_t count;
    int i;

    gInitHeap = 0;
    used = (gHMDVertTriplets_s + 4) * 36;
    gSortInfo = EGSMemMalloc(used);
    for (i = 0; i < gCameraID; i++) {
        if (!flag && i == gCameraID - 1)
            used += HMDInitOT();
        used += EGSDisplayCameraMalloc(gCameraArray + i * 480, -(flag != 0));
    }
    half = (size - used - 2048) >> 1;
    gPacketAreaSize = half & ~7;
    gPacketAreaSafeSize = half & ~7;
    gPacketAreaMallocSize = 0;
    count = half / 40;
    gOutPacket[1] = (uint8_t *)EGSMemMalloc(-gPacketAreaSize);
    gOutPacket[0] = (uint8_t *)EGSMemMalloc(-gPacketAreaSize);
    gMaxPackets = count;
    return count;
}

