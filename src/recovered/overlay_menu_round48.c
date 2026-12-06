#include "sf/recovered.h"
void iMenuSetupTextPointers(int32_t count, char **entries, char *cursor) {
    while (count-- > 0) {
        *entries = cursor;
        if (cursor[2] != '*') {
            char ch; int32_t marker = '*';
            cursor++;
            do { ch = cursor[2]; cursor++; } while (ch != marker);
            cursor--;
        }
        *cursor = 0;
        cursor += 5;
        entries++;
    }
}
