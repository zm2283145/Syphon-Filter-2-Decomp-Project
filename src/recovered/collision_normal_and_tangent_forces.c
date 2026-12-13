#include "sf/recovered.h"

/* Pick up to three independent contact normals, moving the selected faces to
 * the front. Split the normal component among them and return the tangent via out. */
int iCollisionGetNormalAndTangentForces(int32_t *force, int32_t *out, SfLosVector *direction, int32_t *mag,
                                        uint8_t **faces, int32_t *count)
{
    typedef struct {
        int x, y, z, pad;
    } Vec;
    typedef struct {
        Vec normal, tangent, axis, test, basis[3];
        int dot, check;
    } Work;
    typedef struct {
        uint8_t pad[68];
        Vec normal;
        uint8_t unused[20];
        Vec reaction;
        int weight;
    } Contact;
    extern Vec forceBasis[];
    extern int forceWeights[];
    extern void OuterProduct12(Vec *, Vec *, SfLosVector *);
    extern int EGSMath_VectorModulus(int *, int *);
    extern int32_t EGSMathINT_SolveLinear2VectorEquationForParameters(int32_t *, uint32_t *);
    Work w;
    int scalars[2];
    int n = 0, best, j, minimum;
#define F (*(Vec *)force)
#define D (*(Vec *)direction)
#define NORMAL(i) (*(Vec *)(faces[i] + 68))
#define REACTION(i) (((Contact *)faces[i])->reaction)
#define WEIGHT(i) (((Contact *)faces[i])->weight)
#define DOT(a, b) (EGSMathFIXMul((a).x, (b).x) + EGSMathFIXMul((a).y, (b).y) + EGSMathFIXMul((a).z, (b).z))
#define MUL(v, a, k)                                                                                       \
    (v).x = EGSMathFIXMul((a).x, k);                                                                       \
    (v).y = EGSMathFIXMul((a).y, k);                                                                       \
    (v).z = EGSMathFIXMul((a).z, k)
#define DIV(v, a, k)                                                                                       \
    (v).x = EGSMathFIXDiv((a).x, k);                                                                       \
    (v).y = EGSMathFIXDiv((a).y, k);                                                                       \
    (v).z = EGSMathFIXDiv((a).z, k)
#define SUB(v, a, b)                                                                                       \
    (v).x = (a).x - (b).x;                                                                                 \
    (v).y = (a).y - (b).y;                                                                                 \
    (v).z = (a).z - (b).z
#define ZERO(v)                                                                                            \
    (v).x = 0;                                                                                             \
    (v).y = 0;                                                                                             \
    (v).z = 0
/* Retail spills the first coefficient before the contact store, the rest after it. */
#define ASSIGN(i)                                                                                          \
    {                                                                                                      \
        int weight = EGSMathFIXDiv(forceWeights[2 * i + 1], forceWeights[2 * i]);                          \
        register int factor __asm__("$5") = scalars[0];                                                    \
        int y;                                                                                             \
        if (i == 0) {                                                                                      \
            scalars[1] = weight;                                                                           \
            WEIGHT(i) = weight;                                                                            \
        } else {                                                                                           \
            WEIGHT(i) = weight;                                                                            \
            scalars[1] = weight;                                                                           \
        }                                                                                                  \
        forceBasis[i].x = EGSMathFIXMul(forceBasis[i].x, factor);                                          \
        forceBasis[i].y = EGSMathFIXMul(forceBasis[i].y, scalars[0]);                                      \
        forceBasis[i].z = EGSMathFIXMul(forceBasis[i].z, scalars[0]);                                      \
        REACTION(i).x = EGSMathFIXMul(forceBasis[i].x, scalars[1]);                                        \
        y = EGSMathFIXMul(forceBasis[i].y, scalars[1]);                                                    \
        factor = scalars[1];                                                                               \
        REACTION(i).y = y;                                                                                 \
        REACTION(i).z = EGSMathFIXMul(forceBasis[i].z, factor);                                            \
    }
    do {
        /* The first pass inherits stack contents (including padding) when no face qualifies.
         * Later passes carry the previous tangent in those same slots. */
        __asm__("" : "=m"(w.tangent), "=m"(w.normal.pad) : "m"(w.tangent), "m"(w.normal.pad));
        switch (n) {
        case 0:
            w.axis = F;
            break;
        case 1:
            w.axis = w.tangent;
            break;
        case 2:
            w.axis = w.tangent;
            break;
        }
        best = -1;
        minimum = 0x7fffffff;
        for (j = n; j < *count; j++) {
            w.test = NORMAL(j);
            w.dot = DOT(w.axis, w.test);
            if (((!n && w.dot < 0) || w.dot < -13088) && w.dot < minimum) {
                switch (n) {
                case 0:
                    best = j;
                    minimum = w.dot;
                    break;
                case 1:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        best = j;
                        minimum = w.dot;
                    }
                    break;
                case 2:
                    w.check = DOT(w.basis[0], w.test);
                    if (abs(w.check) < 3851) {
                        w.check = DOT(w.basis[1], w.test);
                        if (abs(w.check) < 3851) {
                            best = j;
                            minimum = w.dot;
                        }
                    }
                    break;
                }
            }
        }
        if (best >= 0) {
            uint8_t *tmp;
            w.basis[n] = NORMAL(best);
            switch (n) {
            case 0:
                MUL(w.normal, w.basis[0], minimum);
                SUB(w.tangent, F, w.normal);
                break;
            case 1:
                OuterProduct12(&w.basis[1], &w.basis[0], direction);
                GTEMath_VectorNormal((uint32_t *)direction, (uint32_t *)direction);
                *mag = DOT(F, D);
                {
                    int x = EGSMathFIXMul(direction->vx, *mag);
                    register int y __asm__("$4") = direction->vy;
                    w.tangent.x = x;
                    w.tangent.y = EGSMathFIXMul(y, *mag);
                    w.tangent.z = EGSMathFIXMul(direction->vz, *mag);
                }
                SUB(w.normal, F, w.tangent);
                break;
            case 2:
                w.normal = F;
                ZERO(w.tangent);
                break;
            }
            tmp = faces[best];
            faces[best] = faces[n];
            faces[n] = tmp;
            n++;
        }
    } while (n < 3 && best >= 0);
    switch (n) {
    case 1:
        EGSMath_VectorModulus(&w.tangent.x, mag);
        if (*mag) {
            DIV(D, w.tangent, *mag);
        } else {
            ZERO(D);
        }
        break;
    case 2:
        break;
    case 3:
        *mag = 0;
        ZERO(D);
        break;
    }
    *count = n;
    *(Vec *)out = w.tangent;
    switch (*count) {
    case 1:
        REACTION(0) = w.normal;
        WEIGHT(0) = 4096;
        break;
    case 2:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[2], w.normal, scalars[0]);
        EGSMathINT_SolveLinear2VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        break;
    case 3:
        forceBasis[0] = NORMAL(0);
        forceBasis[1] = NORMAL(1);
        forceBasis[2] = NORMAL(2);
        EGSMath_VectorModulus(&w.normal.x, scalars);
        DIV(forceBasis[3], w.normal, scalars[0]);
        EGSMathINT_SolveLinear3VectorEquationForParameters(&forceBasis[0].x, (uint32_t *)forceWeights);
        ASSIGN(0);
        ASSIGN(1);
        ASSIGN(2);
        break;
    }
#undef F
#undef D
#undef NORMAL
#undef REACTION
#undef WEIGHT
#undef DOT
#undef MUL
#undef DIV
#undef SUB
#undef ZERO
#undef ASSIGN
    return 1;
}
