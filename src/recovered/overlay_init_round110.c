#include "sf/recovered.h"

void iFaceListInitFakeFacePool(uint8_t *object)
{
    typedef struct FakeFaceShorts {
        uint8_t pad[0x5A4];
        int16_t first, second, third;
    } FakeFaceShorts;
    uint8_t *base = *(uint8_t **)(*(uint8_t **)(object + 0x20) + 0x108) + 0x1F78;
    int32_t index = 0;
    int32_t short_offset = 0x5A4;
    int32_t entry_offset = 4;
    uint8_t *short_base = base;
    do {
        uint8_t *entry = base + entry_offset;
        *(uint32_t *)(entry + 0x1C) = 0;
        {
            int32_t slot = 0;
            uint8_t *shorts = short_base;
            uint8_t *link = base + short_offset;
            uint8_t *out = entry;
            do {
                *(SfAddress *)(out + 0x20) = (SfAddress)(uintptr_t)link;
                ((volatile FakeFaceShorts *)shorts)->first = 0;
                ((volatile FakeFaceShorts *)shorts)->second = 0;
                ((volatile FakeFaceShorts *)shorts)->third = 0;
                shorts += 8;
                link += 8;
                slot++;
                out += 4;
            } while (slot < 4);
        }
        short_base += 0x20;
        short_offset += 0x20;
        entry_offset += 0x30;
        *(SfAddress *)(entry + 0x10) = (SfAddress)(uintptr_t)(entry + 0x14);
        *(int16_t *)(entry + 0x14) = 0;
        *(int16_t *)(entry + 0x16) = 0;
        *(int16_t *)(entry + 0x18) = 0;
        *(SfAddress *)(entry + 0x0C) = (SfAddress)(uintptr_t)(base + (index + 0x964));
        *(base + index + 0x964) = 0;
        *(uint32_t *)(entry + 0) = 0;
        *(uint32_t *)(entry + 4) = 0;
        index++;
    } while (index < 30);
    *(uint32_t *)base = 0;
}
