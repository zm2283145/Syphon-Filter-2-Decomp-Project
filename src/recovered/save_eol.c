#include "sf/recovered.h"

/* SaveEOL (SYPHON.MAP; port of SF3 main-b; gLevelIsGabe, gLevelIsCarryover, gSysInfo, mLevelData, mSolData, mPlayerData,
 * SavePlayerPreserve, EGSMiscMemcpy). End of level: preserves the player, advances the current level and the highest
 * level reached, then copies the player data into the start-of-level slot of every following level with the same
 * Gabe/other-character flag until the first level that does not carry the player over. SF2: 20 levels, 43 slots of
 * 152 bytes, 38-word player data; mSaveEOLLock (0x8011F63C, SF3 project's guessed name) is authored. Bit helpers iSaveBitArrayTest/Get (sf/recovered.h) are authored. */
void SaveEOL(void)
{
    extern uint32_t gLevelIsGabe[];
    extern uint32_t gLevelIsCarryover[];
    extern int16_t gSysInfo[];
    extern uint8_t mLevelData[];
    extern uint8_t mSolData[];
    extern uint8_t mPlayerData[];
    extern int32_t mSaveEOLLock;
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t same;
    uint32_t carry;
    int16_t level;
    int32_t i;

    gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    SavePlayerPreserve();
    level = gSysInfo[0];
    mLevelData[0] = level + 1;
    if (level < 20 && mSaveEOLLock == 0) {
        if (mLevelData[1] <= level) {
            mLevelData[1] = level + 1;
        }
        i = level + 1;
        same = iSaveBitArrayTest(gLevelIsGabe, i);
        carry = iSaveBitArrayGet(gLevelIsCarryover, i);
        while (i < 43) {
            if (gabe == same) {
                if (!carry) {
                    return;
                }
                EGSMiscMemcpy(mSolData + i * 152, mPlayerData, 38);
            }
            i++;
            same = iSaveBitArrayTest(gLevelIsGabe, i);
            carry = iSaveBitArrayGet(gLevelIsCarryover, i);
        }
    }
}