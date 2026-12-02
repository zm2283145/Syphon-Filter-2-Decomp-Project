#include "sf/recovered.h"

extern int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(
    const int32_t *input, uint32_t *output);

int32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const int32_t *input, uint32_t *output)
{
    int32_t coefficients[12];
    int32_t vector;
    for (vector = 0; vector < 4; ++vector) {
        coefficients[vector] = input[vector * 4];
        coefficients[vector + 4] = input[vector * 4 + 1];
        coefficients[vector + 8] = input[vector * 4 + 2];
    }
    return EGSMathINT_Solve3LinearEquationsIn3Unknowns(coefficients, output);
}
