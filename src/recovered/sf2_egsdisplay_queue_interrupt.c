#include "sf/recovered.h"

/* EGSDisplayQueueInterrupt: SYPHON.MAP name (port of SF3's match). Queues (or re-arms) a display-frame callback in the
 * 12-entry gDisplayInterruptArray pool linked on gDisplayInterruptList; second == 0x7FFFFFFF re-arms every entry of the
 * callback. sf_egs_display_queue_interrupt_reset_8011ed1c is an AUTHORED name (pool-reset flag, no MAP symbol). */
void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second)
{
    typedef struct {
        SfAddress callback;
        uint32_t count;
        uint32_t arg;
    } DisplayInterrupt;
    typedef struct InterruptNode {
        DisplayInterrupt *item;
        int32_t pad;
        struct InterruptNode *next;
    } InterruptNode;
    extern InterruptNode *gDisplayInterruptList;
    extern uint8_t sf_egs_display_queue_interrupt_reset_8011ed1c;
    extern DisplayInterrupt gDisplayInterruptArray[];
    uint8_t any = second == 0x7FFFFFFF;
    InterruptNode *node = gDisplayInterruptList;
    DisplayInterrupt *slot;
    int i;

    if (sf_egs_display_queue_interrupt_reset_8011ed1c) {
        for (i = 11 * sizeof(DisplayInterrupt); i >= 0; i -= sizeof(DisplayInterrupt))
            *(SfAddress *)((uint8_t *)gDisplayInterruptArray + i) = 0;
        sf_egs_display_queue_interrupt_reset_8011ed1c = 0;
    }
    for (; node != 0; node = node->next) {
        DisplayInterrupt *item = node->item;
        if (item->callback == callback && (any || item->arg == second)) {
            item->count = first;
            if (!any)
                return;
        }
    }
    if (first == 0)
        return;
    for (i = 0; i < 12; i++) {
        slot = &gDisplayInterruptArray[i];
        if (slot->callback == 0)
            break;
    }
    if (i < 12) {
        slot->callback = callback;
        slot->count = first;
        slot->arg = second;
        EGSListAdd((SfAddress *)&gDisplayInterruptList, (uint32_t)slot);
    }
}
