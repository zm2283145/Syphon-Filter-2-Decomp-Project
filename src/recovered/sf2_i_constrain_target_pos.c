#include "sf/recovered.h"

/* iConstrainTargetPos: SYPHON.MAP name (port of SF3 main-a; same 384 bytes, SF2 aim origin at player +5304/+5308/+5312).
 * Clamps the target point pos to at most 320 units from the player's aim origin. */
void iConstrainTargetPos(uint8_t *player, int32_t *pos)
{
    extern int32_t SquareRoot0(int32_t value);
    int32_t dx = pos[0] - *(int32_t *)(player + 5304);
    int32_t dy = pos[1] - *(int32_t *)(player + 5308);
    int32_t dz = pos[2] - *(int32_t *)(player + 5312);
    int32_t len = SquareRoot0(dx * dx + dy * dy + dz * dz);

    if (len > 320) {
        dx = (dx * 320) / len;
        dy = (dy * 320) / len;
        dz = (dz * 320) / len;
        pos[0] = *(int32_t *)(player + 5304) + dx;
        pos[1] = *(int32_t *)(player + 5308) + dy;
        pos[2] = *(int32_t *)(player + 5312) + dz;
    }
}

