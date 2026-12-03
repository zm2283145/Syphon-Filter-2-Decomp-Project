#include "sf/recovered.h"

int iGameCameraGetFrameFromFrameNumber(uint8_t *camera, int frame)
{
    switch (frame) {
    case 0: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe68);
    }
    case 1: {
        int offset = *(int *)(camera + 0x134) * 60;
        return *(int *)(camera + offset + 0xe6c);
    }
    }
    return 0;
}
