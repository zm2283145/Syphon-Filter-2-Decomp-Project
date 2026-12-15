#include <stdint.h>
#include "field_view.h"

int32_t MenuSource_8014B128[35], MenuGlobal_8014B1B4;
int32_t mapTextLines[6];
FIELD_VIEW(menu_0908C, mapTextLines, 4, 4);
FIELD_VIEW(menu_09090, mapTextLines, 8, 4);
FIELD_VIEW(menu_09094, mapTextLines, 12, 4);
FIELD_VIEW(menu_09098, mapTextLines, 16, 4);
FIELD_VIEW(menu_0909C, mapTextLines, 20, 4);
/* The levels begin twelve records into the same storage range. */
struct { uint32_t type, first, second; } menuItems_8014B1F8[12 + 21];
FIELD_VIEW(MenuTable_8014B288, menuItems_8014B1F8, 144, 252);
struct { uint8_t mode, item; } mPrevMenuModes[11];
/* Three starts, two proven strides. Stop at the third initial byte. */
#ifdef SF_ENGLISH_PAL
char groupText0[241];
FIELD_VIEW(groupText1, groupText0, 80, 160);
FIELD_VIEW(groupText2, groupText0, 240, 1);
#else
char groupText0[201];
FIELD_VIEW(groupText1, groupText0, 100, 100);
FIELD_VIEW(groupText2, groupText0, 200, 1);
#endif
struct {
    int16_t target[4], current[4], step[4];
} mSelectionRect;
FIELD_VIEW(D_8014B1C0, mSelectionRect, 8, 8);
FIELD_VIEW(D_8014B1C8, mSelectionRect, 16, 8);
FIELD_VIEW(D_8014B1CC, mSelectionRect, 20, 4);
char *mMenuStringTable[118];
FIELD_VIEW(menu_0939C, mMenuStringTable, 20, 4);
FIELD_VIEW(menu_093A0, mMenuStringTable, 24, 4);
FIELD_VIEW(menu_093A4, mMenuStringTable, 28, 4);
FIELD_VIEW(menu_093A8, mMenuStringTable, 32, 4);
FIELD_VIEW(menu_093AC, mMenuStringTable, 36, 4);
FIELD_VIEW(menu_093B0, mMenuStringTable, 40, 4);
FIELD_VIEW(D_8014B578, mMenuStringTable, 160, 4);
FIELD_VIEW(D_8014B580, mMenuStringTable, 168, 4);
FIELD_VIEW(D_8014B5C4, mMenuStringTable, 236, 4);
FIELD_VIEW(D_8014B5CC, mMenuStringTable, 244, 4);
FIELD_VIEW(D_8014B62C, mMenuStringTable, 340, 4);
FIELD_VIEW(D_8014B630, mMenuStringTable, 344, 4);
FIELD_VIEW(D_8014B634, mMenuStringTable, 348, 4);
FIELD_VIEW(D_8014B638, mMenuStringTable, 352, 4);
FIELD_VIEW(D_8014B644, mMenuStringTable, 364, 4);
FIELD_VIEW(title0, mMenuStringTable, 368, 4);
FIELD_VIEW(title1, mMenuStringTable, 372, 4);
FIELD_VIEW(title2, mMenuStringTable, 376, 4);
FIELD_VIEW(title3, mMenuStringTable, 380, 4);
FIELD_VIEW(title4, mMenuStringTable, 384, 4);
FIELD_VIEW(group0, mMenuStringTable, 388, 4);
FIELD_VIEW(description0, mMenuStringTable, 392, 12);
FIELD_VIEW(group1, mMenuStringTable, 404, 4);
FIELD_VIEW(description1, mMenuStringTable, 408, 40);
FIELD_VIEW(group2, mMenuStringTable, 448, 4);
FIELD_VIEW(description2, mMenuStringTable, 452, 16);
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
