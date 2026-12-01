#include "sf/recovered.h"

int32_t EGSFrameTransformPoint(const uint32_t *vector, const SfFrame *frame,
                               const SfFrame *relative, uint32_t *output)
{
    SfMatrixTranslation32View matrix;
    int32_t result = EGSFrameGetMatrix(frame, relative, &matrix);

    ApplyMatrixLV((const uint8_t *)&matrix, vector, output);
    output[0] += matrix.translation.word[0];
    output[1] += matrix.translation.word[1];
    output[2] += matrix.translation.word[2];
    return result;
}

int32_t EGSFrameTransformVector(const uint32_t *vector, const SfFrame *frame,
                                const SfFrame *relative, uint32_t *output)
{
    SfMatrixRotation32View matrix;
    int32_t result = EGSFrameGetRotationMatrix(frame, relative, &matrix);

    ApplyMatrixLV((const uint8_t *)&matrix, vector, output);
    return result;
}
