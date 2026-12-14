#include <stdint.h>
#include "field_view.h"

struct {
    int16_t target[4], current[4], step[4];
} mSelectionRect;
FIELD_VIEW(D_8014B1C0, mSelectionRect, 8, 8);
FIELD_VIEW(D_8014B1C8, mSelectionRect, 16, 8);
FIELD_VIEW(D_8014B1CC, mSelectionRect, 20, 4);
char *mMenuStringTable[118];
