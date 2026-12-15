#include "sf/recovered.h"

uint32_t EGSTextureCreate(uint32_t *texture)
{
    extern void GsGetTimInfo(uint32_t *data, uint32_t *output);
    uint32_t *data = (uint32_t *)texture[0];
    uint32_t *info = &texture[3];
    if (data == 0 || data[0] != 16)
        return 19;
    GsGetTimInfo(data + 1, info);
    texture[10] = 0;
    ((uint8_t *)texture)[9] = 0;
    ((uint8_t *)texture)[8] = 0;
    return 0;
}

int EGSTextureLoad(uint8_t *texture)
{
    struct rect { short x, y, w, h; };
    struct texinfo { unsigned int flags; struct rect image; uint32_t *pixels; struct rect clut; uint32_t *palette; };
    extern void LoadImage(struct rect *, uint32_t *);
    struct rect image;
    struct rect clut;
    struct texinfo *info;
    DrawSync(0);
    info = (struct texinfo *)(texture + 12);
    if (!info)
        return 19;
    image.x = info->image.x;
    image.y = info->image.y;
    image.w = info->image.w;
    image.h = info->image.h;
    LoadImage(&image, info->pixels);
    if ((info->flags >> 3) & 1) {
        clut.x = info->clut.x;
        clut.y = info->clut.y;
        clut.w = info->clut.w;
        clut.h = info->clut.h;
        LoadImage(&clut, info->palette);
    }
    texture[9] = 1;
    return 0;
}

int EGSTextureCreateSprite(uint8_t *tex, uint8_t *spr, int x, int y, int16_t w, uint16_t h)
{
    typedef struct { uint16_t offx; uint16_t offy; } Position;
    extern Position POSITION;
    extern uint16_t GetTPage_l(int tp, int abr, int x, int y) __asm__("GetTPage");
    int fmt;
    int shift;
    unsigned int tpage;

    if (tex == 0) {
        return 19;
    }
    fmt = *(uint32_t *)(tex + 12) & 3;
    shift = 2 - fmt;
    tpage = GetTPage_l(fmt, 0, *(int16_t *)(tex + 16), *(int16_t *)(tex + 18));
    *(uint32_t *)spr = fmt << 24;
    *(int16_t *)(spr + 4) = x - POSITION.offx;
    *(int16_t *)(spr + 6) = y - POSITION.offy;
    tpage &= 0x1f;
    if (w == 0) {
        *(uint16_t *)(spr + 8) = *(uint16_t *)(tex + 20) << shift;
    } else {
        *(uint16_t *)(spr + 8) = w;
    }
    if (h == 0) {
        *(uint16_t *)(spr + 10) = *(uint16_t *)(tex + 22);
    } else {
        *(uint16_t *)(spr + 10) = h;
    }
    *(uint16_t *)(spr + 12) = tpage;
    *(int16_t *)(spr + 24) = *(uint16_t *)(spr + 8) >> 1;
    *(int16_t *)(spr + 26) = *(uint16_t *)(spr + 10) >> 1;
    if (tpage < 16) {
        spr[14] = (*(int16_t *)(tex + 16) - tpage * 64) << shift;
    } else {
        spr[14] = (*(int16_t *)(tex + 16) - (tpage - 16) * 64) << shift;
    }
    spr[15] = *(uint16_t *)(tex + 18);
    *(uint16_t *)(spr + 16) = *(uint16_t *)(tex + 28);
    *(uint16_t *)(spr + 18) = *(uint16_t *)(tex + 30);
    spr[20] = 128;
    spr[21] = 128;
    spr[22] = 128;
    *(int32_t *)(spr + 32) = 0;
    *(int16_t *)(spr + 28) = 4096;
    *(int16_t *)(spr + 30) = 4096;
    *(int32_t *)(spr + 36) = 0;
    return 0;
}

int EGSTextureGetSpriteXY(unsigned short *sprite, unsigned short *xy)
{
    extern unsigned short POSITION[];
    if (!sprite)
        return 22;
    xy[0] = sprite[2] + POSITION[0];
    xy[1] = sprite[3] + POSITION[1];
    return 0;
}

int32_t EGSTextureSetSpriteTransparency(uint32_t *sprite, uint32_t mode)
{
    if (sprite == 0)
        return 0x16;
    sprite[0] &= ~0x40000000u;
    sprite[0] &= ~0x10000000u;
    sprite[0] &= ~0x20000000u;
    if (mode != 4u) {
        sprite[0] |= 0x40000000u;
        sprite[0] |= (mode & 3u) << 28;
    }
    return 0;
}

void EGSMemInit(SfAddress end)
{
    register SfAddress remaining __asm__("$2") = end;
    register SfAddress base __asm__("$3") =
        (SfAddress)(uintptr_t)sf2_static_chunk_start;
    gEndOfMemory = remaining;
    remaining -= base;
    __asm__("" : "=r"(remaining) : "0"(remaining));
    gStaticChunk = base;
    base += remaining;
    gStaticChunkCurrent = base;
    gStaticChunkEnd = base;
    __asm__ volatile ("" : : : "memory");
}

void EGSMemRegisterVariableOverlayEnd(SfAddress end)
{
    gStaticChunk = end;
    __asm__ volatile ("" : : : "memory");
}

uint32_t EGSMemAvail(void)
{
    return gStaticChunkCurrent - gStaticChunk;
}

SfAddress EGSMemMalloc(int32_t size)
{
    uint32_t count = (uint32_t)size;
    SfAddress current = gStaticChunkCurrent;
    SfAddress address;
    uint8_t clear = 1;
    if (size < 0) {
        clear = 0;
        count = 0u - count;
    }
    if (!count)
        return 0;
    address = current - count;
    address -= address & 3u;
    gStaticChunkCurrent = address;
    if (clear)
        memset((void *)(uintptr_t)address, 0, count);
    return address;
}

void EGSMemFree(SfAddress address)
{
    gStaticChunkCurrent = address;
    __asm__ volatile ("" : : : "memory");
}

void EGSMemSetHeap(SfAddress address)
{
    gStaticChunkCurrent = address;
    __asm__ volatile ("" : : : "memory");
}

SfAddress EGSMemGetHeap(void)
{
    return gStaticChunkCurrent;
}

void EGSListInit(void)
{
    int32_t i;
    listCount = 0;
    for (i = 0; i < 880; ++i) {
        if (i < 879)
            tempList[i].next = (SfAddress)(uintptr_t)&tempList[i + 1];
        else
            tempList[i].next = 0;
        if (i)
            tempList[i].previous = (SfAddress)(uintptr_t)&tempList[i - 1];
        else
            tempList[i].previous = 0;
        tempList[i].value = 0;
    }
    listCache = (SfAddress)(uintptr_t)tempList;
    __asm__ volatile ("" : : : "memory");
}

/* Partial views of observed retail fields; original layouts are unknown. */
uint8_t *EGSListFind(const uint8_t *list, const uint8_t *end, uint32_t value)
{
    uint8_t *node = (uint8_t *)(uintptr_t)*(const uint32_t *)list;
    while (node) {
        if (node == end || *(uint32_t *)node == value)
            return node;
        node = (uint8_t *)(uintptr_t)*(uint32_t *)(node + 8);
    }
    return 0;
}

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

void EGSMiscMemset(uint32_t *dest, uint32_t value, uint32_t size)
{
    register uint32_t *ptr __asm__("$4") = dest;
    register uint32_t byte __asm__("$5") = value & 0xff;
    {
        register uint32_t shifted8 __asm__("$2") = byte << 8;
        register uint32_t lo __asm__("$3") = byte | shifted8;
        register uint32_t shifted16 __asm__("$2") = byte << 16;
        register uint32_t shifted24 __asm__("$5") = byte << 24;
        register uint32_t hi __asm__("$2") = shifted16 | shifted24;
        register uint32_t fill __asm__("$3") = lo | hi;
        while (size >= 4) {
            *ptr++ = fill;
            size -= 4;
        }
    }
}

void EGSMiscBitCopy(uint8_t *destination, const uint8_t *source, int32_t bits)
{
    uint32_t alignment = (uint32_t)(uintptr_t)source |
                         (uint32_t)(uintptr_t)destination;
    int32_t width;
    if (alignment & 1)
        width = 1;
    else if (alignment & 2)
        width = 2;
    else
        width = 4;
    switch (width) {
    case 1:
        while (bits > 0) {
            *destination++ = *source++;
            bits -= 8;
        }
        break;
    case 2:
        while (bits > 0) {
            *(uint16_t *)destination = *(const uint16_t *)source;
            source += 2;
            bits -= 16;
            destination += 2;
        }
        break;
    case 4:
        while (bits > 0) {
            *(uint32_t *)destination = *(const uint32_t *)source;
            source += 4;
            bits -= 32;
            destination += 4;
        }
        break;
    }
}

uint32_t EGSDebugInit(uint32_t value)
{
    sf2_debug_flags.flag_02 = (uint8_t)value;
    return 0;
}
