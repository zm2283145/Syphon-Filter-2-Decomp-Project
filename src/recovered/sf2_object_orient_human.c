#include "sf/recovered.h"

/* ObjectOrientHuman: SYPHON.MAP name (port of SF3's match). Teleports the human to the orientation of object 'id'. */
void ObjectOrientHuman(void *gobj, int16_t id)
{
    typedef struct { int32_t vx, vy, vz, pad; } SVECTOR_;
    extern void ObjectIDGetOrientation(int id, SVECTOR_ *rot);
    extern void MovementGobjTeleport();
    extern void movementExecuteResetFunction_ByDirection(void (*fn)(), void *gobj, int a, SVECTOR_ *rot, int b);
    SVECTOR_ rot;
    ObjectIDGetOrientation(id, &rot);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, 0, &rot, 0);
}
