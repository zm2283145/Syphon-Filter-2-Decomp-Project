#include "sf/recovered.h"

/* ssNpcTrackElevator: SYPHON.MAP name by position (SF2 order: after ssDistGobjToGobj, before ssVarSetInfo; references
 * gGobjArray). Sets the height of both corners of an NPC's movement box (+0x158 block, two vectors at +0x44) to the
 * elevator object's root height (Y negated), and sets flag 0x40 / clears flag 0x80 of the box flags (+0x40). Field
 * names are authored. */

void ssNpcTrackElevator(int32_t npc, int32_t elevator)
{
    typedef struct SfTrackVec { int32_t x, y, z, pad; } SfTrackVec;

    typedef struct SfTrackBox { SfTrackVec low, high; } SfTrackBox;
    uint8_t *data = *(uint8_t **)(gGobjArray[(int16_t)npc] + 12);
    uint8_t *frame = *(uint8_t **)(*(uint8_t **)(gGobjArray[(int16_t)elevator] + 8) + 12);
    SfTrackBox box;
    SfTrackVec position;
    uint8_t *target;

    position.x = *(int32_t *)(frame + 20);
    position.y = *(int32_t *)(frame + 24);
    position.z = *(int32_t *)(frame + 28);
    position.y = -position.y;
    box = *(SfTrackBox *)(*(uint8_t **)(data + 344) + 68);
    box.low.y = position.y;
    box.high.y = position.y;
    target = *(uint8_t **)(data + 344);
    *(uint32_t *)(target + 64) = (*(uint32_t *)(target + 64) | 0x40) & ~0x80;
    *(SfTrackBox *)(target + 68) = box;
}