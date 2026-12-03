#include "sf/recovered.h"
uint8_t *snd_SRAMSearch(uint8_t *node, uint32_t size)
{
    if (node == 0)
        return 0;
    if (*(uint32_t *)(node + 4) < size)
        return snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x14), size);
    return node;
}

void snd_SRAMInitMalloc(void)
{
    typedef struct SfSRAMNode24 {
        uint32_t word_00;
        uint32_t word_04;
        uint32_t used_08;
        uint32_t word_0c[3];
    } SfSRAMNode24;
    extern SfSRAMNode24 gSRAMFreeNodeStorage[];
    extern SfAddress gSRAMFreeListHead;
    void snd_SRAMFree(uint32_t address, uint32_t size);
    int32_t i;
    gSRAMFreeListHead = 0;
    for (i = 16; i >= 0; i--)
        gSRAMFreeNodeStorage[i].used_08 = 0;
    snd_SRAMFree(0x1040, 0x7EFBF);
}

void snd_SRAMRemoveNode(uint8_t *node)
{
    extern SfAddress gSRAMFreeListHead;
    extern int32_t gSRAMFreeNodesInUse;
    void snd_SRAMAddNode(uint8_t *node);
    uint8_t *parent, *right;
    int32_t in_use;
    if (node) {
        if ((SfAddress)(uintptr_t)node == gSRAMFreeListHead) {
            gSRAMFreeListHead = *(SfAddress *)(node + 0x14);
        } else {
            parent = (uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x0c);
            if (*(SfAddress *)(parent + 0x10) == (SfAddress)(uintptr_t)node)
                *(SfAddress *)(parent + 0x10) = *(SfAddress *)(node + 0x14);
            else
                *(SfAddress *)(parent + 0x14) = *(SfAddress *)(node + 0x14);
        }
        right = (uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x14);
        if (right)
            *(SfAddress *)(right + 0x0c) = *(SfAddress *)(node + 0x0c);
        snd_SRAMAddNode((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x10));
        in_use = gSRAMFreeNodesInUse;
        *(uint32_t *)(node + 8) = 0;
        *(SfAddress *)(node + 0x10) = 0;
        *(SfAddress *)(node + 0x14) = 0;
        gSRAMFreeNodesInUse = in_use - 1;
    }
}
