#include "sf/recovered.h"

void iCollisionWall(uint8_t **faces, int32_t *count, uint8_t *gobj)
{
    extern void iCollisionGobjGetCurrentMoveDir(uint8_t *gobj, int32_t *direction);
    extern void iCollisionWall_SeparatedOutToFitOnStack(uint8_t **faces, int32_t *count, uint8_t *gobj, int32_t *direction);
    extern void iCollisionRemoveFaceFromListAndDecrementIndex(uint8_t **faces, int32_t *index, int32_t *count);
    int32_t direction[4];
    int32_t i;
    iCollisionGobjGetCurrentMoveDir(gobj, direction);
    iCollisionWall_SeparatedOutToFitOnStack(faces, count, gobj, direction);
    for (i = 0; i < *count; i++) {
        if (!(*(uint32_t *)(faces[i] + 0xA4) & 1)) {
            iCollisionRemoveFaceFromListAndDecrementIndex(faces, &i, count);
        }
    }
}
