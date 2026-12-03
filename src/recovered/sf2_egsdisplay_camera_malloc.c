#include "sf/recovered.h"

int32_t EGSDisplayCameraMalloc(uint8_t *camera, int32_t packet_size)
{
    typedef struct { uint32_t length; SfAddress org; uint32_t offset, point; SfAddress tag; } GsOT;
    extern GsOT gOtblList[] __asm__("gOtbl");
    extern void GsClearOt(uint16_t offset, uint16_t point, GsOT *ot);
    extern uint8_t gINTRFACEHog[];
    extern uint8_t *gOutPacket[2];
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern uint8_t *gInitHeap;
    int32_t ot = camera[9] * 2;
    int32_t bits = camera[10];
    int32_t size = 0;
    int32_t i;

    if (gOtblList[ot].length)
        return 0;
    if (packet_size < 0) {
        int32_t limit = bits;
        int32_t max = 5;
        if (limit > max)
            limit = max;
        bits = limit;
    }
    for (i = ot; i < ot + 2; i++) {
        gOtblList[i].length = bits;
        size = 4 << bits;
        gOtblList[i].org = EGSMemMalloc(size);
        GsClearOt(0, 0, &gOtblList[i]);
    }
    if (packet_size > 0) {
        int32_t bytes = packet_size << 6;
        gOutPacket[1] = gINTRFACEHog;
        gOutPacket[0] = gINTRFACEHog + bytes;
        gPacketAreaSize = bytes;
        gPacketAreaSafeSize = bytes;
        gInitHeap = gOutPacket[0] + bytes;
    }
    return size * 2;
}

