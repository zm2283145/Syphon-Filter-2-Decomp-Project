#include "sf/recovered.h"

int MovementGobjInit(uint8_t *gobj, void *matrix, void *rotation, void *position, uint8_t add)
{
    typedef struct {
        uint8_t pad0[256];
        uint8_t b256;
        uint8_t b257;
        uint8_t b258;
        uint8_t b259;
        uint32_t f260_0 : 8;
        uint32_t f260_8 : 4;
        uint32_t onList : 1;
        uint32_t f260_13 : 19;
        uint8_t pad264[80];
        int32_t w344;
        int32_t w348;
        int32_t w352;
        uint8_t pad356[40];
        int32_t w396;
    } MoveInfo;
    extern void MovementInfoInit(MoveInfo *info);
    extern void MovementRemoveGobj(uint8_t *gobj);
    extern void PhysicsGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b);
    extern void CollisionGobjBasicInit(uint8_t *gobj, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern int32_t iMovementFindGobjOnList(uint8_t *gobj);
    extern void MovementAddGobj(uint8_t *gobj);
    extern void MovementGobjReset();
    extern void movementExecuteResetFunction_ByMatrix(void (*fn)(), uint8_t *gobj, void *matrix);
    extern void movementExecuteResetFunction_ByRotation(void (*fn)(), uint8_t *gobj, void *rotation, void *position);
    MoveInfo **slot;
    MoveInfo *info;

    if (gobj == 0)
        return 0;
    slot = (MoveInfo **)(gobj + 12);
    if (*slot == 0) {
        info = (MoveInfo *)EGSMemMalloc(400);
        *slot = info;
        if (info == 0)
            return 0;
        MovementInfoInit(info);
    } else if ((*slot)->onList) {
        MovementRemoveGobj(gobj);
    }
    (*slot)->b256 = 0;
    (*slot)->b257 = 3;
    PhysicsGobjBasicInit(gobj, -1, 0);
    CollisionGobjBasicInit(gobj, -32767, -1, -1, -1, -1);
    (*slot)->b258 = 0;
    (*slot)->onList = iMovementFindGobjOnList(gobj);
    (*slot)->b259 = 0;
    (*slot)->f260_0 = 0;
    iMovementInfoInitPathInfo((uint32_t *)*slot);
    (*slot)->w344 = 0;
    (*slot)->w348 = 0;
    (*slot)->w352 = 0;
    (*slot)->w396 = 0;
    if (add == 1)
        MovementAddGobj(gobj);
    if (matrix != 0)
        movementExecuteResetFunction_ByMatrix(MovementGobjReset, gobj, matrix);
    else
        movementExecuteResetFunction_ByRotation(MovementGobjReset, gobj, rotation, position);
    return 1;
}
