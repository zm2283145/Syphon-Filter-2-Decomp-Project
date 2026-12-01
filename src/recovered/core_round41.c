#include "sf/recovered.h"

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
