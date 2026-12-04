#include "sf/recovered.h"

/* snd_SRAMFree (SYPHON.MAP name; 989snd SPU RAM allocator): rounds the size up to 64 bytes, merges the freed block with
 * any adjacent free node (removing it from the tree) and stores the result in the lowest free slot of the 17-node
 * storage. Ported unchanged from SF3 main-b snd_sram_free.c (gcc-2.8.1-psx). Field names are authored. */

void snd_SRAMFree(uint32_t loc, uint32_t size)
{
    typedef struct SfSRAMNode {
        uint32_t addr_00;
        uint32_t size_04;
        struct SfSRAMNode *list_08;
        struct SfSRAMNode *link_0c;
        struct SfSRAMNode *link_10;
        struct SfSRAMNode *link_14;
    } SfSRAMNode;

    extern SfSRAMNode gSRAMFreeNodeStorage[];

    extern void snd_SRAMRemoveNode(SfSRAMNode *node);

    extern void snd_SRAMAddNode(SfSRAMNode *node);
    int32_t found = 17;
    int32_t i;
    SfSRAMNode *base = gSRAMFreeNodeStorage;
    SfSRAMNode *node;

    if (size & 63) {
        uint32_t up = size + 64;
        size = up - (size & 63);
    }
    for (i = 0; i < 17; i++) {
        if (base[i].list_08) {
            if (base[i].addr_00 + base[i].size_04 == loc) {
                snd_SRAMRemoveNode(&base[i]);
                loc = base[i].addr_00;
                size += base[i].size_04;
                if (i < found)
                    found = i;
            } else if (base[i].addr_00 == loc + size) {
                snd_SRAMRemoveNode(&base[i]);
                size += base[i].size_04;
                if (i < found)
                    found = i;
            }
        } else if (i < found) {
            found = i;
        }
    }    if (found < 17) {
        node = (SfSRAMNode *)(found * 24 + (uint32_t)base);
        node->size_04 = size;
        node->addr_00 = loc;
        node->link_0c = 0;
        node->link_10 = 0;
        node->link_14 = 0;
        snd_SRAMAddNode(node);
    }
}

