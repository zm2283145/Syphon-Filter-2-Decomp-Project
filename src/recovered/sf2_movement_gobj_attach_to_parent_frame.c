#include "sf/recovered.h"

void MovementGobjAttachToParentFrame(char *gobj, int parent)
{
    extern void EGSFrameAddNode(int, int);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByMatrix(void *, char *, int);
    EGSFrameAddNode(*(int *)(*(char **)(gobj + 8) + 12), parent);
    if (*(int *)(gobj + 12))
        movementExecuteResetFunction_ByMatrix(MovementGobjReset, gobj, 0);
}
