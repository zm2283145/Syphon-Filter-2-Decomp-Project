#include "sf/recovered.h"

void SpriteShowMulti(char *camera, char *multi)
{
    int i;
    for (i = 0; i < *(int *)(multi + 4); i++) {
        char *sprite = *(char **)(multi + 8) + i * 44;
        *(SfAddress *)(sprite + 0x28) = EGSListAdd((SfAddress *)(camera + 0x90), (uint32_t)sprite);
    }
}
