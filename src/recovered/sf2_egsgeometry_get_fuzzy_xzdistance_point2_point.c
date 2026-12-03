#include "sf/recovered.h"

int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance)
{
    int x = left[0] - right[0];
    int z;
    int sum;
    int diff;
    int half;
    int quarter;
    if (x < 0)
        x = right[0] - left[0];
    z = left[2] - right[2];
    if (z < 0)
        z = right[2] - left[2];
    sum = x + z;
    diff = x - z;
    half = sum >> 1;
    quarter = sum >> 2;
    if (diff < 0)
        diff = z - x;
    if (diff < half)
        sum -= quarter;
    else if (half + quarter >= diff)
        sum -= sum >> 3;
    *distance = sum;
    return 0;
}
