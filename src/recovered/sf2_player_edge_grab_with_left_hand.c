#include "sf/recovered.h"

void PlayerEdgeGrabWithLeftHand(char *gobj)
{
    extern char iPlayerEdgeGrabInfoIdle13_ForceLeftHand[];
    extern void CollisionGobjSetModeEdgeGrab(char *, char *);
    if (gobj && *(char **)(gobj + 12) && *(int *)(*(char **)(gobj + 12) + 0x160))
        CollisionGobjSetModeEdgeGrab(gobj, iPlayerEdgeGrabInfoIdle13_ForceLeftHand);
}
