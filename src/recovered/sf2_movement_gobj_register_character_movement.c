#include "sf/recovered.h"

void MovementGobjRegisterCharacterMovement(uint8_t *movement, int *velocity, int mode)
{
    struct vec4 { int x, y, z, w; };
    struct character { int a, b; struct vec4 velocity; int pad[4]; struct vec4 last; int mode; int previous; };
    struct character *c;
    if (movement && (movement = *(uint8_t **)(movement + 12)) && (movement = *(uint8_t **)(movement + 344))) {
        c = (struct character *)movement;
        if (!velocity) {
            c->velocity.x = 0;
            c->velocity.y = 0;
            c->velocity.z = 0;
        } else {
            c->velocity = *(struct vec4 *)velocity;
        }
        if (c->velocity.x || c->velocity.y || c->velocity.z)
            c->last = c->velocity;
        else
            mode = 6;
        c->previous = c->mode;
        c->mode = mode;
    }
}
