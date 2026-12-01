#include "sf/recovered.h"

void EGSDisplayPacketAreaFree(void)
{
    uint32_t size = sf2_packet_area_reserved;

    if (size) {
        sf2_packet_area_reserved = 0;
        sf2_packet_area_word0 += size;
        sf2_packet_area_word1 += size;
        sf2_packet_area_current =
            sf2_packet_area_base + sf2_packet_area_word0;
        DrawSync(0);
    }
}
