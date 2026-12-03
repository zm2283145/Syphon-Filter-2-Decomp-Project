#include "sf/recovered.h"

/* EGSDisplayFlush: SYPHON.MAP name (port of SF3's match). Waits for drawing, resets and clears both display buffers and
 * clears every ordering table of the standard length (11). */
void EGSDisplayFlush(void)
{
    typedef struct { uint32_t length; uint32_t *org; uint32_t offset; uint32_t point; uint32_t *tag; } GsOT;
    extern GsOT gOtbl_v[2] __asm__("gOtbl");
    extern int ResetGraph(int mode);
    extern void GsSwapDispBuff(void);
    extern void GsClearOt(unsigned short offset, unsigned short point, GsOT *ot);
    int i;

    DrawSync(0);
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    ResetGraph(1);
    EGSDisplayClear();
    GsSwapDispBuff();
    for (i = 0; i < 2; i++) {
        if (gOtbl_v[i].length == 11)
            GsClearOt(0, 0, &gOtbl_v[i]);
    }
    DrawSync(0);
}
