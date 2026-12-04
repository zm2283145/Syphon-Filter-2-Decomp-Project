#include "sf/recovered.h"

/* Port of the SF3 main-b routine (no SYPHON.MAP counterpart; authored name from SF3, a GUESS). sf_collision_gobj_clamp_by_mode_word is SF3 GobjClampByInfoField2. sort depth = view depth*3/16 + EGSDisplayHMDSortOffset, clamped by sf_collision_gobj_clamp_by_mode_word when the gobj has an info record. Compiled with gcc-2.7.2-psx. */

int32_t GobjDisplaySortDepth(const uint8_t *camera, uint8_t *gobj, uint8_t *view)
{
    int32_t sf_collision_gobj_clamp_by_mode_word(uint8_t *gobj, int32_t value, int32_t offset);
    int16_t offset = EGSDisplayHMDSortOffset(camera, *(uint8_t **)(gobj + 8));
    int32_t depth = *(int32_t *)(view + 8) * 3 / 16 + offset;
    if (gobj && *(uint8_t **)(gobj + 0x0c) && *(uint8_t **)(*(uint8_t **)(gobj + 0x0c) + 0x160))
        depth = sf_collision_gobj_clamp_by_mode_word(gobj, depth, -1);
    return depth;
}