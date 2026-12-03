#include "sf/recovered.h"

int EGSDeviceCounterUnsetPeriodicCallback(int *callback)
{
    int *node;
    int *previous;
    uint8_t saved;
    if (callback == 0)
        return 1;
    node = (int *)gCounterCallbackList;
    saved = gIsCounterCallbackCodeInProgress;
    gIsCounterCallbackCodeInProgress = 1;
    previous = 0;
    while (node && node != callback) {
        previous = node;
        node = (int *)node[3];
    }
    if (node == 0) {
        gIsCounterCallbackCodeInProgress = saved;
        return 1;
    }
    if (previous == 0)
        gCounterCallbackList = node[3];
    else
        previous[3] = node[3];
    node[1] = 0xcacacaca;
    gIsCounterCallbackCodeInProgress = saved;
    return 0;
}
