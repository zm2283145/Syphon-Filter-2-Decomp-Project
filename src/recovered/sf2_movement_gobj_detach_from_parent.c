#include "sf/recovered.h"

void MovementGobjDetachFromParent(uint8_t *gobj)
{
    extern void MovementGobjAttachToParent(uint8_t *gobj, uint8_t *parent);
    MovementGobjAttachToParent(gobj, 0);
}
