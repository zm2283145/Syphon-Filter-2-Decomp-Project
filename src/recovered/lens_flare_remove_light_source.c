#include "sf/recovered.h"

/* EGSLensFlareRemoveLightSourceFromCamera: SYPHON.MAP name; ported from SF3 main-b (the camera parameter is reused for the flare list). gcc-2.7.2-psx. */

void EGSLensFlareRemoveLightSourceFromCamera(uint8_t *camera, int32_t light)
{

    int32_t *found;
    int32_t *p;
    int32_t i;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    if (camera) {
        found = 0;
        if (light) {
            list = (SfAddress *)camera;
            for (i = 0, p = (int32_t *)((uint8_t *)list + 0x934); i < 30; i++, p += 3) {
                if (*p == light) {
                    found = p;
                    break;
                }
            }
            if (found) {
                uint8_t *node = EGSListFind((uint8_t *)list, 0, (uint32_t)found);
                *found = 0;
                EGSListRemove(list, (SfListNode *)node);
            }
        }
    }
}

/* EGSLensFlareAddLightSourceToCamera: SYPHON.MAP name; stores the light in the first free slot of the camera flare list (unless already present), sizes it from the square root of its distance (at least 1920) and links it. gcc-2.7.2-psx. */
void EGSLensFlareAddLightSourceToCamera(uint8_t *camera, uint8_t *light_)
{
    typedef struct SfFlareLight {
        int32_t id_00;
        uint16_t distance_04;
        uint16_t pad_06;
        int16_t size_08;
        uint16_t flags_0a;
    } SfFlareLight;
    extern int32_t SquareRoot0(int32_t value);
    SfFlareLight *light = (SfFlareLight *)light_;
    SfFlareLight *found;
    SfFlareLight *p;
    int32_t i;
    int32_t id;
    SfAddress *list;
    camera = *(uint8_t **)(camera + 0x1d4);
    id = light->id_00;
    if (camera) {
        found = 0;
        if (id) {
            list = (SfAddress *)camera;
            for (i = 0, p = (SfFlareLight *)((uint8_t *)list + 0x934); i < 30; i++, p++) {
                if (p->id_00 == 0) {
                    if (!found)
                        found = p;
                } else if (p->id_00 == id)
                    return;
            }
            if (found) {
                *found = *light;
                if (found->size_08 < 0 || !(*(uint32_t *)&found->size_08 & 0x40000)) {
                    found->size_08 = SquareRoot0((uint16_t)(found->distance_04 / 20)) << 8;
                    {
                        int32_t s = 1920;
                        if (s < found->size_08)
                            s = found->size_08;
                        found->size_08 = s;
                    }
                }
                EGSListAdd(list, (uint32_t)found);
            }
        }
    }
}
