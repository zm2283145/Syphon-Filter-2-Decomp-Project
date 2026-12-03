#include "sf/recovered.h"

unsigned char CameraGetMoveValue(int *source, int unused, unsigned int type, char *move)
{
    struct vec4 { int w[4]; };
    unsigned char ok = 1;
    if (type == 0)
        *(int *)(move + 8) = source[0];
    else if (type < 3)
        *(struct vec4 *)(move + 8) = *(struct vec4 *)source;
    else
        ok = 0;
    if (ok == 1)
        *(int **)(move + 0x18) = source;
    return ok;
}
