#include "sf/recovered.h"

/* iTextAnimateStringOn (SYPHON.MAP; gSystemTick, gSystemState, SysPlaySong). Reveals a text string: the number of
 * characters shown grows with (gSystemTick - start) * speed / 4096; while characters are still appearing a typing
 * sound plays once per tick (flag 4, or system state 4; song 3 in state 7, else 4). The next speed>>12 characters
 * are lit white and every shown character fades a quarter of the way to the string colour (one step when the
 * difference is under 4). Returns 0 once the whole string is shown and the last character has reached the colour.
 * Field names and mTextLastSoundTick (sdata 0x8011F2DC, no map symbol) are authored. */

int32_t iTextAnimateStringOn(uint8_t *text)
{
    typedef struct {
        uint8_t pad_00[4];
        uint8_t r, g, b;
        uint8_t pad_07[9];
    } OnSprite;
    typedef struct {
        OnSprite *sprites;
        uint32_t start;
        uint8_t pad_08[4];
        uint16_t count;
        uint8_t pad_0e[2];
        uint8_t r, g, b;
        uint8_t pad_13;
        uint8_t flags;
        uint8_t pad_15;
        uint16_t speed;
    } OnString;
    extern int32_t mTextLastSoundTick;
    extern uint32_t sTick __asm__("gSystemTick");
    extern void SysPlaySong(int32_t song, int32_t index, int32_t vol, int32_t pan);
    OnString *s = (OnString *)text;
    OnSprite *sp;
    int32_t elapsed;
    int32_t shown;
    int32_t i;
    int32_t extra;

    elapsed = sTick;
    elapsed -= s->start;
    elapsed *= s->speed;
    elapsed /= 4096;
    if (elapsed > s->count) {
        shown = s->count;
    } else {
        if (s->count != 0 && sTick != mTextLastSoundTick && ((s->flags & 4) || gSystemState[0] == 4)) {
            mTextLastSoundTick = sTick;
            if (gSystemState[0] == 7)
                SysPlaySong(5, 3, 0, 0);
            else
                SysPlaySong(5, 4, 0, 0);
        }
        shown = elapsed;
    }
    extra = s->speed >> 12;
    if (shown + extra >= 0 && shown < s->count) {
        int32_t n = extra;
        for (i = 0; i < n; i++) {
            if (shown + i >= s->count) break;
            if (shown + i >= 0) {
                sp = &s->sprites[shown + i];
                sp->r = 255;
                sp->g = 255;
                sp->b = 255;
            }
        }
    }
    sp = s->sprites;
    for (i = 0; i < shown; i++, sp++) {
        uint8_t dr = (s->r - sp->r) / 4;
        uint8_t dg = (s->g - sp->g) / 4;
        uint8_t db = (s->b - sp->b) / 4;
        if (dr)
            sp->r += dr;
        else if (sp->r < s->r)
            sp->r++;
        else if (sp->r > s->r)
            sp->r--;
        if (dg)
            sp->g += dg;
        else if (sp->g < s->g)
            sp->g++;
        else if (sp->g > s->g)
            sp->g--;
        if (db)
            sp->b += db;
        else if (sp->b < s->b)
            sp->b++;
        else if (sp->b > s->b)
            sp->b--;
    }
    sp--;
    if (!(shown == s->count && sp->r == s->r && sp->b == s->g && sp->g == s->b)) return 1;
    return 0;
}