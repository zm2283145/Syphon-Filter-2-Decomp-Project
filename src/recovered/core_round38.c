#include "sf/recovered.h"

uint32_t EGSMath_VectorGetModulusAndNormalize(const SfOffset4 *vector,
                                             uint32_t *normal)
{
    SfOffset4 local;
    volatile uint32_t dot;
    register uint32_t first __asm__("$16");
    uint32_t second, third;
    local = *vector;
    GTEMath_VectorNormal(local.word, normal);
    first = (uint32_t)EGSMathFIXMul((int32_t)local.word[0], (int32_t)normal[0]);
    second = (uint32_t)EGSMathFIXMul((int32_t)local.word[1], (int32_t)normal[1]);
    third = (uint32_t)EGSMathFIXMul((int32_t)local.word[2], (int32_t)normal[2]);
    __asm__("" : "=r"(first), "=r"(second)
                : "0"(first), "1"(second), "r"(third));
    first += second;
    first += third;
    dot = first;
    return first & (0u - ((int32_t)first > 0));
}
