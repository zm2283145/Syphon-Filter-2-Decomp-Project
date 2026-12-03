#include "sf/recovered.h"

int32_t EGSFrameGetMatrix(const SfFrame *frame, const SfFrame *relative,
                          SfMatrixTranslation32View *output)
{
    extern SfMatrixTranslation32View gEGSIdentityMatrix;
    extern void CompMatrixLV(SfMatrixTranslation32View *, const SfFrame *, SfMatrixTranslation32View *);
    SfMatrixTranslation32View inverse;

    if (relative == frame) {
        *output = gEGSIdentityMatrix;
    } else if (relative == 0) {
        *output = *(const SfMatrixTranslation32View *)frame;
    } else if (frame == 0) {
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, output);
    } else {
        EGSMath_MatrixInvert((const SfMatrixTranslation32View *)relative, &inverse);
        CompMatrixLV(&inverse, frame, output);
    }
    ((int16_t *)output)[1] = -((int16_t *)output)[1];
    ((int16_t *)output)[3] = -((int16_t *)output)[3];
    ((int16_t *)output)[5] = -((int16_t *)output)[5];
    ((int16_t *)output)[7] = -((int16_t *)output)[7];
    ((int32_t *)output)[6] = -((int32_t *)output)[6];
    return 0;
}
