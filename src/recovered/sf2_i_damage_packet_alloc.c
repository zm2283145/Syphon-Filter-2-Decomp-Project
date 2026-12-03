#include "sf/recovered.h"

struct SfDamagePacketView *iDamagePacketAlloc(void)
{
    extern struct SfDamagePacketView {
        uint8_t pad_00[0x1c];
        uint8_t used_1c;
        uint8_t next_1d;
        uint8_t pad_1e[2];
    } damagePacketList[];
    extern uint8_t damagePacketListStart;
    extern uint8_t damagePacketListAllocIndex;
    int32_t index = damagePacketListAllocIndex;
    struct SfDamagePacketView *packet = 0;
    int32_t i;
    if (damagePacketListStart == 16) {
        packet = &damagePacketList[0];
        damagePacketList[0].next_1d = 16;
        damagePacketListStart = 0;
        damagePacketListAllocIndex = 1;
    } else {
        for (i = 0; i < 16; i++) {
            index++;
            if (index >= 16) {
                index = 0;
            }
            if (damagePacketList[index].used_1c == 0) {
                packet = &damagePacketList[index];
                damagePacketListAllocIndex = index;
                packet->next_1d = damagePacketListStart;
                damagePacketListStart = index;
                break;
            }
        }
    }
    return packet;
}
