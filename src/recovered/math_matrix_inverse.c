#include "sf/recovered.h"

uint32_t EGSMath_MatrixInvert(const SfMatrixTranslation32View *input,
                             SfMatrixTranslation32View *output)
{
    SfVector3Words12 translation;

    TransposeMatrix((const uint8_t *)input, (uint8_t *)output);
    output->translation.word[0] = input->translation.word[0];
    output->translation.word[1] = input->translation.word[1];
    output->translation.word[2] = input->translation.word[2];
    translation.word[0] = input->translation.word[0];
    translation.word[1] = input->translation.word[1];
    translation.word[2] = input->translation.word[2];
    translation.word[0] = 0u - translation.word[0];
    translation.word[1] = 0u - translation.word[1];
    translation.word[2] = 0u - translation.word[2];
    ApplyMatrixLV((const uint8_t *)output, translation.word, translation.word);
    output->translation.word[0] = translation.word[0];
    output->translation.word[1] = translation.word[1];
    output->translation.word[2] = translation.word[2];
    return 0;
}

uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixTranslation32View *matrix,
                                          uint32_t *output)
{
    SfMatrixTranslation32View inverse;

    EGSMath_MatrixInvert(matrix, &inverse);
    ApplyMatrixLV((const uint8_t *)&inverse, vector, output);
    output[0] += inverse.translation.word[0];
    output[1] += inverse.translation.word[1];
    output[2] += inverse.translation.word[2];
    return 0;
}
