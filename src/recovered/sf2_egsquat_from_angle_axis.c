#include "sf/recovered.h"

void EGSQuatFromAngleAxis(int *angle_axis, int *quat)
{
    int half = angle_axis[0] / 2;
    int c = rcos(half);
    int s = rsin(half);
    quat[0] = c;
    quat[1] = s * angle_axis[1] / 4096;
    quat[2] = s * angle_axis[2] / 4096;
    quat[3] = s * angle_axis[3] / 4096;
}
