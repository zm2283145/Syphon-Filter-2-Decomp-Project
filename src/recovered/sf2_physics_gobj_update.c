#include "sf/recovered.h"

int PhysicsGobjUpdate(char *gobj)
{
    extern int gPhysicsGravityAcceleration[];
    char *physics;
    if (gobj == 0)
        return 0;
    physics = *(char **)(gobj + 12);
    if (physics == 0)
        return 0;
    if (*(int *)(physics + 0x15c) == 0)
        return 0;
    if (*(int *)(physics + 0x104) & 0x200) {
        *(int *)(*(char **)(gobj + 12) + 0x70) += gPhysicsGravityAcceleration[0];
        *(int *)(*(char **)(gobj + 12) + 0x74) += gPhysicsGravityAcceleration[1];
        *(int *)(*(char **)(gobj + 12) + 0x78) += gPhysicsGravityAcceleration[2];
    }
    return 1;
}
