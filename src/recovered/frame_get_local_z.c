#include "sf/recovered.h"

int32_t EGSFrameGetLocalZ(const SfFrame *frame, const SfFrame *relative,
                           SfVector3Words12 *output)
{
    SfMatrixRotation32View matrix;

    EGSFrameGetRotationMatrix(frame, relative, &matrix);
    output->word[0] = (int16_t)matrix.rotation[2];
    output->word[1] = (int16_t)matrix.rotation[5];
    output->word[2] = (int16_t)matrix.rotation[8];
    return 0;
}
