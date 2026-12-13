#include "sf/recovered.h"

/* INIT +0x9B38. Build the action and animation lookup tables and count
 * the nonnegative steps in each assigned animation sequence. */
void CASInitOnceOnly(void)
{
    typedef struct { int16_t id; uint8_t rest[30]; } Anim;
    typedef struct {
        int16_t id, seq;
        uint8_t pad[5], count, rest[38];
    } Action;
    typedef struct { int16_t id; uint8_t rest[18]; } Step;
    extern Anim *gCASAnimDataList[], *gCASAnimData, casAnimations[];
    extern Action *gCASActionDataList[], *gCASActionData, casActions[];
    extern Step *gCASAnimSeqList[];
    int i;
    register int j __asm__("$4");
    register Action *action __asm__("$5");
    uint8_t frame[32]; /* Retail reserves 32 bytes without accessing them. */

    gCASActionData = casActions;
    gCASAnimData = casAnimations;
    for (i = 184; i >= 0; --i)
        gCASAnimDataList[i] = 0;
    for (i = 0; gCASAnimData[i].id != -1; ++i)
        gCASAnimDataList[gCASAnimData[i].id] = &gCASAnimData[i];

    for (i = 0; i < 149; ) {
        register Action *entry __asm__("$3");
        gCASActionDataList[gCASActionData[i].id] = &gCASActionData[i];
        entry = &gCASActionData[i];
        action = entry;
        /* Preserve the live table entry across the pointer copy. */
        __asm__ volatile ("" : : "r"(entry));
        action->count = 0;
        if (action->seq != -1) {
            j = 0;
            if (gCASAnimSeqList[action->seq][j].id < 0) {
                /* Retain the separate empty-sequence exit. */
                __asm__ volatile ("");
                i++;
                continue;
            } else {
                register Step *step __asm__("$3");
                do {
                    j++;
                    step = gCASAnimSeqList[action->seq] + j;
                } while (step->id >= 0);
                action->count = j;
            }
        }
        i++;
    }
}
