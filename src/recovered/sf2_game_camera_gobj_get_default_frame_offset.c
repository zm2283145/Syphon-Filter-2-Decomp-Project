#include "sf/recovered.h"

void GameCameraGobjGetDefaultFrameOffset(uint8_t *camera, uint8_t *gobj, int *offset)
{
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    offset[0] = 0;
    offset[1] = 0;
    offset[2] = 0;
    if (gobj && (unsigned char)(gobj[38] - 1) < 2)
        offset[1] = 70;
    if (gobj == *(uint8_t **)(camera + 220)) {
        struct cam { char pad[308]; int current; char pad2[3368]; struct { int mode; char pad[56]; } info[4]; } *cam = (struct cam *)camera;
        int mode = cam->info[cam->current].mode;
        if (iBitArrayTest(4, (uint32_t *)(camera + mode * 224 + 320))) {
            int *stack = (int *)(camera + 4876);
            int v = stack[stack[0]];
            if (v != (int)0x80000001)
                offset[1] = v;
        }
    }
}

