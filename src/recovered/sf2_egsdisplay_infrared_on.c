#include "sf/recovered.h"

/* EGSDisplayInfraredOn: SYPHON.MAP name. Switches the camera to infrared mode: picks the mode's colour from
 * gInfraredColors, sizes the image buffers (11000 bytes, 16500 on levels 8 and 12) and, when infrared was off, carves
 * five image buffers out of the packet area, flags the camera (+6 bit 0x10) and resets the image pointer. */
void EGSDisplayInfraredOn(uint8_t *camera, uint32_t mode)
{
    typedef struct { int32_t f0; int32_t f4; int32_t f8; uint8_t *data; uint8_t pad16[48]; int32_t f64; } SfImage;
    extern uint32_t gInfraredMode;
    extern int32_t gInfraredColor;
    extern int32_t gInfraredColors[];
    extern uint32_t gImageSize;
    extern int32_t gImagePtr;
    extern struct { short level; short pad[7]; } gSysInfo;
    extern SfImage gImages[5];
    extern uint8_t *EGSDisplayPacketAreaMalloc_l(int32_t size) __asm__("EGSDisplayPacketAreaMalloc");
    uint32_t prev = gInfraredMode;
    uint8_t *mem;
    int i;
    uint32_t step;

    gImageSize = 11000;
    gInfraredColor = gInfraredColors[mode];
    gInfraredMode = mode;
    if (gSysInfo.level == 12 || gSysInfo.level == 8)
        gImageSize = 16500;
    if (!prev) {
        mem = EGSDisplayPacketAreaMalloc_l(gImageSize * 5);
        step = gImageSize / 4 * 4;
        *(uint16_t *)(camera + 6) |= 0x10;
        for (i = 0; i < 5; i++) {
            gImages[i].data = mem;
            mem += step;
            gImages[i].f4 = 0;
            gImages[i].f64 = 0;
        }
        gImagePtr = 0;
    }
}