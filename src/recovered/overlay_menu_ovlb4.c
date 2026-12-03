#include "sf/recovered.h"

/* MENU overlay routines (agent ovl-b), round 4. Names are SYPHON.MAP names;
 * the rectangle view type and field names are authored. */

void iSetTargetRect(int32_t x, int32_t y, int32_t w, int32_t h)
{
    extern struct SF2SelectionRect {
        int16_t target[4];
        int16_t current[4];
        int16_t step[4];
    } mSelectionRect;
    int32_t dx, dy, dw, dh;
    *(int32_t *)&mSelectionRect.target[0] = ((x << 6) & 0xffff) | (y << 22);
    *(int32_t *)&mSelectionRect.target[2] = ((w << 6) & 0xffff) | (h << 22);
    dx = mSelectionRect.target[0] - mSelectionRect.current[0];
    dy = mSelectionRect.target[1] - mSelectionRect.current[1];
    dw = mSelectionRect.target[2] - mSelectionRect.current[2];
    dh = mSelectionRect.target[3] - mSelectionRect.current[3];
    mSelectionRect.step[0] = dx / 4;
    mSelectionRect.step[1] = dy / 4;
    mSelectionRect.step[2] = dw / 4;
    mSelectionRect.step[3] = dh / 4;
}
void iMenuPushMenu(int32_t mode)
{
    extern uint8_t mPrevMenuDepth;
    extern struct SF2MenuModeEntry {
        uint8_t mode;
        uint8_t item;
    } mPrevMenuModes[];
    extern int32_t mMenuMode;
    extern int32_t mCurItem;
    extern void iMenuSetMenu(int32_t mode);
    int32_t i;
    while (mPrevMenuDepth >= 10) {
        for (i = 0; i < 10; i++) {
            mPrevMenuModes[i].mode = mPrevMenuModes[i + 1].mode;
            mPrevMenuModes[i].item = mPrevMenuModes[i + 1].item;
        }
        mPrevMenuDepth--;
    }
    mPrevMenuModes[mPrevMenuDepth].mode = mMenuMode;
    mPrevMenuModes[mPrevMenuDepth].item = mCurItem;
    mPrevMenuDepth++;
    iMenuSetMenu(mode);
}
