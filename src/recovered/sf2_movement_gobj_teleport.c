#include "sf/recovered.h"

void MovementGobjTeleport(uint8_t *gobj, int *position)
{
    struct vec4 { int x, y, z, w; };
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void CobjForceExitFromHotboxesInActiveSectors(uint8_t *);
    extern void MovementGobjReset(uint8_t *, int *);
    extern void iMovementGobjResetCASForTeleport(uint8_t *, int *);
    extern void JoystickGobjPrepareTeleport(uint8_t *);
    extern void MovementGobjRegisterCharacterMovement(uint8_t *, struct vec4 *, int);
    struct vec4 v;
    struct vec4 *p;
    short *m;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        CobjForceExitFromHotboxesInActiveSectors(gobj);
    MovementGobjReset(gobj, position);
    iMovementGobjResetCASForTeleport(gobj, position);
    JoystickGobjPrepareTeleport(gobj);
    if (*(uint8_t **)(gobj + 12) && *(int *)(*(uint8_t **)(gobj + 12) + 344)
        && gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj) {
        m = *(short **)(*(uint8_t **)(gobj + 8) + 12);
        p = &v;
        v.x = m[2];
        v.y = m[5];
        v.z = m[8];
        v.y = -v.y;
        MovementGobjRegisterCharacterMovement(gobj, p, 6);
        MovementGobjRegisterCharacterFacing(gobj, p);
    }
}
