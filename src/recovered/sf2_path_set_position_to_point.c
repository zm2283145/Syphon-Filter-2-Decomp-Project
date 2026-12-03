#include "sf/recovered.h"

void PathSetPositionToPoint(char *path, int point)
{
    extern void PathGetPoint(char *, int, uint32_t *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    uint32_t position[4];
    SfFrame *frame = *(SfFrame **)(*(char **)(path + 8) + 12);
    PathGetPoint(path, point, position);
    EGSFrameSetPosition(frame, 0, position);
    EGSFrameUpdateHierarchy(frame);
}
