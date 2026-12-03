#include "sf/recovered.h"

/* EGSDisplayCheckInterruptQueue: SYPHON.MAP name (port of SF3's match). Counts down the queued display callbacks (every
 * frame when 'force' or always for arg 0xE0C00000), removing expired entries and calling the due ones unless the level
 * changed meanwhile. sf_level_serial_8012099c is an AUTHORED name (no MAP symbol). */
void EGSDisplayCheckInterruptQueue(uint8_t force)
{
    typedef struct {
        void (*callback)(int32_t);
        int32_t count;
        int32_t arg;
    } DisplayInterrupt;
    typedef struct InterruptNode {
        DisplayInterrupt *item;
        int32_t pad;
        struct InterruptNode *next;
    } InterruptNode;
    extern InterruptNode *gDisplayInterruptList;
    extern int32_t gGameTick;
    extern int32_t gSystemState_l[] __asm__("gSystemState");
    extern int32_t sf_level_serial_8012099c[];
    InterruptNode *node = gDisplayInterruptList;
    InterruptNode *next;
    DisplayInterrupt *item;
    void (*callback)(int32_t);
    int32_t serial = sf_level_serial_8012099c[0];
    int32_t count;

    if (gSystemState_l[0] == 9)
        return;
    while (node != 0) {
        item = node->item;
        next = node->next;
        count = 666;
        if (item->arg == (int32_t)0xE0C00000 || (gGameTick != 0x7FFFFFFF && force))
            count = --item->count;
        if (count < 0) {
            item->callback = 0;
            EGSListRemove((SfAddress *)&gDisplayInterruptList, (SfListNode *)node);
        } else if (count == 0) {
            callback = item->callback;
            item->callback = 0;
            EGSListRemove((SfAddress *)&gDisplayInterruptList, (SfListNode *)node);
            if (sf_level_serial_8012099c[0] == serial && callback != 0)
                callback(item->arg);
        }
        node = next;
    }
}
