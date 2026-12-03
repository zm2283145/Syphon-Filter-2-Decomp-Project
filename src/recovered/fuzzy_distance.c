#include "sf/recovered.h"

int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}

int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right)
{
    int32_t x = left[0] - right[0];
    int32_t y;
    int32_t z;
    int32_t temp;
    if (x < 0)
        x = right[0] - left[0];
    y = left[1] - right[1];
    if (y < 0)
        y = right[1] - left[1];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    if (x < y) {
        temp = x;
        x = y;
        y = temp;
    }
    if (x < z) {
        temp = x;
        x = z;
        z = temp;
    }
    return x + ((y + z) >> 2);
}
