#include "sf/recovered.h"

/* EGSDisplayMovieMalloc: SYPHON.MAP name (port of SF3 main-a's match). Moves the packet area (gOutPacket[0]/[1],
 * gPacketAreaSize) behind the movie buffer and saves the old settings; sf_* saved-copy globals and the message are
 * AUTHORED names (no MAP symbol). The sf3_* macro names inside are local aliases only. */
int32_t EGSDisplayMovieMalloc(uint8_t *buffer, int32_t size)
{
    extern int32_t gPacketAreaSize;
    extern uint8_t *gOutPacket[2];
    extern uint8_t *sf_egs_display_movie_malloc_saved_base_8011ed34;
    extern uint8_t *sf_egs_display_movie_malloc_saved_current_8011ed38;
    extern int32_t sf_egs_display_movie_malloc_saved_size_8011ed3c;
    extern char sf_egs_display_movie_malloc_message_8010882c[];
#define sf3_packet_area_word0 gPacketAreaSize
#define sf3_packet_area_base gOutPacket[0]
#define sf3_packet_area_current gOutPacket[1]
#define sf3_packet_area_saved_base sf_egs_display_movie_malloc_saved_base_8011ed34
#define sf3_packet_area_saved_current sf_egs_display_movie_malloc_saved_current_8011ed38
#define sf3_packet_area_saved_word0 sf_egs_display_movie_malloc_saved_size_8011ed3c
#define sf3_movie_malloc_message sf_egs_display_movie_malloc_message_8010882c
    extern int printf(const char *fmt, ...);
    uint8_t *start = (uint8_t *)(((uint32_t)(buffer + size) + 7) & ~7);
    uint8_t *end = sf3_packet_area_current + sf3_packet_area_word0 + 16376;
    uint32_t half = (uint32_t)(end - start - 8) >> 1;
    uint8_t *oldBase;
    uint8_t *oldCurrent;
    int32_t oldWord0;

    if (buffer == 0) {
        if (sf3_packet_area_saved_word0 == 0) {
            return 0;
        }
        sf3_packet_area_word0 = sf3_packet_area_saved_word0;
        sf3_packet_area_saved_word0 = 0;
        sf3_packet_area_base = sf3_packet_area_saved_base;
        sf3_packet_area_current = sf3_packet_area_saved_current;
        return 1;
    }
    if (end < start) {
        printf(sf3_movie_malloc_message);
    }
    oldBase = sf3_packet_area_base;
    oldWord0 = sf3_packet_area_word0;
    oldCurrent = sf3_packet_area_current;
    sf3_packet_area_word0 = half;
    sf3_packet_area_base = start;
    sf3_packet_area_current = (uint8_t *)((uint32_t)(start + half + 3) & ~3);
    sf3_packet_area_saved_base = oldBase;
    sf3_packet_area_saved_current = oldCurrent;
    sf3_packet_area_saved_word0 = oldWord0;
    return half;
#undef sf3_packet_area_word0
#undef sf3_packet_area_base
#undef sf3_packet_area_current
#undef sf3_packet_area_saved_base
#undef sf3_packet_area_saved_current
#undef sf3_packet_area_saved_word0
#undef sf3_movie_malloc_message
}
