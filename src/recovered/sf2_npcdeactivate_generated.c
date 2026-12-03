#include "sf/recovered.h"

int NPCDeactivateGenerated(char *gobj)
{
    int deactivated = 0;
    if (**(int **)(gobj + 8)) {
        GSDeactivateGameObject((const uint8_t *)gobj);
        deactivated = 1;
    }
    return deactivated;
}
