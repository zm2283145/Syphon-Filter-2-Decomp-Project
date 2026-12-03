#include "sf/recovered.h"

/* ParticleFindFloor: SYPHON.MAP name (adapted from SF3's match). Returns the fixed floor height
 * (sf_particle_find_floor_override_8011f7c8, AUTHORED name) unless it is unset (0x80000001) or the level is 19; then
 * searches the gLevData2 height list for the first floor below y (minus 64; level 19's last entry gives +64). */
int ParticleFindFloor(int y)
{
    extern int32_t sf_particle_find_floor_override_8011f7c8;
    extern int16_t *gLevData2_l[] __asm__("gLevData2");
    extern int16_t gSysInfo[];
    int floor = sf_particle_find_floor_override_8011f7c8;
    int result;
    int16_t *table;
    int count;
    int16_t *h;
    int i;

    if (floor != (int)0x80000001 && gSysInfo[0] != 19) {
        result = floor;
    } else {
        result = y;
        table = gLevData2_l[0];
        count = table[0];
        h = table + 1;
        for (i = 0; i < count; i++) {
            if (h[i] - 128 < y) {
                result = h[i] - 64;
                if (gSysInfo[0] == 19 && i == count - 1)
                    result = h[i] + 64;
                break;
            }
        }
    }
    return result;
}