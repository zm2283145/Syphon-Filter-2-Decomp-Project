#include "sf/recovered.h"

/* Claude overlay matcher round co27: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_050E4: Chooser item change: wraps the requested item (0 or below -> last, past the end -> 1), resets the header item to full intensity, dims the old current item, makes the requested item current and highlights it, then places the text rectangle on it. */
void title_050E4(int32_t item)
{
    struct TitleItem { int32_t f0; int32_t f4; int32_t *text; };
    extern int32_t D_80156C74;
    extern struct TitleItem D_80156B6C[];
    extern int32_t D_80156BE4[];
    extern void TextSetStringIntensity(int32_t text, int32_t r, int32_t g, int32_t b);
    extern void iSetTextRect(int32_t a, int32_t *text, int32_t b);
    struct TitleItem *p;

    if (D_80156C74 > 0) {
        if (item <= 0)
            item = D_80156C74 - 1;
        else if (item >= D_80156C74)
            item = 1;
        p = D_80156B6C;
        TextSetStringIntensity(*p->text, 180, 180, 240);
        p = &D_80156B6C[D_80156BE4[0]];
        TextSetStringIntensity(*p->text, 110, 130, 200);
        D_80156BE4[0] = item;
        p = &D_80156B6C[item];
        TextSetStringIntensity(*p->text, 180, 180, 240);
        iSetTextRect(0, p->text, 0);
    }
}
