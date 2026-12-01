#include "sf/recovered.h"

void DataStreamCallback(SfStreamRequestView *request)
{
    uint32_t context;
    if (request->completion != 0)
        ((void (*)(uint32_t))(uintptr_t)request->completion)(request->context);
    context = request->context;
    if ((context >> 24) == 255)
        tcOverlay = (uint8_t)context;
}

SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion)
{
    SfStreamRequestView *request;
    request = StreamRequest(destination, sector, sectors, 0,
                            DataStreamCallback, context);
    request->completion = completion;
    return request;
}

int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion)
{
    SfCdFileInfo entry;
    uint32_t rounded;
    if (EGSFileSearchCD(&entry, name) == 0)
        return 0;
    rounded = entry.size;
    rounded = ((rounded + 2047u) >> 11) << 11;
    if (capacity < rounded)
        return 0;
    DataStream(destination, (uint32_t)CdPosToInt((const uint8_t *)&entry),
               rounded >> 11, context, completion);
    return 1;
}

int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header)
{
    SfCdFileInfo entry;
    register int32_t status __asm__("$2");
    if (EGSFileSearchCD(&entry, name) != 0) {
        gHogHeader = (SfAddress)(uintptr_t)header;
        gHogPos = (uint32_t)CdPosToInt((const uint8_t *)&entry);
        status = 0;
    } else
        status = 5;
    __asm__("" : "=r"(status) : "0"(status));
    return status;
}

int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion)
{
    uint32_t offset;
    uint32_t size;
    if ((uint8_t)EGSHogGetBlockInfoFromHeader(
            (SfHogSectorHeaderView *)(uintptr_t)gHogHeader,
            name, &offset, &size) == 0)
        return 5;
    if (context == 0xcd00cd00u)
        size = capacity;
    else if (capacity < size)
        return 31;
    DataStream(destination, gHogPos + (offset >> 11), size >> 11,
               context, completion);
    return 0;
}
