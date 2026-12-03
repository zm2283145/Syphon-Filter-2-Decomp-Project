#include "sf/recovered.h"

/* PathGetPoint: SYPHON.MAP name (port of SF3's match). Copies path point 'point' (int16 x/y/z) to position. */
void PathGetPoint(uint8_t *path, int32_t point, int32_t *position)
{
    typedef struct { int16_t x, y, z, unknown_06; } SfPathPoint8;
    typedef struct { int32_t count; SfPathPoint8 *points; } SfPathInfoView;
    extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);    int32_t velocity;
    SfPathInfoView *info = 0;
    SfPathInfoView *found;

    LevelGetPathInfo(*(int16_t *)(path + 2), &velocity, &info);
    found = info;
    position[0] = found->points[point].x;
    position[1] = found->points[point].y;
    position[2] = found->points[point].z;
}