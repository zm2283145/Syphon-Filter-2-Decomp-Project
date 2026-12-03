#include "sf/recovered.h"

void JoystickCameraRequestGetBehind(uint8_t *joy)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 sf_get_behind_offset_8010a410;
    extern void CameraSetTarget(uint8_t *, uint8_t *);
    extern void iJoystickGobjPrepareGetBehind(uint8_t *);
    struct vec4 pos;
    struct vec4 offset = sf_get_behind_offset_8010a410;
    pos = *(struct vec4 *)(*(uint8_t **)(joy + 12) + 128);
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 224) + 176) = pos;
    *(struct vec4 *)(*(uint8_t **)(*(uint8_t **)(joy + 32) + 224) + 196) = offset;
    (*(uint8_t **)(*(uint8_t **)(joy + 32) + 224))[212] = 1;
    {
        uint8_t *info = *(uint8_t **)(*(uint8_t **)(joy + 32) + 224);
        CameraSetTarget(*(uint8_t **)(info + 164) + 2268, info + 168);
    }
    iJoystickGobjPrepareGetBehind(joy);
}
