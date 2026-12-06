#include "sf/recovered.h"

/* Claude MAIN matcher round 20: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* EGSMathINT_SolveLinear2VectorEquationForParameters: solves v2 = s*v0 + t*v1 for two parameters: takes the cross product of the first two vectors (OuterProduct0), drops the coordinate of its largest absolute component (z, else x, else y) and passes the remaining two rows of the three vectors as a 2x3 coefficient block to EGSMathINT_Solve2LinearEquationsIn2Unknowns. Fresh C; the input pointer is not const-qualified (a const pointer lets the scheduler hoist the second load above the first store) */
int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *input, uint32_t *output)
{
    extern void OuterProduct0(int32_t *a, int32_t *b, int32_t *out);
    int32_t n[4];
    int32_t c[2][3];
    int32_t i;
    int32_t t;
    int32_t m;

    OuterProduct0(input, input + 4, n);
    n[0] = __builtin_abs(n[0]);
    n[1] = __builtin_abs(n[1]);
    n[2] = __builtin_abs(n[2]);
    t = n[1];
    if (t < n[2])
        t = n[2];
    m = n[0];
    if (m < t)
        m = t;
    if (m == n[2]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4];
            c[1][i] = input[i * 4 + 1];
        }
    } else if (m == n[0]) {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 1];
            c[1][i] = input[i * 4 + 2];
        }
    } else {
        for (i = 0; i < 3; i++) {
            c[0][i] = input[i * 4 + 2];
            c[1][i] = input[i * 4];
        }
    }
    return EGSMathINT_Solve2LinearEquationsIn2Unknowns(&c[0][0], output);
}
