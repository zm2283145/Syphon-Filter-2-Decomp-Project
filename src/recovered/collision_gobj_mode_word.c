#include "sf/recovered.h"

/* sf_collision_gobj_get_mode_word (authored name; retail-only helper after CollisionGobjGetFaceBelow with no prototype
 * SYPHON.MAP counterpart): returns the 16-bit word at +2 of the gobj's collision mode block (collision +0x160). */
int32_t sf_collision_gobj_get_mode_word(uint8_t *gobj)
{
    return *(int16_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x160) + 2);
}

/* sf_collision_gobj_clamp_by_mode_word (authored name; retail-only helper with no prototype SYPHON.MAP counterpart):
 * unless the gobj's info flags (+8 -> +0x14) have bit 24 set, clamps value to the collision mode word
 * (sf_collision_gobj_get_mode_word) plus extra when that is positive. */
int32_t sf_collision_gobj_clamp_by_mode_word(uint8_t *gobj, int32_t value, int32_t extra)
{
    extern int32_t sf_collision_gobj_get_mode_word(uint8_t *gobj);
    int32_t word;

    if (!(*(uint32_t *)(*(uint8_t **)(gobj + 8) + 0x14) & 0x1000000)) {
        word = sf_collision_gobj_get_mode_word(gobj);
        if (word > 0) {
            word += extra;
            if (word > 0 && word < value) {
                value = word;
            }
        }
    }
    return value;
}