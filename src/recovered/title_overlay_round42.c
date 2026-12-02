#include "sf/recovered.h"

void iSetTextRect(int selection, SfAddress *table, int index)
{
    extern uint16_t *titleGetTextRectangle(SfAddress, int);
    extern int32_t mNewMenu;
    extern void SysPlaySong(int, int, int, int);
    extern void iSetSelection(int, int, int, int, int);
    uint16_t *rect = titleGetTextRectangle(table[index], 0);

    rect[0] -= 3;
    rect[1] -= 2;
    rect[2] += 6;
    rect[3] += 4;
    if (!mNewMenu)
        SysPlaySong(5, 2, 0, 0);
    iSetSelection(selection, (int16_t)rect[0], (int16_t)rect[1],
                  (int16_t)rect[2], (int16_t)rect[3]);
}
