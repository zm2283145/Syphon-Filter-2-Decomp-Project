#include "sf/recovered.h"

int32_t EGSFrameGetRotationMatrix(const SfFrame *frame, const SfFrame *relative,
                                   SfMatrixRotation32View *output)
{
    extern SfMatrixRotation32View gEGSIdentityMatrix;
    extern int32_t MulMatrix0();
    if (relative == frame) {
        output->rotation[0] = gEGSIdentityMatrix.rotation[0];
        output->rotation[1] = gEGSIdentityMatrix.rotation[1];
        output->rotation[2] = gEGSIdentityMatrix.rotation[2];
        output->rotation[3] = gEGSIdentityMatrix.rotation[3];
        output->rotation[4] = gEGSIdentityMatrix.rotation[4];
        output->rotation[5] = gEGSIdentityMatrix.rotation[5];
        output->rotation[6] = gEGSIdentityMatrix.rotation[6];
        output->rotation[7] = gEGSIdentityMatrix.rotation[7];
        output->rotation[8] = gEGSIdentityMatrix.rotation[8];
    } else if (relative == 0) {
        output->rotation[0] = ((SfMatrixRotation32View *)frame)->rotation[0];
        output->rotation[1] = ((SfMatrixRotation32View *)frame)->rotation[1];
        output->rotation[2] = ((SfMatrixRotation32View *)frame)->rotation[2];
        output->rotation[3] = ((SfMatrixRotation32View *)frame)->rotation[3];
        output->rotation[4] = ((SfMatrixRotation32View *)frame)->rotation[4];
        output->rotation[5] = ((SfMatrixRotation32View *)frame)->rotation[5];
        output->rotation[6] = ((SfMatrixRotation32View *)frame)->rotation[6];
        output->rotation[7] = ((SfMatrixRotation32View *)frame)->rotation[7];
        output->rotation[8] = ((SfMatrixRotation32View *)frame)->rotation[8];
    } else if (frame == 0) {
        TransposeMatrix((const uint8_t *)relative, (uint8_t *)output);
        output->translation[0] = ((SfMatrixRotation32View *)relative)->translation[0];
        output->translation[1] = ((SfMatrixRotation32View *)relative)->translation[1];
        output->translation[2] = ((SfMatrixRotation32View *)relative)->translation[2];
    } else {
        SfMatrixRotation32View inverse;
        TransposeMatrix((const uint8_t *)relative, (uint8_t *)&inverse);
        inverse.translation[0] = ((SfMatrixRotation32View *)relative)->translation[0];
        inverse.translation[1] = ((SfMatrixRotation32View *)relative)->translation[1];
        inverse.translation[2] = ((SfMatrixRotation32View *)relative)->translation[2];
        MulMatrix0(&inverse, frame, output);
    }
    output->translation[0] = 0;
    output->translation[1] = 0;
    output->translation[2] = 0;
    output->rotation[1] = (uint16_t)(0u - output->rotation[1]);
    output->rotation[3] = (uint16_t)(0u - output->rotation[3]);
    output->rotation[5] = (uint16_t)(0u - output->rotation[5]);
    output->rotation[7] = (uint16_t)(0u - output->rotation[7]);
    output->translation[1] = 0u - output->translation[1];
    return 0;
}



