#include "sf/recovered.h"

/* Claude overlay matcher round co6: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* title_09278: Multiplayer main-menu back handler for one player: on item 2 sets the shared multiplayer mode to 1, leaves the multiplayer main menu, resets the player's item and flags menu 0 for rebuild. The two local register hints (the item-array base in $3 and the scaled index in $2) reproduce the retail prologue allocation and emit no code. */
void title_09278(int32_t player)
{
    extern int32_t TitleCurItem[] __asm__("D_80156BE4");
    extern int32_t mTitleMpMode[7];
    extern int32_t mNewMenu;
    extern void iLeaveMpMain(void);
    register int32_t *base __asm__("$3") = TitleCurItem;
    register int32_t off __asm__("$2") = player << 2;
    struct Item { int32_t v; } *cur = (struct Item *)((uint8_t *)base + off);

    if (cur->v == 2) {
        mTitleMpMode[0] = 1;
        iLeaveMpMain();
        cur->v = 0;
        mNewMenu |= 1;
    }
}
