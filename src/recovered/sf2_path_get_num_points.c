#include "sf/recovered.h"

/* PathGetNumPoints: SYPHON.MAP name (port of SF3's match). Point count of the path object's level path. */
int32_t PathGetNumPoints(uint8_t *path)
{
    typedef struct { int16_t x, y, z, unknown_06; } SfPathPoint8;
    typedef struct { int32_t count; SfPathPoint8 *points; } SfPathInfoView;
    extern void LevelGetPathInfo(int32_t id, int32_t *velocity, SfPathInfoView **info);    int32_t velocity;
    SfPathInfoView *info = 0;

    LevelGetPathInfo(*(int16_t *)(path + 2), &velocity, &info);
    return info->count;
}