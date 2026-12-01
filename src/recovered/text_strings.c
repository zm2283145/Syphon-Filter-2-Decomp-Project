#include "sf/recovered.h"

void iPlaceString(SfTextStringView *string)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    SfTextGlyphView *last = first;
    while ((SfAddress)(uintptr_t)first <
           string->glyphs + ((uint32_t)string->count << 4)) {
        int32_t delta;
        while ((last + 1)->x > last->x &&
               last < (SfTextGlyphView *)(uintptr_t)string->glyphs +
                      (string->count - 1))
            ++last;
        if (string->flags & 0x40)
            delta = string->anchor_x - (last->x + last->width);
        else if (string->flags & 8)
            delta = string->anchor_x -
                ((last->x + last->width - first->x) / 2 + first->x);
        else
            delta = string->anchor_x - first->x;
        if (delta != 0) {
            while ((SfAddress)(uintptr_t)first <= (SfAddress)(uintptr_t)last) {
                first->x += delta;
                ++first;
            }
        } else
            first = last + 1;
        ++last;
    }
}

void iMoveString(SfTextStringView *string, int32_t x, int32_t y)
{
    SfTextGlyphView *first = (SfTextGlyphView *)(uintptr_t)string->glyphs;
    uint32_t delta;
    string->anchor_x = (int16_t)x;
    delta = (uint32_t)y - (uint32_t)(int32_t)first->y;
    iPlaceString(string);
    if (string->count != 0)
        iTranslateString((uint8_t *)string, 0, (int32_t)delta);
    else
        ((SfTextGlyphView *)(uintptr_t)string->glyphs)->y = (int16_t)y;
}

void iMaybeTextUpdate(void)
{
    uint32_t paused = (uint8_t)SysIsPaused();
    if ((gSystemTick[0] + 1u < mNextUpdate && paused == 0) ||
        mNextUpdate < gSystemTick[0]) {
        if (mNextUpdate != 0xffffffffu)
            EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf2_text_update_entry,
                                     0, 0);
        SysPostMessage(29, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
        mNextUpdate = gSystemTick[0] + 1u;
    }
}
