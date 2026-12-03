#include "sf/recovered.h"

/* iCollisionRemoveFaceFromListAndDecrementIndex: SYPHON.MAP name; swaps the face with the last list entry through the inlined iCollisionSwap (include/sf/recovered.h) and decrements count and index. Ported from SF3 main-b. gcc-2.7.2-psx --expand-div. */

void iCollisionRemoveFaceFromListAndDecrementIndex(void **list, int32_t *index, int32_t *count)
{
    --*count;
    iCollisionSwap(&list[*index], &list[*count], 4);
    --*index;
}
