#include "sf/recovered.h"

SfAddress EGSListAdd(SfAddress *list, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)listCache;
    if (node) {
        listCache = node->next;
        ((SfListNode *)(uintptr_t)listCache)->previous = 0;
        node->value = value;
        node->next = *list;
        node->previous = 0;
        if (*list)
            ((SfListNode *)(uintptr_t)*list)->previous = (SfAddress)(uintptr_t)node;
        *list = (SfAddress)(uintptr_t)node;
        ++listCount;
        return *list;
    }
    return 0;
}

SfAddress EGSListAddToEnd(SfAddress *list, SfListNode *end, uint32_t value)
{
    SfListNode *node = (SfListNode *)(uintptr_t)listCache;
    if (node) {
        listCache = node->next;
        ((SfListNode *)(uintptr_t)listCache)->previous = 0;
        node->value = value;
        node->next = 0;
        node->previous = 0;
        if (!*list) {
            *list = (SfAddress)(uintptr_t)node;
        } else {
            if (!end) {
                end = (SfListNode *)(uintptr_t)*list;
                while (end->next)
                    end = (SfListNode *)(uintptr_t)end->next;
            }
            end->next = (SfAddress)(uintptr_t)node;
            node->previous = (SfAddress)(uintptr_t)end;
        }
        ++listCount;
        return *list;
    }
    return 0;
}

void EGSListRemove(SfAddress *list, SfListNode *node)
{
    SfAddress address;
    SfAddress previous;
    SfAddress next;
    SfListNode *cache;
    if (!node || !*list)
        return;
    address = (SfAddress)(uintptr_t)node;
    if ((address >> 24) != 0x80 || (address & 0x00ffffffu) < 0x10000u ||
        address > 0x801ff000u || (address & 3))
        return;
    previous = node->previous;
    next = node->next;
    if (previous)
        ((SfListNode *)(uintptr_t)previous)->next = next;
    else
        *list = next;
    if (next)
        ((SfListNode *)(uintptr_t)next)->previous = node->previous;
    cache = (SfListNode *)(uintptr_t)listCache;
    listCache = (SfAddress)(uintptr_t)node;
    cache->previous = (SfAddress)(uintptr_t)node;
    node->previous = 0;
    node->next = (SfAddress)(uintptr_t)cache;
    --listCount;
}
