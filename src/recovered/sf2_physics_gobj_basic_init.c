#include "sf/recovered.h"

int32_t PhysicsGobjBasicInit(uint8_t *gobj, uint32_t parameter, uint32_t mode)
{
    struct SfPhysicsBasic {
        uint8_t unknown_00[0x104];
        unsigned int flags_low : 9;
        unsigned int basic_mode : 1;
        unsigned int flags_high : 22;
        uint8_t unknown_108[0x18];
        uint32_t parameter_120;
    } *physics;
    if (gobj != 0) {
        physics = *(struct SfPhysicsBasic **)(gobj + 12);
        if (physics != 0)
            goto initialize_state;
    }
    return 0;

initialize_state:
    physics->parameter_120 = parameter;
    (*(struct SfPhysicsBasic **)(gobj + 12))->basic_mode = mode;
    return 1;
}

