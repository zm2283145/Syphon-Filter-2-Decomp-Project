/* iAnimateBarBox: SYPHON.MAP name (mapped between InterfaceRadarRemoveGobj and
 * iAddTargetCursor with the same 272-byte size; retail's three callers sit in
 * the following iInterfaceUpdateBars interval). Opens or
 * closes an interface bar box anchored at pos: an open request widens it by 8
 * up to 53 (returning 1 once full), a close request narrows it by 8 and parks
 * all four corners off-screen at (0x400, 0x400) once it is empty (returning 1).
 * gcc-2.7.2-cdk; the unused 16-byte local reproduces retail's empty frame, and
 * the closing clamp compares against grow, which is zero on that path. */
int32_t iAnimateBarBox(uint8_t *box, int16_t *pos, uint8_t grow)
{
    typedef union SfBarXY {
        int32_t w;
        struct {
            int16_t x;
            int16_t y;
        } s;
    } SfBarXY;
    typedef struct SfBarBox {
        uint8_t pad_00[0x10];
        SfBarXY a_10;
        SfBarXY b_14;
        uint8_t pad_18[0x10];
        SfBarXY c_28;
        SfBarXY d_2c;
    } SfBarBox;
#define SF_BAR_XY(x, y) (((x) & 0xffff) | ((y) << 16))
#define bar ((SfBarBox *)box)
    SfBarXY lo;
    SfBarXY hi;
    int32_t width;
    int32_t done;
    int32_t unused[4];

    if (grow || bar->a_10.w != bar->b_14.w) {
        width = bar->b_14.s.x - bar->a_10.s.x;
        hi = bar->b_14;
        lo = bar->a_10;
        if (grow) {
            if (lo.w == hi.w) {
                int32_t x = pos[0] - 3;
                int32_t y = pos[1];

                width = 1;
                done = 0;
                bar->c_28.w = SF_BAR_XY(x, y);
                bar->d_2c.w = SF_BAR_XY(x, y + 4);
                bar->a_10.w = SF_BAR_XY(x, y + 5);
            } else {
                if (width + 8 > 0x34) {
                    width = 0x35;
                    done = 1;
                } else {
                    width += 8;
                    done = 0;
                }
            }
        } else {
            width = ({ int32_t t_ = width - 8; int32_t f_ = t_ > grow; t_ & -f_; });
            done = 0;

            done = 0;
        }
        bar->b_14.w = SF_BAR_XY(pos[0] - 3 + width, pos[1] + 5);
        return done;
    }
    bar->a_10.w = bar->b_14.w = bar->c_28.w = bar->d_2c.w = 0x04000400;
    return 1;
#undef SF_BAR_XY
#undef bar
}
