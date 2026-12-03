#include "sf/recovered.h"

/* iDeleteDoodads: SYPHON.MAP name (adapted from SF3's match; SF2 doodad block at +3164). Marks every interface doodad
 * (36 lines, 26 quads, 8 + 4 triangles) for deletion and removes the active ones from the display. */
void iDeleteDoodads(uint8_t *iface)
{
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[16]; } Doodad24;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[24]; } Doodad32;
    typedef struct { int32_t active; uint8_t pad4[2]; int16_t mode; uint8_t rest[20]; } Doodad28;
    typedef struct {
        uint8_t pad[108];
        Doodad24 lines[36];
        Doodad32 quads[26];
        Doodad28 tris[8];
        Doodad28 marks[4];
    } DoodadSet;
    DoodadSet *set = (DoodadSet *)(iface + 3164);
    SfAddress camera = *(SfAddress *)(iface + 28);
    int i;

    for (i = 0; i < 36; i++) {
        Doodad24 *p = &set->lines[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 26; i++) {
        Doodad32 *p = &set->quads[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 8; i++) {
        Doodad28 *p = &set->tris[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
    for (i = 0; i < 4; i++) {
        Doodad28 *p = &set->marks[i];
        p->mode = 4;
        if (p->active != 0)
            EGSDisplayDeletePoly(camera, (uint8_t *)p);
    }
}
