#include "sf/recovered.h"

void iGameCameraCalculateWorldRelativeOffset(char *camera)
{
    struct vec4 { int w[4]; };
    extern void iGameCameraVector_CameraRelativeToWorldRelative(char *, struct vec4 *, char *);
    struct vec4 offset;
    char *mode = *(char **)(camera + 0xa4);
    if (*(int *)(mode + 0x28c) == 0)
        offset.w[0] = *(int *)(mode + 0x294);
    else
        offset = *(struct vec4 *)(mode + 0x294);
    iGameCameraVector_CameraRelativeToWorldRelative(camera, &offset, camera + 0x129c);
}
