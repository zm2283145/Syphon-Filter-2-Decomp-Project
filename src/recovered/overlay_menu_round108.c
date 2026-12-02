#include "sf/recovered.h"

void iCreateMultiString(int32_t count, char *buffer, char **locations, ...)
{
    extern char MenuFormat_80142578[];
    extern int32_t MenuCallee_800F045C(char *destination, const char *format, ...);
    SfAddress *args = (SfAddress *)(&locations + 1);
    while (count-- > 0) {
        args++;
        *locations = buffer;
        buffer += MenuCallee_800F045C(buffer, MenuFormat_80142578, (char *)(uintptr_t)args[-1]) + 1;
        locations++;
    }
}
