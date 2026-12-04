#include "sf/recovered.h"

/* InterfaceSetClientRegion: positional SF2 SYPHON.MAP name (same slot/shape in SF2). Stores the client rectangle
 * (x, y, w, h shorts) in the interface's sprite (+28 -> +12, flag bit 0 at +6), then clamps it to the safe screen
 * area (x 12..372, y 10..230 after folding y >= 240 into the second field) and stores the centred left/top/right/
 * bottom margins (+12/+16/+20/+24) and centre offsets (+4 = cx - 192, +8 = cy - 120). */
void InterfaceSetClientRegion(uint8_t *iface, int16_t *rect)
{
    int32_t off, lo, hi;
    uint8_t *spr;

    *(int16_t **)(*(uint8_t **)(iface + 28) + 12) = rect;
    spr = *(uint8_t **)(iface + 28);
    *(uint16_t *)(spr + 6) |= 1;

    off = 0;
    if (rect[0] < 13) {
        off = off + rect[0] - 12;
        lo = 12;
    } else {
        lo = rect[0];
    }
    hi = rect[0] + rect[2];
    if (hi >= 372) {
        off = off + (hi - 372);
        hi = 372;
    }
    off += lo + hi;
    off /= 2;
    *(int32_t *)(iface + 12) = lo - off + 10;
    *(int32_t *)(iface + 20) = hi - off - 10;
    *(int32_t *)(iface + 4) = off - 192;

    {
        int32_t y;
        off = 0;
        if (rect[1] >= 240)
            y = rect[1] - 240;
        else
            y = rect[1];
        if (y < 11) {
            off = off + (y - 10);
            lo = 10;
        } else {
            lo = y;
        }
        hi = y + rect[3];
        if (hi >= 230) {
            off = off + (hi - 230);
            hi = 230;
        }
        off += lo + hi;
        off /= 2;
        *(int32_t *)(iface + 16) = lo - off + 8;
        *(int32_t *)(iface + 24) = hi - off - 8;
        *(int32_t *)(iface + 8) = off - 120;
    }
}