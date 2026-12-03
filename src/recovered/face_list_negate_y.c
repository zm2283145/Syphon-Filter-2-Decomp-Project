#include "sf/recovered.h"

/* iFaceListNegateY: SYPHON.MAP name (SF2 counterpart after CollisionGobjAddFakeFace, same size 320, same numNegated / negatedList globals). Restores (negate == 0) or negates the Y of every face of the list's nodes, tracking negated faces with flag 0x8000. Shared face/flags locals at function scope and a block-local count give retail's register allocation. */

void iFaceListNegateY(uint8_t *list, uint8_t negate)
{
    extern int32_t numNegated;
    extern SfNegFace *negatedList[];
    SfNegNode *node = *(SfNegNode **)(list + 40);
    SfNegFace *face;
    int32_t i;
    int32_t n;
    uint16_t flags;

    if (!negate) {
        int32_t count = numNegated;
        for (i = 0; i < count; i++) {
            face = negatedList[i];
            face->y = -face->y;
            flags = face->flags;
            face->flags = flags & 0x7FFF;
        }
        numNegated = 0;
        while (node != 0) {
            node->origin->y = -node->origin->y;
            node = node->next;
        }
    } else {
        while (node != 0) {
            n = node->count;
            for (i = 0; i < n; i++) {
                face = node->faces[i];
                flags = face->flags;
                if (!(flags & 0x8000)) {
                    face->y = -face->y;
                    negatedList[numNegated++] = face;
                    face->flags = flags | 0x8000;
                }
            }
            node->origin->y = -node->origin->y;
            node = node->next;
        }
    }
}