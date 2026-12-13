#include "sf/recovered.h"

extern int32_t EGSMathINT_ValueGetScaleForMultiplication(int32_t value, uint32_t *output);

int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(const int32_t *input, uint32_t *output)
{
    register const int32_t (*matrix)[4] __asm__("$19") = (const int32_t (*)[4])input;
    register volatile uint32_t *solution __asm__("$23") = output;
    register const int32_t (*row)[4] __asm__("$11");
    register int row_index __asm__("$8");
    register int following __asm__("$7");
    register int pass __asm__("$5");
    register int next __asm__("$4");
    register int other __asm__("$10");
    register int adjacent __asm__("$6");
    register const int32_t (*current)[4] __asm__("$9");
    int pivot;
    register uintptr_t pivot_offset __asm__("$3");
    register int32_t ab_y __asm__("$20");
    register int32_t ab_z __asm__("$22");
    register int32_t ab_rhs __asm__("$21");
    register int32_t ac_y __asm__("$16");
    register int32_t z_den __asm__("$17");
    register int32_t z_rhs __asm__("$18");
    register int32_t max_value __asm__("$4");
    register int32_t divisor __asm__("$2");
    register int32_t c_rhs_product __asm__("$4");
    register int32_t c_rhs_factor __asm__("$3");
    uint32_t shift;

#define KEEP_INT(value) __asm__("" : "=r"(value) : "0"(value))
#define CYCLIC(row, output) do {             \
    register int sum __asm__("$3") = (row) + 1; \
    register int mask __asm__("$2");         \
    KEEP_INT(sum);                           \
    mask = sum < 3;                          \
    KEEP_INT(mask);                          \
    mask = -mask;                            \
    KEEP_INT(mask);                          \
    (output) = sum & mask;                   \
} while (0)
#define ABS_IN(result, value) do {          \
    (result) = (value);                     \
    if ((value) < 0) {                     \
        (result) = -(uint32_t)(result);     \
        KEEP_INT(result);                   \
    }                                      \
    KEEP_INT(result);                       \
} while (0)

    KEEP_INT(matrix);
    KEEP_INT(solution);
    row_index = 0;
    KEEP_INT(row_index);
    row = matrix;
    KEEP_INT(row);
    following = 1;
    KEEP_INT(following);
    do {
        {
            register int mask __asm__("$2");
            __asm__("move %0,$0" : "=r"(pass) : "r"(row_index));
            pivot = row_index;
            __asm__("" : "=r"(pivot) : "0"(pivot), "r"(pass));
            __asm__("slti %0,%1,3" : "=r"(mask) : "r"(following), "r"(pivot));
            KEEP_INT(mask);
            adjacent = following & -mask;
            KEEP_INT(adjacent);
            current = row;
            KEEP_INT(current);
        }
        do {
            other = adjacent;
            if (pass == 0) {
                next = adjacent;
                KEEP_INT(next);
                CYCLIC(next, other);
            } else {
                CYCLIC(other, next);
            }
            __asm__("" : "=r"(next), "=r"(other) : "0"(next), "1"(other));
            if ((*current)[0] && matrix[next][1] && matrix[other][2])
                break;
        } while (++pass < 2);
        if (matrix[pivot][0] && matrix[next][1]) {
            int32_t usable = matrix[other][2];
            __asm__("" : "=r"(pivot) : "0"(pivot), "r"(usable));
            pivot_offset = (unsigned)pivot * sizeof(*matrix);
            if (usable)
                goto pivot_found;
        }
        ++row;
        ++row_index;
        ++following;
    } while (row_index < 3);
    pivot_offset = (unsigned)pivot * sizeof(*matrix);
pivot_found:
    KEEP_INT(pivot_offset);
    {
        register const int32_t *a __asm__("$3") = (const int32_t *)(pivot_offset + (uintptr_t)matrix);
        register const int32_t *b __asm__("$4");
        register uintptr_t offset __asm__("$4");
        register int32_t ay __asm__("$9");
        register int32_t bx __asm__("$5");
        register int32_t ax __asm__("$6");
        register int32_t az __asm__("$8");
        register int32_t ar __asm__("$7");
        register int32_t m __asm__("$2");
        register int32_t p __asm__("$16"), q __asm__("$15");
        register int32_t r __asm__("$14"), s __asm__("$13");
        register int32_t t __asm__("$12"), u __asm__("$11");
        register const int32_t *c __asm__("$3");
        register int32_t cx __asm__("$4");
        register int32_t cy_left __asm__("$10");
        register int32_t cy_right __asm__("$9");
        register int32_t cz_left __asm__("$8");
        register int32_t cz_right __asm__("$5");
        KEEP_INT(a);
        offset = (unsigned)next * sizeof(*matrix);
        KEEP_INT(offset);
        b = (const int32_t *)(offset + (uintptr_t)matrix);
        KEEP_INT(b);
        ay = a[1];
        bx = b[0];
        KEEP_INT(ay);
        KEEP_INT(bx);
        p = (uint32_t)ay * bx;
        ax = a[0];
        KEEP_INT(ax);
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[1]), "r"(p));
        q = (uint32_t)ax * m;
        __asm__("lw %0,%1" : "=r"(az) : "m"(a[2]), "r"(q));
        r = (uint32_t)az * bx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[2]), "r"(r));
        s = (uint32_t)ax * m;
        __asm__("lw %0,%1" : "=r"(ar) : "m"(a[3]), "r"(s));
        t = (uint32_t)ar * bx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(b[3]), "r"(t));
        u = (uint32_t)ax * m;

        {
            register uintptr_t c_offset __asm__("$3") = (unsigned)other * sizeof(*matrix);
            KEEP_INT(c_offset);
            c = (const int32_t *)(c_offset + (uintptr_t)matrix);
        }
        KEEP_INT(c);
        cx = c[0];
        KEEP_INT(cx);
        cy_left = (uint32_t)ay * cx;
        KEEP_INT(cy_left);
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[1]), "r"(cy_left));
        cy_right = (uint32_t)ax * m;
        KEEP_INT(cy_right);
        __asm__("" : "=r"(az) : "0"(az), "r"(cy_right));
        cz_left = (uint32_t)az * cx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[2]), "r"(cz_left));
        cz_right = (uint32_t)ax * m;
        KEEP_INT(cz_right);
        __asm__("" : "=r"(ar) : "0"(ar), "r"(cz_right));
        c_rhs_product = (uint32_t)ar * cx;
        __asm__("lw %0,%1" : "=r"(m) : "m"(c[3]), "r"(c_rhs_product));
        /* Keep the trailing product in LO while taking the other magnitudes. */
        __asm__("nop\n\tmult %3,%4" : "=r"(c_rhs_product), "=r"(p)
                : "0"(c_rhs_product), "r"(ax), "r"(m), "1"(p));
        __asm__("" : "=r"(r), "=r"(t), "=r"(cy_left), "=r"(cz_left)
                : "0"(r), "1"(t), "2"(cy_left), "3"(cz_left), "r"(p));
        ab_y = (uint32_t)p - q;
        ab_z = (uint32_t)r - s;
        ab_rhs = (uint32_t)t - u;
        ac_y = (uint32_t)cy_left - cy_right;
        __asm__("" : "=r"(cz_right) : "0"(cz_right), "r"(ac_y));
        z_den = (uint32_t)cz_left - cz_right;
    }

    {
        register int32_t azc_y __asm__("$6");
        register int32_t azc_z __asm__("$5");
        register int32_t azc_rhs __asm__("$3");
        register int32_t azb_y __asm__("$4");
        register int32_t azb_z __asm__("$8");
        register int32_t azb_rhs __asm__("$7");
        ABS_IN(azc_z, z_den);
        ABS_IN(azb_z, ab_z);
        ABS_IN(azb_rhs, ab_rhs);
        ABS_IN(azc_y, ac_y);
        __asm__("mflo %0" : "=r"(c_rhs_factor) : "r"(c_rhs_product), "r"(azc_y));
        z_rhs = (uint32_t)c_rhs_product - c_rhs_factor;
        KEEP_INT(z_rhs);
        ABS_IN(azb_y, ab_y);
        ABS_IN(azc_rhs, z_rhs);
        if (azc_z < azc_rhs)
            azc_z = azc_rhs;
        azc_rhs = azc_y;
        if (azc_y < azc_z)
            azc_rhs = azc_z;
        azc_z = azb_rhs;
        if (azb_rhs < azc_rhs)
            azc_z = azc_rhs;
        azc_rhs = azb_z;
        if (azb_z < azc_z)
            azc_rhs = azc_z;
        max_value = azb_y;
        if (azb_y < azc_rhs)
            max_value = azc_rhs;
    }
    EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
    if (shift) {
        divisor = 1U << shift;
        KEEP_INT(divisor);
        ab_y /= divisor;
        ab_z /= divisor;
        ab_rhs /= divisor;
        ac_y /= divisor;
        z_den /= divisor;
        z_rhs /= divisor;
    }

    {
        register int32_t rhs_product __asm__("$3");
        register int32_t rhs_factor __asm__("$6");
        register int32_t rhs_abs __asm__("$3");
        register int32_t den_product __asm__("$4");
        register int32_t den_factor __asm__("$2");
        den_product = (uint32_t)ab_z * ac_y;
        KEEP_INT(den_product);
        den_factor = (uint32_t)ab_y * z_den;
        KEEP_INT(den_factor);
        rhs_product = (uint32_t)ab_rhs * ac_y;
        KEEP_INT(rhs_product);
        __asm__("nop\n\tnop\n\tmult %2,%3" : "=r"(rhs_product)
                : "0"(rhs_product), "r"(ab_y), "r"(z_rhs));
        __asm__("" : "=r"(den_product) : "0"(den_product), "r"(rhs_product));
        z_den = (uint32_t)den_product - den_factor;
        ABS_IN(max_value, z_den);
        __asm__("mflo %0" : "=r"(rhs_factor) : "r"(rhs_product), "r"(max_value));
        z_rhs = (uint32_t)rhs_product - rhs_factor;
        ABS_IN(rhs_abs, z_rhs);
        if (max_value < rhs_abs)
            max_value = rhs_abs;
    }
    EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
    if (shift) {
        divisor = 1U << shift;
        KEEP_INT(divisor);
        z_den /= divisor;
        z_rhs /= divisor;
    }

    {
        register int32_t y_den __asm__("$16") = (uint32_t)ab_y * z_den;
        register int32_t y_rhs __asm__("$20");
        register int32_t z_in_y_units __asm__("$21");
        int32_t y_cross;
        register const int32_t *first __asm__("$3");
        register uint32_t x_den __asm__("$3");
        register int32_t x_value __asm__("$2");
        register int32_t left __asm__("$2");
        register int32_t right __asm__("$3");
        register int32_t y_abs __asm__("$3");
        register int32_t z_abs __asm__("$5");
        KEEP_INT(y_den);
        left = (uint32_t)ab_rhs * z_den;
        KEEP_INT(left);
        right = (uint32_t)ab_z * z_rhs;
        KEEP_INT(right);
        __asm__("nop\n\tnop\n\tmult %2,%3" : "=r"(right)
                : "0"(right), "r"(ab_y), "r"(z_rhs));
        ABS_IN(max_value, y_den);
        y_cross = (uint32_t)left - right;
        y_rhs = y_cross;
        ABS_IN(y_abs, y_rhs);
        __asm__("mflo %0" : "=r"(z_in_y_units) : "r"(y_abs));
        ABS_IN(z_abs, z_in_y_units);
        if (y_abs < z_abs)
            y_abs = z_abs;
        if (max_value < y_abs)
            max_value = y_abs;
        EGSMathINT_ValueGetScaleForMultiplication(max_value, &shift);
        if (shift) {
            divisor = 1U << shift;
            KEEP_INT(divisor);
            y_den /= divisor;
            y_rhs /= divisor;
            z_in_y_units /= divisor;
        }
        KEEP_INT(pivot);
        {
            register uintptr_t offset __asm__("$3") = (unsigned)pivot * sizeof(*matrix);
            KEEP_INT(offset);
            first = (const int32_t *)(offset + (uintptr_t)matrix);
        }
        KEEP_INT(first);
        {
            register int32_t coefficient __asm__("$2") = first[0];
            register int32_t first_product __asm__("$6");
            register int32_t constant_product __asm__("$5");
            register int32_t z_product __asm__("$6");
            register int32_t y_product __asm__("$4");
            KEEP_INT(coefficient);
            first_product = (uint32_t)coefficient * y_den;
            KEEP_INT(first_product);
            solution[0] = first_product;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[3]), "m"(solution[0]));
            constant_product = (uint32_t)coefficient * y_den;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[2]), "r"(constant_product));
            z_product = (uint32_t)coefficient * z_in_y_units;
            __asm__("lw %0,%1" : "=r"(coefficient) : "m"(first[1]), "r"(z_product));
            y_product = (uint32_t)coefficient * y_rhs;
            x_den = solution[0];
            solution[2] = y_den;
            solution[3] = y_rhs;
            solution[4] = z_den;
            solution[5] = z_rhs;
            __asm__("" : "=r"(constant_product) : "0"(constant_product), "m"(solution[5]));
            x_value = (uint32_t)constant_product - z_product - y_product;
        }
        ((uint32_t *)solution)[1] = x_value;
        __asm__("" : : : "$30");
        if (x_den) {
            if (!solution[2])
                return 1;
            if (solution[4])
                return 0;
        }
    }
    return 1;
#undef ABS_IN
#undef CYCLIC
#undef KEEP_INT
}
