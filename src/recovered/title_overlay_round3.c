#include "sf/recovered.h"

int32_t iCardWaitForCompletion(void)
{
    extern int32_t MemCardSync(int32_t, int32_t *, int32_t *);
    extern void iCardCheckError(int32_t);
    int32_t command;
    int32_t result;

    if (MemCardSync(0, &command, &result) > 0) {
        iCardCheckError(result);
        return result == 0;
    }
    return 1;
}
