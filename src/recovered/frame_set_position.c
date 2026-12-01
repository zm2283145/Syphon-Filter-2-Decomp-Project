#include "sf/recovered.h"

int32_t EGSFrameSetPosition(SfFrame *frame, const SfFrame *relative,
                            const uint32_t *position)
{
    int32_t result;

    if (frame->node != 0) {
        SfVector3Words12 local;

        result = EGSFrameTransformPoint(position, relative,
            (const SfFrame *)(uintptr_t)
                ((const SfFrameNode *)(uintptr_t)frame->node)->parent,
            local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[0] = local.word[0];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[1] = local.word[1];
        ((SfMatrixTranslation32View *)(uintptr_t)frame->node)->translation.word[2] = local.word[2];
        ((uint8_t *)(uintptr_t)frame->node)[0x2c] = 1;
    } else {
        SfVector3Words12 local;

        result = EGSFrameTransformPoint(position, relative, 0, local.word);
        local.word[1] = 0u - local.word[1];
        ((SfMatrixTranslation32View *)frame)->translation.word[0] = local.word[0];
        ((SfMatrixTranslation32View *)frame)->translation.word[1] = local.word[1];
        ((SfMatrixTranslation32View *)frame)->translation.word[2] = local.word[2];
    }
    return result;
}
