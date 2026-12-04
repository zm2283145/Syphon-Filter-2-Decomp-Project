#include "sf/recovered.h"

/* InitPointSources: SYPHON.MAP name. Builds the frame's point-source table gPointSourceArray (44-byte records):
 * refreshes the colours of the static lights (fixed 1200 in multiplayer, otherwise colour / divisor * 16 + 500;
 * light 0 only while gGabeInCamera), sets entries 0/1 from the camera (+156, +424), then appends every active
 * light of gPointSourceList (up to 10 entries) with its frame position, and records the count in gPointSourceHMD. */
void InitPointSources(uint8_t *cam)
{
    typedef struct {
        int32_t w0;
        int32_t w4;
        int32_t w8;
        int32_t w12;
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad22;
        int32_t div;
        int32_t r;
        int32_t g;
        int32_t b;
        uint8_t *obj;
    } PointSource;
    typedef struct { uint8_t *light; uint32_t pad; uint8_t *next; } PointSourceNode;
    extern int32_t gPointSourceCount;
    extern int32_t gPointSourceHMD;
    extern uint8_t gGabeInCamera;
    extern PointSource gPointSourceArray[];
    PointSourceNode *node = (PointSourceNode *)gPointSourceList;
    int32_t c156 = *(int32_t *)(cam + 156);
    uint8_t multi = gMultiPlayerFlag;
    int i;
    PointSource *ps;

    for (i = 0; i < gPointSourceCount; i++) {
        ps = &gPointSourceArray[i];
        if (ps->obj != 0) {
            int16_t *col = *(int16_t **)(ps->obj + 28);
            int32_t div = ps->div;

            if (multi) {
                col[4] = 1200;
                col[3] = 1200;
                col[2] = 1200;
            } else if (div != 0 && (i != 0 || gGabeInCamera)) {
                col[2] = ps->r / div * 16 + 500;
                col[3] = ps->g / div * 16 + 500;
                col[4] = ps->b / div * 16 + 500;
            }
        }
    }
    {
        int32_t w0;

        gPointSourceArray[0].w8 = c156;
        gPointSourceArray[0].obj = (uint8_t *)c156;
        gPointSourceArray[1].w8 = (int32_t)(cam + 424);
        gPointSourceArray[1].obj = 0;
        w0 = *(int32_t *)cam;
        gPointSourceCount = 2;
        *(int16_t *)(cam + 444) = 0;
        *(int32_t *)(cam + 436) = w0;
    }
    for (; node != 0; node = node->next) {
        int n = gPointSourceCount;
        PointSource *src;
        uint8_t *frame;

        if (n + 1 >= 10)
            break;
        src = (PointSource *)node->light;
        frame = *(uint8_t **)((uint8_t *)src + 4);
        if (frame != 0) {
            src->x = *(int32_t *)(frame + 20);
            src->y = *(int32_t *)(frame + 24);
            src->z = *(int32_t *)(frame + 28);
            gPointSourceCount = n + 1;
            src->w8 = 0;
            src->obj = 0;
            gPointSourceArray[n] = *src;
        }
    }
    gPointSourceHMD = gPointSourceCount;
}
