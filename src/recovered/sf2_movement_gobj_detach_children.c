#include "sf/recovered.h"

/* MovementGobjDetachChildren: SYPHON.MAP name. Detaches the child attached to a movement game object (+392 of its
 * movement info), if any. The prototype's EGSDebugAssert checks are compiled out in retail. */
void MovementGobjDetachChildren(uint8_t *gobj)
{
    extern void MovementGobjDetachFromParent(uint8_t *gobj);
    uint8_t *child = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 392);

    if (child)
        MovementGobjDetachFromParent(child);
}