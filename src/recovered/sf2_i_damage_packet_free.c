#include "sf/recovered.h"

void iDamagePacketFree(unsigned char *packet, int index)
{
    extern struct { unsigned char pad[0x1d]; unsigned char next; unsigned char pad2[2]; } damagePacketList[];
    extern unsigned char damagePacketListStart;
    if (index != 16)
        damagePacketList[index].next = packet[0x1d];
    else
        damagePacketListStart = packet[0x1d];
}
