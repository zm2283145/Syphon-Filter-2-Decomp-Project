#include "sf/recovered.h"

/* SysExeTickQueueTimer: SYPHON.MAP name (port of SF3 main-a's match). Queues (or re-arms) a per-tick timer: an existing
 * entry with the same callback and argument gets the new tick count, or is removed when ticks == 0; otherwise a free
 * entry of the 16-entry exeTickTimerArray pool is filled and linked into exeTickTimerList. */
void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t arg)
{
    typedef struct { void *callback; int32_t ticks; int32_t arg; } SfTickTimer;
    extern SfAddress exeTickTimerList;
    extern SfTickTimer exeTickTimerArray[16];
    SfListNode *node;
    SfTickTimer *timer;
    int32_t i;

    for (node = (SfListNode *)exeTickTimerList; node != 0; node = (SfListNode *)node->next) {
        timer = (SfTickTimer *)node->value;
        if (timer->callback == callback && timer->arg == arg) {
            if (ticks == 0) {
                EGSListRemove(&exeTickTimerList, node);
                timer->callback = 0;
            } else {
                timer->ticks = ticks;
            }
            return;
        }
    }
    if (ticks == 0) {
        return;
    }
    for (i = 0; i < 16; i++) {
        timer = &exeTickTimerArray[i];
        if (timer->callback == 0) {
            break;
        }
    }
    timer->callback = callback;
    timer->ticks = ticks;
    timer->arg = arg;
    EGSListAdd(&exeTickTimerList, (uint32_t)timer);
}