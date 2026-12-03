#include "sf/recovered.h"

/* FriendlyGobjUpdateAfterCollision: SYPHON.MAP name; iCollisionGobj2HotBoxes, then CollisionClearFakeFaces on the
   scratchpad stack (SF_SCRATCHPAD_CALL_LAST, include/sf/psx_inline.h). Ported from SF3 main-b. gcc-2.7.2-psx. */

void FriendlyGobjUpdateAfterCollision(uint8_t *gobj)
{
    extern void iCollisionGobj2HotBoxes(uint8_t *gobj);

    iCollisionGobj2HotBoxes(gobj);
    SF_SCRATCHPAD_CALL_LAST(CollisionClearFakeFaces(gobj));
}
