#include "sf/recovered.h"

void CameraResetFrameInfo(uint8_t *camera, int index, int32_t value, void *pos_arg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfVector;
    extern void iCameraUpdateFrameInfo(uint8_t *info);
    SfVector *pos = pos_arg;
    uint8_t *info = *(uint8_t **)(camera + 156) + index * 140;

    *(int32_t *)info = value;
    if (pos != 0) {
        *(SfVector *)(info + 116) = *pos;
    }
    iCameraUpdateFrameInfo(info);
    *(int32_t *)(info + 20) = 0;
    *(int32_t *)(info + 24) = 0;
    *(int32_t *)(info + 28) = 0;
    *(int32_t *)(info + 36) = 0;
    *(int32_t *)(info + 40) = 0;
    *(int32_t *)(info + 44) = 0;
    *(int32_t *)(info + 68) = 0;
    *(int32_t *)(info + 72) = 0;
    *(int32_t *)(info + 76) = 0;
    *(int32_t *)(info + 84) = 0;
    *(int32_t *)(info + 88) = 0;
    *(int32_t *)(info + 92) = 0;
}
