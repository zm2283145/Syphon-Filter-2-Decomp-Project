#include "sf/recovered.h"

/* iCobjAdd: SYPHON.MAP name (mCobjInfoUnusedList from the same map); copies a collision object record into a node from the unused list unless its owner is already listed. Ported from SF3 main-b. gcc-2.7.2-psx, assembler -G8. */

uint32_t iCobjAdd(uint8_t *info_, uint8_t *list_)
{
    typedef struct SfCobjNode {
        uint32_t owner_00;
        uint8_t pad_04[3];
        uint8_t pooled_07;
        uint8_t pad_08[8];
        struct SfCobjNode *next_10;
    } SfCobjNode;
    extern SfCobjNode *mCobjInfoUnusedList;
    extern uint32_t iCobjInfoAdd(SfCobjNode *info, SfCobjNode **list);
    SfCobjNode *info = (SfCobjNode *)info_;
    SfCobjNode **list = (SfCobjNode **)list_;
    SfCobjNode *node;
    SfCobjNode *fresh;

    if (mCobjInfoUnusedList == 0)
        return 0;
    node = *list;
    while (node != 0 && node->owner_00 != info->owner_00)
        node = node->next_10;
    if (node->owner_00 == info->owner_00)
        return 0;
    fresh = mCobjInfoUnusedList;
    mCobjInfoUnusedList = fresh->next_10;
    *fresh = *info;
    fresh->pooled_07 = 1;
    iCobjInfoAdd(fresh, list);
    return 1;
}
