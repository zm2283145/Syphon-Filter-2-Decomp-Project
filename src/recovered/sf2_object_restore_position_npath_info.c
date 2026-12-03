#include "sf/recovered.h"

int ObjectRestorePositionNPathInfo(uint8_t *obj, const uint8_t *saved)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { uint8_t low : 3; uint8_t restored : 1; uint8_t high : 4; } ObjFlags;
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    extern int32_t PathGetNumPoints(uint8_t *obj);
    extern void PathGetPoint(uint8_t *obj, int32_t index, Vec *point);
    Vec pos;
    Vec a;
    Vec b;
    Vec d;
    uint8_t *frame;
    int32_t i;
    int32_t n;

    if ((uint8_t)iObjectRestorePosition((uint32_t)obj, saved, &pos.x)) {
        ((ObjFlags *)obj)->restored = 1;
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 12);
        EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        if (*(int32_t *)(frame + 32) != 0)
            EGSFrameUpdateHierarchy(frame);
        *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = 0;
        *(int32_t *)(*(uint8_t **)(obj + 12) + 300) = 0;
        n = PathGetNumPoints(obj);
        PathGetPoint(obj, 0, &a);
        for (i = 1; i < n; i++) {
            PathGetPoint(obj, i, &b);
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            GTEMath_VectorNormal((uint32_t *)&d, (uint32_t *)&d);
            if ((pos.x - a.x) * d.x + (pos.z - a.z) * d.z >= 0) {
                *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = i;
                break;
            }
            a = b;
        }
        if (i >= n)
            *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = n - 1;
        return 1;
    }
    obj[0] = pos.x;
    obj[1] = pos.z;
    ((ObjFlags *)obj)->restored = 0;
    return 0;
}
