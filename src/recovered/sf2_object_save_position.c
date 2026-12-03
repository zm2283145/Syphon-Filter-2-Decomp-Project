#include "sf/recovered.h"

void ObjectSavePosition(uint8_t *obj, uint8_t *save)
{
    struct { short x, y, z; } pos;
    int v[3];
    if ((obj[0] & 8) && *(short *)(*(uint8_t **)(obj + 24) + 8) > 0) {
        int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
        v[0] = m[5];
        v[1] = m[6];
        v[2] = m[7];
        v[1] = -v[1];
        pos.x = v[0];
        pos.y = v[1];
        pos.z = v[2];
    } else {
        pos.x = obj[0];
        pos.y = -32768;
        pos.z = obj[1];
    }
    **(int **)(save + 12) = (unsigned short)pos.x | ((unsigned short)pos.y << 16);
    **(short **)(save + 16) = pos.z;
}
