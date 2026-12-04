#include "sf/recovered.h"

/* EGSDisplayFogSprite: SYPHON.MAP name (ported from the SF3 main-a match) (follows EGSDisplayResetOTs; prototype 316 bytes, retail 324).
 * Fades a sprite's RGB (+20..+22) towards black with depth z between the terrain fog near distance (gTerrainFog low
 * half) and its far distance (near + ((4096 - near) >> (shift - 1))); black beyond far. Only while fog is enabled.
 * gFogFlag is the MAP name of the fog-enable flag. */
void EGSDisplayFogSprite(uint8_t *sprite, int32_t z)
{
    extern int32_t gTerrainFog;
    extern int32_t gFogFlag;
    int32_t fog = gTerrainFog;
    int32_t near = fog & 0xFFFF;
    int32_t shift = (fog >> 16) - 1;
    int32_t far = near + ((4096 - near) >> shift);
    int32_t range = far - near;

    if (gFogFlag != 0 && near < z && range > 0) {
        int32_t left = far - z;
        int32_t r, g, b;

        if (z >= far) {
            sprite[22] = 0;
            sprite[21] = 0;
            sprite[20] = 0;
            return;
        }
        r = sprite[20] * left / range;
        g = sprite[21] * left / range;
        b = sprite[22] * left / range;
        sprite[20] = r;
        sprite[21] = g;
        sprite[22] = b;
    }
}