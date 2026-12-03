#include "sf/recovered.h"

void EGSDisplayGetSectorRotBoxList(int *anim, int *count, int **boxes)
{
    int *list = 0;
    char *sector;
    if (anim == 0)
        return;
    sector = *(char **)(anim[4] + 0x20);
    if (sector != (char *)-1)
        list = *(int **)(sector + 0x84);
    if (list == 0 || anim[0] == 0) {
        *count = 0;
        *boxes = 0;
    } else {
        *count = list[0];
        *boxes = list + 1;
    }
}
