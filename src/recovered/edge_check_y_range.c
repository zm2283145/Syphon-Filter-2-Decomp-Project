#include "sf/recovered.h"

/* Name from the SF2 prototype SYPHON.MAP (same 396-byte size as SF2 iEdgeCheckYRange, after
   iFriendlySolveForYOn2dLine). Intersects the object's facing line with the edge in XZ and checks the
   edge height at that point against the range. */

int32_t iEdgeCheckYRange(uint8_t *edge, int32_t *offset, uint8_t *gobj, SfYrRange *range)
{
    extern void iEdgeINT_IsIntersectXZLine2Line(SfYrLine *a, SfYrLine *b, uint8_t *intersects, int32_t *y, int32_t *point);
    SfYrLine facing;
    SfYrLine line;
    uint8_t hit;
    int32_t y;
    int32_t result = 1;
    int32_t dy;

    facing.point = *(SfYrVec4 *)(gobj + 0x724);
    facing.dir = *(SfYrVec4 *)(edge + 0x30);
    facing.point.x += offset[0];
    facing.point.y += offset[1];
    facing.point.z += offset[2];
    line.point = *(SfYrVec4 *)edge;
    line.dir = *(SfYrVec4 *)(edge + 0x20);
    iEdgeINT_IsIntersectXZLine2Line(&facing, &line, &hit, &y, 0);
    if (hit) {
        int32_t low, high, height;

        dy = y - *(int32_t *)(gobj + 0x728);
        low = range->low_0c;
        high = range->high_10;
        if (!(range->flags_28 & 1)) {
            if (dy < low || high < dy)
                result = 0;
        } else {
            height = *(int32_t *)(gobj + 0x718);
            if (dy < low + height || high < dy) {
                if (dy < low || high + height < dy)
                    result = 0;
            }
        }
    }
    return result;
}