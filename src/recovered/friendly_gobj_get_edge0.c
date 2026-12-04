#include "sf/recovered.h"

/* iFriendlyGobjGetEdge0 (SYPHON.MAP name by position: SF2 prototype 0x800B408C, same size, after
 * iEdgeListUpdateMovingEdgePositions). Adds an edge to the friendly's candidate edge list (count +0x48, up to 25
 * entries from +0x4C) when its lower end is at most 64 above the friendly's reference height (+0x728) and its upper
 * end is no more than 80 below it (or always when the flag is set); stores the edge's mid height relative to the
 * reference at edge+0x40. Field names are authored. */

void iFriendlyGobjGetEdge0(uint8_t *gobj, uint8_t *friendly, uint8_t *edge, uint8_t flag)
{
    int32_t y0 = *(int32_t *)(edge + 4);
    int32_t y1 = *(int32_t *)(edge + 20);
    int32_t mid = (y0 + y1) / 2 - *(int32_t *)(friendly + 0x728);
    int32_t low;
    int32_t high;

    if (y0 < y1) {
        low = y0 - *(int32_t *)(friendly + 0x728);
        high = y1 - *(int32_t *)(friendly + 0x728);
    } else {
        low = y1 - *(int32_t *)(friendly + 0x728);
        high = y0 - *(int32_t *)(friendly + 0x728);
    }
    if (low < 65 && (high >= -80 || flag) && iFriendlyEdgeListHasRoom(friendly)) {
        ((uint8_t **)(friendly + 0x4C))[(*(int32_t *)(friendly + 0x48))++] = edge;
        *(int16_t *)(edge + 0x40) = mid;
    }
}