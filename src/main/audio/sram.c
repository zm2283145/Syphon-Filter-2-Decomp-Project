#include "sf/recovered.h"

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

uint32_t snd_SRAMMalloc(uint32_t size)
{
    extern SfAddress gSRAMFreeListHead;
    void snd_SRAMRemoveNode(uint8_t *node);
    void snd_SRAMAddNode(uint8_t *node);
    uint8_t *node;
    uint32_t address, rem;
    uint8_t *head = (uint8_t *)(uintptr_t)gSRAMFreeListHead;
    rem = size & 0x3f;
    if (rem) {
        uint32_t t = size + 0x40;
        size = t - rem;
    }
    node = snd_SRAMSearch(head, size);
    if (node == 0)
        return 0;
again:
    head = snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x10), size);
    if (head) {
        node = head;
        goto again;
    }
    address = *(uint32_t *)node;
    snd_SRAMRemoveNode(node);
    *(uint32_t *)(node + 4) -= size;
    if (*(uint32_t *)(node + 4)) {
        *(uint32_t *)node += size;
        snd_SRAMAddNode(node);
    }
    return address;
}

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

uint32_t snd_SRAMMarkUsed(uint32_t address, uint32_t size)
{
    typedef struct SfSRAMNode24 {
        uint32_t address_00;
        uint32_t size_04;
        uint32_t used_08;
        SfAddress parent_0c;
        SfAddress left_10;
        SfAddress right_14;
    } SfSRAMNode24;
    extern SfSRAMNode24 sram_mark_nodes[] __asm__("gSRAMFreeNodeStorage");
    void snd_SRAMRemoveNode(uint8_t *node);
    void snd_SRAMAddNode(uint8_t *node);
    SfSRAMNode24 *node, *base = sram_mark_nodes;
    int32_t remain = 0;
    uint32_t start = 0;
    int32_t i, slot = 17;
    uint32_t end;
    uint32_t rem = size & 0x3f;
    if (rem) {
        uint32_t t = size + 0x40;
        size = t - rem;
    }
    for (i = 0, end = address + size; i < 17; i++) {
        node = &base[i];
        if (node->used_08) {
            if (address >= node->address_00 && address < node->address_00 + node->size_04) {
                snd_SRAMRemoveNode((uint8_t *)node);
                start = node->address_00;
                if (address == start) {
                    node->address_00 = end;
                    node->size_04 -= size;
                    if (node->size_04)
                        snd_SRAMAddNode((uint8_t *)node);
                    return address;
                }
                if (end == start + node->size_04) {
                    node->size_04 -= size;
                    if (node->size_04)
                        snd_SRAMAddNode((uint8_t *)node);
                    return address;
                }
                remain = node->size_04;
                node->size_04 = address - start;
                snd_SRAMAddNode((uint8_t *)node);
                start = end;
                remain -= node->size_04;
                remain -= size;
            }
        } else if (i < slot) {
            slot = i;
        }
    }
    if (remain) {
        if (slot >= 17)
            return 0;
        if (remain > 0) {
            SfSRAMNode24 *fresh = (SfSRAMNode24 *)((uintptr_t)(slot * 24) + (uintptr_t)base);
            fresh->size_04 = remain;
            fresh->address_00 = start;
            fresh->parent_0c = 0;
            fresh->left_10 = 0;
            fresh->right_14 = 0;
            snd_SRAMAddNode((uint8_t *)fresh);
        }
        return address;
    }
    return 0;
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

void snd_SRAMAddNode(uint8_t *node_bytes)
{
    typedef struct SfSRAMNode {
        uint32_t addr;
        uint32_t size;
        uint32_t in_use;
        struct SfSRAMNode *parent;
        struct SfSRAMNode *smaller;
        struct SfSRAMNode *larger;
    } SfSRAMNode;
    extern SfSRAMNode *sram_free_list_head __asm__("gSRAMFreeListHead");
    extern int32_t gSRAMFreeNodesInUse;
    SfSRAMNode *node = (SfSRAMNode *)node_bytes;
    SfSRAMNode *walk;
    if (node == 0)
        return;
    walk = sram_free_list_head;
    node->in_use = 1;
    gSRAMFreeNodesInUse += 1;
    if (walk == 0) {
        sram_free_list_head = node;
        node->parent = 0;
        return;
    }
    while (1) {
        if (node->size < walk->size) {
            if (walk->smaller == 0) {
                walk->smaller = node;
                node->parent = walk;
                return;
            }
            walk = walk->smaller;
        } else {
            if (walk->larger == 0) {
                walk->larger = node;
                node->parent = walk;
                return;
            }
            walk = walk->larger;
        }
    }
}

uint8_t *snd_SRAMSearch(uint8_t *node, uint32_t size)
{
    if (node == 0)
        return 0;
    if (*(uint32_t *)(node + 4) < size)
        return snd_SRAMSearch((uint8_t *)(uintptr_t)*(SfAddress *)(node + 0x14), size);
    return node;
}
