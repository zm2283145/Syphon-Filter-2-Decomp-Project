#include "sf/recovered.h"

void SpriteHideMulti(uint8_t *camera, char *multi)
{
    int i;
    for (i = 0; i < *(int *)(multi + 4); i++)
        EGSDisplayDeleteSprite(camera, *(uint8_t **)(multi + 8) + i * 44);
}
