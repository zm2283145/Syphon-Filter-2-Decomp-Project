#include "sf/recovered.h"
#include <string.h>

void MenuFunction_05004(int32_t index, char *name)
{
    extern uint8_t menuNames_8012F624[];
    extern char menuExtension_801424E4[4];
    extern void MenuCallee_800F8258(char *dest, const char *source);
    char *cursor;
    int32_t marker;
    int32_t count;
    SfAddress source = *(SfAddress *)(menuNames_8012F624 + index * 36);
    MenuCallee_800F8258(name, (const char *)(uintptr_t)source);
    count = 0;
    if (*name == '.') {
        goto found_extension;
    }
    marker = '.';
    cursor = name;
    do {
        ++cursor;
        ++count;
    } while (*cursor != marker);
found_extension:
    ++count;
    memcpy(name + count, menuExtension_801424E4, 4);
}
