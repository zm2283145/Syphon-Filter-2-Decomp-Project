#include "sf/recovered.h"

/* LoopThroughBitField: SYPHON.MAP name (port of SF3 main-a's match; caller CreateMonitorAnimList). Walks 'count' words
 * of a bit field from the highest set bit down (GTE leading-zero count, gte_lzc) and adds the object of each set bit to
 * the list: flag != 0 -> gTerrSector[index] (64-byte records), skipped when its header +32 is -1; flag == 0 ->
 * gameObjectsInfo[index] +52 -> +8. */
void LoopThroughBitField(void *list, uint32_t *bits, int count, uint8_t flag)
{
    extern uint8_t *gTerrSector;
    extern void *EGSListAdd_l(void *list, void *item) __asm__("EGSListAdd");
    int base = 0;
    int bit = 0;
    int32_t w;
    uint8_t *item;
    int idx;

    for (; count > 0; count--, base += 32) {
        w = *bits++;
        for (;;) {
            if (w >= 0) {
                bit = 0;
                gte_lzc(bit, w);
            }
#ifdef SF_PS1_MATCHING
            /* empty register barrier (listed in ASM-BARRIER-FUNCTIONS.txt): keeps the "li v0,31" below out of the
             * bltz delay slot, as in retail */
            __asm__ volatile ("" : : : "$2");
#endif
            bit = 31 - bit;
            if (bit < 0) break;
            idx = base + bit;
            if (flag) {
                item = *(uint8_t **)(gTerrSector + idx * 64);
            } else {
                item = *(uint8_t **)(*(uint8_t **)(gameObjectsInfo + idx * 76 + 52) + 8);
            }
            if (!flag || *(int32_t *)(*(uint8_t **)(item + 16) + 32) != -1) {
                EGSListAdd_l(list, item);
            }
            w &= ~(1 << bit);
        }
    }
}
