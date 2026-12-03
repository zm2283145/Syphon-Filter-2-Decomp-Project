#include "sf/recovered.h"

/* iCollisionSetUpBox: SYPHON.MAP name by position (between ScriptReset and iCollisionAugmentBox, same 324-byte size as
 * the SF2 prototype). Builds the swept box of a moving sphere: the position grown by the radius, the movement (in
 * 1/4096 units, padded) added on the side it points to, the Y extent given directly. */
void iCollisionSetUpBox(int32_t *pos, int32_t radius, int32_t y_min, int32_t y_max, int32_t *move, int32_t pad_xz,
                        int32_t pad_y, int32_t *box)
{
#define NEG_PART(v) ((v) & ((v) >> 31))
#define POS_PART(v) ({ int32_t m_ = -((v) > 0); (v) & m_; })
    box[0] = pos[0] + (NEG_PART(move[0]) - pad_xz) / 4096 - radius;
    box[1] = y_min + (NEG_PART(move[1]) - pad_y) / 4096;
    box[2] = pos[2] + (NEG_PART(move[2]) - pad_xz) / 4096 - radius;
    box[4] = pos[0] + (POS_PART(move[0]) + pad_xz) / 4096 + radius;
    box[5] = y_max + (POS_PART(move[1]) + pad_y) / 4096;
    box[6] = pos[2] + (POS_PART(move[2]) + pad_xz) / 4096 + radius;
#undef NEG_PART
#undef POS_PART
}