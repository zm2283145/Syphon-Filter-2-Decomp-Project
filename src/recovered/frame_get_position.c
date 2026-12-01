#include "sf/recovered.h"

int32_t EGSFrameGetPosition(const SfFrame *frame, const SfFrame *relative,
                            uint32_t *output)
{
    if (relative == frame) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
    } else if (relative == 0) {
        output[0] = frame->x_14;
        output[1] = frame->y_18;
        output[2] = frame->z_1c;
    } else if (frame == 0) {
        SfMatrixTranslation32View inverse;

        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        output[0] = inverse.translation.word[0];
        output[1] = inverse.translation.word[1];
        output[2] = inverse.translation.word[2];
    } else {
        SfMatrixTranslation32View inverse;

        output[0] = frame->x_14;
        output[1] = frame->y_18;
        output[2] = frame->z_1c;
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        ApplyMatrixLV((const uint8_t *)&inverse, output, output);
        output[0] += inverse.translation.word[0];
        output[1] += inverse.translation.word[1];
        output[2] += inverse.translation.word[2];
    }
    output[1] = 0u - output[1];
    return 0;
}
