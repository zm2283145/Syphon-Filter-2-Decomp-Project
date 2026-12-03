#include "sf/recovered.h"

void iTextDeleteString(SfTextStringView *string)
{
    typedef struct { uint8_t pad[4]; uint8_t a, b, c; uint8_t pad2[9]; } SfGlyph16;
    SfGlyph16 *glyph;
    int32_t count;
    if (string != 0) {
        count = string->count;
        glyph = (SfGlyph16 *)string->glyphs;
        if (string->next != 0)
            iTextDeleteString((SfTextStringView *)string->next);
        while (count > 0) {
            glyph->c = 0;
            glyph->b = 0;
            glyph->a = 0;
            EGSDisplayDeleteChar((uint8_t *)gTextCamera, (uint8_t *)glyph++);
            count--;
        }
        string->glyphs = 0;
        string->flags = 0;
        string->next = 0;
        string->count = 0;
        string->deadline_08 = 0;
    }
}
