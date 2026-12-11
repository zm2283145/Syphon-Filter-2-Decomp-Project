#include "sf/recovered.h"

void ObjectElectronicDestruction(uint8_t *obj, int32_t unusedSource)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 gExploDir;
    extern void ParticleSmoke(int, struct vec4 *, struct vec4 *, int, int);
    extern void SysPlaySong(int, int, uint8_t *, int);
    extern void ObjectElectricStartShockedSnd(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    struct vec4 v;
    struct vec4 *p = &v;
    int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
    (void)unusedSource;
    v.x = m[5];
    v.y = m[6];
    v.z = m[7];
    v.y = -v.y;
    if (obj[38] != 11) {
        if (obj[38] != 4)
            ParticleSmoke(-1, p, &gExploDir, 1433, 0);
        else
            SysPlaySong(0, 18, obj, 0);
    }
    ObjectElectricStartShockedSnd(obj);
    if ((*(uint8_t **)(obj + 8))[10] & 8)
        EGSAnimShowDetailDef(*(uint8_t **)(obj + 8));
    else if (obj[38] != 4)
        *(short *)(*(uint8_t **)(obj + 24) + 8) = *(short *)(*(uint8_t **)(obj + 24) + 6);
}
