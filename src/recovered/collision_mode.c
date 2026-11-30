#include "sf/recovered.h"

uint32_t CollisionGobjSetMode(const SfCollisionGobj *gobj, const uint8_t *mode)
{
    SfCollisionModeRoot *root = (SfCollisionModeRoot *)(uintptr_t)gobj->collision_0c;
    uint8_t *destination = (uint8_t *)(uintptr_t)root->mode_pointer_160;
    *destination = *mode;
    return 1;
}
