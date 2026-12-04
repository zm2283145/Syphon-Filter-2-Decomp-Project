#include "sf/recovered.h"

/* SF2 port of the SF3 main-b routine (no SYPHON.MAP counterpart; authored name from SF3, a GUESS): clears mSolData (6536), mPlayerData (152), mLevelData (6356) with EGSMiscMemset plus two gp save words (sf_save_word_f9cc / gSaveTimer, guessed names). */

void SaveClearData(void)
{
    extern uint32_t mSolData[];

    extern uint32_t mPlayerData[];

    extern uint32_t mLevelData[];

    extern uint32_t sf_save_word_f9cc;

    extern int32_t gSaveTimer;
    EGSMiscMemset(mSolData, 0, 6536);
    EGSMiscMemset(mPlayerData, 0, 152);
    EGSMiscMemset(mLevelData, 0, 6356);
    EGSMiscMemset(&sf_save_word_f9cc, 0, 4);
    gSaveTimer = 0;
}