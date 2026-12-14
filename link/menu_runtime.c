#include <stdint.h>
#include "field_view.h"

int32_t MenuSource_8014B128[35], MenuGlobal_8014B1B4;
struct { uint32_t flag, first, second; } MenuTable_8014B288[21];
struct {
    int16_t target[4], current[4], step[4];
} mSelectionRect;
FIELD_VIEW(D_8014B1C0, mSelectionRect, 8, 8);
FIELD_VIEW(D_8014B1C8, mSelectionRect, 16, 8);
FIELD_VIEW(D_8014B1CC, mSelectionRect, 20, 4);
char *mMenuStringTable[118];
FIELD_VIEW(D_8014B4E8, mMenuStringTable, 16, 4);
FIELD_VIEW(menu_093F8, mMenuStringTable, 112, 4);
FIELD_VIEW(menu_093FC, mMenuStringTable, 116, 4);
FIELD_VIEW(menu_09400, mMenuStringTable, 120, 4);
FIELD_VIEW(menu_09404, mMenuStringTable, 124, 4);
FIELD_VIEW(menu_09410, mMenuStringTable, 136, 4);
FIELD_VIEW(menu_09414, mMenuStringTable, 140, 4);
FIELD_VIEW(menu_09418, mMenuStringTable, 144, 4);
FIELD_VIEW(menu_0941C, mMenuStringTable, 148, 4);
FIELD_VIEW(menu_09420, mMenuStringTable, 152, 4);
FIELD_VIEW(menu_09424, mMenuStringTable, 156, 4);
FIELD_VIEW(menu_09434, mMenuStringTable, 172, 4);
FIELD_VIEW(menu_09438, mMenuStringTable, 176, 4);
FIELD_VIEW(menu_0943C, mMenuStringTable, 180, 4);
FIELD_VIEW(menu_09440, mMenuStringTable, 184, 4);
FIELD_VIEW(menu_09444, mMenuStringTable, 188, 4);
FIELD_VIEW(menu_09448, mMenuStringTable, 192, 4);
FIELD_VIEW(menu_0944C, mMenuStringTable, 196, 4);
FIELD_VIEW(menu_09450, mMenuStringTable, 200, 4);
FIELD_VIEW(menu_09454, mMenuStringTable, 204, 4);
FIELD_VIEW(menu_09458, mMenuStringTable, 208, 4);
FIELD_VIEW(menu_09464, mMenuStringTable, 220, 4);
FIELD_VIEW(menu_09468, mMenuStringTable, 224, 4);
FIELD_VIEW(menu_0946C, mMenuStringTable, 228, 4);
FIELD_VIEW(menu_09470, mMenuStringTable, 232, 4);
FIELD_VIEW(menu_09478, mMenuStringTable, 240, 4);
FIELD_VIEW(D_8014B610, mMenuStringTable, 312, 4);
FIELD_VIEW(D_8014B614, mMenuStringTable, 316, 4);
FIELD_VIEW(D_8014B618, mMenuStringTable, 320, 4);
FIELD_VIEW(D_8014B61C, mMenuStringTable, 324, 4);
FIELD_VIEW(D_8014B620, mMenuStringTable, 328, 4);
FIELD_VIEW(D_8014B624, mMenuStringTable, 332, 4);
FIELD_VIEW(D_8014B628, mMenuStringTable, 336, 4);
