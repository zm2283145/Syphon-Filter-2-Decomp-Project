#include "sf/recovered.h"

int NPCGetGrenadeLink(uint8_t *npc)
{
    struct point { short x, y, z; unsigned short flags; signed char links[3]; char pad; };
    struct vec4 { int x, y, z, w; };
    extern struct point *pathInfo;
    extern struct vec4 pcPos;
    uint8_t *ai = *(uint8_t **)(npc + 28);
    int result = -1;
    int i;
    for (i = 0; i < 3; i++) {
        int link = i[pathInfo[ai[18]].links];
        if (link >= 0 && ((pathInfo[link].flags & 0xf00) >> 8) == 1) {
            struct vec4 v;
            int dist;
            v.x = pathInfo[link].x;
            v.y = pathInfo[link].y;
            v.z = pathInfo[link].z;
            EGSGeometry_GetFuzzyDistancePoint2Point((const int32_t *)&pcPos, (const int32_t *)&v, (void *)&dist);
            if (dist < 768) {
                result = link;
                break;
            }
        }
    }
    return result;
}
