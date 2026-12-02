#include "sf/recovered.h"

int32_t iObjHasPath(const int16_t *object)
{
    extern void InitCallee_8002D3A8(int32_t id, uint32_t *first,
                                    uint32_t *second);
    uint32_t first;
    uint32_t second = 0;
    InitCallee_8002D3A8(object[1], &first, &second);
    return second && first;
}
