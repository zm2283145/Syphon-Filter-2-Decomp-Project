#include "sf/recovered.h"

int32_t EGSFrameGetLocalAxes(const SfFrame *frame, const SfFrame *relative,
                              SfVector3Words12 *x, SfVector3Words12 *y,
                              SfVector3Words12 *z)
{
    SfMatrixRotation32View matrix;

    EGSFrameGetRotationMatrix(frame, relative, &matrix);
    x->word[0] = (int16_t)matrix.rotation[0];
    x->word[1] = (int16_t)matrix.rotation[3];
    x->word[2] = (int16_t)matrix.rotation[6];
    y->word[0] = (int16_t)matrix.rotation[1];
    y->word[1] = (int16_t)matrix.rotation[4];
    y->word[2] = (int16_t)matrix.rotation[7];
    z->word[0] = (int16_t)matrix.rotation[2];
    z->word[1] = (int16_t)matrix.rotation[5];
    z->word[2] = (int16_t)matrix.rotation[8];
    return 0;
}
