#include "sf/recovered.h"

int32_t EGSFrameSetRotationMatrixParent(void *frame, void *value)
{
#define FRAME_NODE(f) (*(uint8_t **)((uint8_t *)(f) + 32))
#define NODE_PARENT(n) (*(void **)((n) + 32))
    extern int32_t EGSFrameSetRotationYXZ(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetRotationMatrix(void *frame, void *parent, void *value);
    extern int32_t EGSFrameSetPosition_l(void *frame, void *parent, void *value) __asm__("EGSFrameSetPosition");
    if (FRAME_NODE(frame) != 0)
        return EGSFrameSetRotationMatrix(frame, NODE_PARENT(FRAME_NODE(frame)), value);
    else
        return EGSFrameSetRotationMatrix(frame, 0, value);
}

