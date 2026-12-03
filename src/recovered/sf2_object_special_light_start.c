#include "sf/recovered.h"

void ObjectSpecialLightStart(int *light, short *data)
{
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    if (light[0] != 12) {
        light[light[0] + 1] = data[1];
        light[0]++;
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
    }
}
