#include "sf/recovered.h"

void EGSListFlush(SfAddress *list)
{
    SfListNode *node = (SfListNode *)(uintptr_t)*list;
    while (node) {
        SfListNode *next = (SfListNode *)(uintptr_t)node->next;
        EGSListRemove(list, node);
        node = next;
    }
    *list = 0;
}
