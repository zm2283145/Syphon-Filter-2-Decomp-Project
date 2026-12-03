#include "sf/recovered.h"

/* EGSDisplayPacketAreaMalloc: SYPHON.MAP name (port of SF3's match). Takes half of an 8-byte-rounded block from the end of
 * each packet buffer (gPacketAreaSize / gPacketAreaSafeSize shrink, gPacketAreaMallocSize records the half), moves the
 * current buffer pointer (gOutPacket[1]) and returns the zeroed block behind it. */
void *EGSDisplayPacketAreaMalloc(int32_t size)
{
    extern int32_t gPacketAreaSize;
    extern int32_t gPacketAreaSafeSize;
    extern int32_t gPacketAreaMallocSize;
    extern uint8_t *gOutPacket[2];
    int32_t half;
    int32_t *p;
    int32_t *q;
    int32_t i;

    DrawSync(0);
    size = (size + 8) & ~7;
    half = size >> 1;
    gPacketAreaMallocSize = half;
    gPacketAreaSize -= half;
    gPacketAreaSafeSize -= half;
    gOutPacket[1] = gOutPacket[0] + gPacketAreaSize;
    p = (int32_t *)(gOutPacket[1] + gPacketAreaSize);
    q = p;
    for (i = 0; i < size >> 2; i++)
        *q++ = 0;
    return p;
}