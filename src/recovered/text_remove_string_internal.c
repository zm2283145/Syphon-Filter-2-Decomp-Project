#include "sf/recovered.h"

/* iTextRemoveString: SYPHON.MAP name by position (between TextRemoveString and TextIsStringShowing; same 180 bytes as
 * the SF2 prototype). For every string in the chain it shifts each glyph's colour bytes down by one glyph (the
 * fade-out step) and clamps the string's deadline to the current tick. */
void iTextRemoveString(SfTextStringView *string)
{
    extern uint32_t gSystemTickWord __asm__("gSystemTick");
    int32_t i;

    for (; string != 0; string = (SfTextStringView *)string->next) {
        for (i = 1; i < string->count; i++) {
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[4] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[4];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[5] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[5];
            ((SfTextGlyphView *)string->glyphs)[i].unknown_00[6] = ((SfTextGlyphView *)string->glyphs)[i - 1].unknown_00[6];
        }
        if (string->deadline_08 > gSystemTickWord) {
            string->deadline_08 = gSystemTickWord;
        }
    }
}