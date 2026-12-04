#include "sf/recovered.h"

/* egsDisplaySetupDamage: SYPHON.MAP name. Builds the zero-terminated damage-polygon list for 'id' in the scratchpad
 * (0x1F8000C0): the damage table is the object's (+16) unless a camera (gCameraArray, 480-byte records) watches
 * that id (+156), in which case the camera's table (+308) is used; the matching 60-byte entry's polygon words
 * (count +12, words from +16) are copied out. */
void egsDisplaySetupDamage(uint8_t *obj, int32_t id)
{
    typedef struct { uint8_t pad[156]; int32_t id; uint8_t pad2[148]; uint8_t damage[172]; } SfCam;
    extern SfCam sCams[] __asm__("gCameraArray");
    uint32_t *out = (uint32_t *)0x1F8000C0;
    int32_t i;
    int32_t j;
    int32_t n;
    uint8_t *list = *(uint8_t **)(obj + 16);
    uint8_t *e;
    SfCam *cam;

    for (i = 0; i < gCameraID; i++) {
        cam = &sCams[i];
        if (id == cam->id)
            list = cam->damage;
    }
    if (list != 0) {
        for (i = 0; i < *(int32_t *)list; i++) {
            e = *(uint8_t **)(list + 4) + i * 60;
            if (*(int32_t *)e == id) {
                n = *(int32_t *)(e + 12);
                for (j = 0; j < n; j++)
                    *out++ = ((uint32_t *)(e + 16))[j];
                break;
            }
        }
    }
    *out = 0;
}