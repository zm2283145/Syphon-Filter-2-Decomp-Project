#include "sf/recovered.h"

/* Jan prototype mModes symbols and retail callback pointers establish this
 * 15-entry, 32-byte-per-entry layout. Callback signatures are left opaque. */

typedef void (*TitleModeAction)();
typedef struct TitleModeEntry {
    uint32_t flags;
    void *entries;
    TitleModeAction execute;
    TitleModeAction change;
    TitleModeAction setup;
    TitleModeAction initialize;
    TitleModeAction update;
    TitleModeAction leave;
} TitleModeEntry;

extern void SysStopMovie();
extern void iChangeChooser();
extern void iChangeNamer();
extern void iChangeNewGame();
extern void iChangeOther();
extern void iChangeQuery();
extern void iChangeTitle();
extern void iExecuteChooser();
extern void iExecuteIntro();
extern void iExecuteLevel();
extern void iExecuteNamer();
extern void iExecuteNewGame();
extern void iExecuteQuery();
extern void iExecuteSave();
extern void iExecuteTally();
extern void iExecuteTitle();
extern void iExecuteVideo();
extern void iInitializeCheckCD();
extern void iInitializeChooser();
extern void iInitializeDemo();
extern void iInitializeIntro();
extern void iInitializeNamer();
extern void iInitializeQuery();
extern void iInitializeSave();
extern void iInitializeTitle();
extern void iInitializeVideo();
extern void iLeaveLevel();
extern void iLeaveMp();
extern void iLeaveQuery();
extern void iLeaveTally();
extern void iSetupChooser();
extern void iSetupLevel();
extern void iSetupMp();
extern void iSetupNamer();
extern void iSetupTally();
extern void iUpdateCheckCD();
extern void iUpdateDemo();
extern void iUpdateIntro();
extern void iUpdateLevel();
extern void iUpdateMp();
extern void iUpdateNewGame();
extern void iUpdateTitle();
extern void iUpdateVideo();
extern uint8_t mChooserEntries[];
extern uint8_t mLevelEntries[];
extern uint8_t mNamerEntries[];
extern uint8_t mQueryEntries[];
extern uint8_t mSaveEntries[];
extern void titleUpdateMode14();

TitleModeEntry mModes[15] = {
    {2, 0, iExecuteTitle, iChangeTitle, 0, iInitializeTitle, iUpdateTitle, 0}, /* mode 0 */
    {2, mQueryEntries, iExecuteQuery, iChangeQuery, 0, iInitializeQuery, 0, iLeaveQuery}, /* mode 1 */
    {2, mSaveEntries, iExecuteSave, iChangeQuery, 0, iInitializeSave, 0, 0}, /* mode 2 */
    {0, 0, iExecuteIntro, 0, 0, iInitializeIntro, iUpdateIntro, 0}, /* mode 3 */
    {0, mChooserEntries, iExecuteChooser, iChangeChooser, iSetupChooser, iInitializeChooser, 0, 0}, /* mode 4 */
    {0, 0, 0, 0, 0, 0, 0, 0}, /* mode 5 */
    {0, 0, iExecuteVideo, 0, 0, iInitializeVideo, iUpdateVideo, SysStopMovie}, /* mode 6 */
    {2, mNamerEntries, iExecuteNamer, iChangeNamer, iSetupNamer, iInitializeNamer, 0, 0}, /* mode 7 */
    {0, 0, 0, 0, iSetupMp, 0, iUpdateMp, iLeaveMp}, /* mode 8 */
    {21, mLevelEntries, iExecuteLevel, iChangeOther, iSetupLevel, 0, iUpdateLevel, iLeaveLevel}, /* mode 9 */
    {2, 0, iExecuteNewGame, iChangeNewGame, 0, iInitializeTitle, iUpdateNewGame, 0}, /* mode 10 */
    {0, 0, 0, 0, 0, iInitializeCheckCD, iUpdateCheckCD, 0}, /* mode 11 */
    {0, 0, iExecuteVideo, 0, 0, iInitializeDemo, iUpdateDemo, SysStopMovie}, /* mode 12 */
    {7, mLevelEntries, iExecuteTally, 0, iSetupTally, 0, iUpdateMp, iLeaveTally}, /* mode 13 */
    {0, 0, 0, 0, 0, 0, titleUpdateMode14, 0}, /* mode 14 */
};
