#include "sf/recovered.h"

typedef void (*TitleMpCallback)(void);
typedef struct TitleMpMode {
    int32_t count;
    uint8_t *entries;
    TitleMpCallback execute;
    TitleMpCallback change;
    TitleMpCallback modify;
    TitleMpCallback setup;
    TitleMpCallback initialize;
    TitleMpCallback leave;
} TitleMpMode;

extern uint8_t mMpMainEntries[], mMpOptionsEntries[], mMpPlayerEntries[], mMpControllerEntries[];
extern void iExecuteMpMain(void), iChangeMpMain(void), iModifyMpMain(void);
extern void iSetupMpMain(void), iInitializeMpMain(void), iLeaveMpMain(void);
extern void iExecuteMpOptions(void), iChangeMpOptions(void), iModifyMpOptions(void);
extern void iSetupMpOptions(void), iInitializeMpOptions(void), iLeaveMpOptions(void);
extern void iExecuteMpPlayer(void), iChangeMpPlayer(void), iModifyMpPlayer(void);
extern void iSetupMpPlayer(void), iInitializeMpPlayer(void), iLeaveMpPlayer(void);
extern void iExecuteMpControl(void), iChangeMpControl(void), iModifyMpController(void);
extern void iInitializeMpControl(void);

TitleMpMode mMpModes[6] = {
    {3, mMpMainEntries, iExecuteMpMain, iChangeMpMain, iModifyMpMain,
     iSetupMpMain, iInitializeMpMain, iLeaveMpMain},
    {7, mMpOptionsEntries, iExecuteMpOptions, iChangeMpOptions, iModifyMpOptions,
     iSetupMpOptions, iInitializeMpOptions, iLeaveMpOptions},
    {6, mMpPlayerEntries, iExecuteMpPlayer, iChangeMpPlayer, iModifyMpPlayer,
     iSetupMpPlayer, iInitializeMpPlayer, iLeaveMpPlayer},
    {6, mMpPlayerEntries + 72, iExecuteMpPlayer, iChangeMpPlayer, iModifyMpPlayer,
     iSetupMpPlayer, iInitializeMpPlayer, iLeaveMpPlayer},
    {9, mMpControllerEntries, iExecuteMpControl, iChangeMpControl, iModifyMpController,
     0, iInitializeMpControl, 0},
    {9, mMpControllerEntries + 108, iExecuteMpControl, iChangeMpControl, iModifyMpController,
     0, iInitializeMpControl, 0},
};
