/* English MENU .data, based on menu_data_08AE0.c. The pointer table
 * follows one extra word in both revisions. US labels identify the owners. */

extern char MenuFunction_01BCC[];
extern char MenuFunction_01D20[];
extern char MenuFunction_021D4[];
extern char MenuFunction_030C8[];
/* The v1.1 callback sets the disc when the current disc is unknown. */
#ifdef ENGLISH_MENU_REV1
extern void palSelectDisc(void);
#define DISC_CALLBACK ((unsigned int)palSelectDisc)
#else
#define DISC_CALLBACK 0
#endif

extern char MenuFunction_06848[];
extern char MenuSetPendingStateIfActive[];
extern char Menu_iExecuteQuery[];
extern char iChangeBriefing[];
extern char iChangeQuery_menu[];
extern char iChangeVertCentering[];
extern char iCheckForSwappedCD[];
extern char iExecuteWeapon[];
extern char iInitializeLevel[];
extern char iInitializeOption[];
extern char iLeaveWeapon[];
extern char iMenuSetCheat[];
extern char menu_01AE8[];
extern char menu_01C34[];
extern char menu_01D54[];
extern char menu_022E0[];
extern char menu_02494[];
extern char menu_029AC[];
extern char menu_02F00[];
extern char menu_03118[];
extern char menu_032D4[];
extern char menu_03780[];
extern char menu_03CFC[];
extern char menu_04AC4[];
extern char menu_05284[];
extern char menu_056B0[];
extern char menu_05C94[];
extern char menu_05F7C[];
extern char menu_06178[];
extern char menu_06204[];
extern char menu_063D0[];
extern char menu_0645C[];
extern char menu_066C4[];
extern char menu_068C0[];
extern char menu_08AFC[];
extern char menu_08BBC[];
extern char menu_08C04[];
extern char menu_08CB0[];
extern char menu_08CBC[];
extern char menu_08D70[];
extern char menu_08D74[];
extern char menu_09088[];
extern char menu_0908C[];
extern char menu_09090[];
extern char menu_09094[];
extern char menu_09098[];
extern char menu_0909C[];
extern char menu_090A8[];
extern char menu_09138[];
extern char menu_09258[];
extern char menu_092BC[];
extern char menu_09320[];
extern char menu_0939C[];
extern char menu_093A0[];
extern char menu_093A4[];
extern char menu_093A8[];
extern char menu_093AC[];
extern char menu_093B0[];
extern char menu_093F8[];
extern char menu_093FC[];
extern char menu_09400[];
extern char menu_09404[];
extern char menu_09410[];
extern char menu_09414[];
extern char menu_09418[];
extern char menu_0941C[];
extern char menu_09420[];
extern char menu_09424[];
extern char menu_09434[];
extern char menu_09438[];
extern char menu_0943C[];
extern char menu_09440[];
extern char menu_09444[];
extern char menu_09448[];
extern char menu_0944C[];
extern char menu_09450[];
extern char menu_09454[];
extern char menu_09458[];
extern char menu_09464[];
extern char menu_09468[];
extern char menu_0946C[];
extern char menu_09470[];
extern char menu_09478[];

unsigned int mMenuWindow = 0xFFFFFFFF;
unsigned int mMainMenuWindow = 0xFFFFFFFF;
unsigned int mInstructionsWindow = 0xFFFFFFFF;
unsigned int mSecondaryWindow = 0xFFFFFFFF;
unsigned short mCurItem = 0x0000;
unsigned short D_8014AC42 = 0x0000;
unsigned int mVramComplete = 0x00000000;
unsigned int mVramDamaged = 0x00000000;
unsigned int mGenericMenuEntries = 0x00000000;
unsigned int D_8014AC50 = 0x00000000;
unsigned int D_8014AC54 = 0x00000000;
unsigned int D_8014AC58 = 0x00000000;
unsigned int D_8014AC5C = 0x00000000;
unsigned int D_8014AC60[43] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000,
};
unsigned int mMainMenuEntries[2] = {
    0x00000000, (unsigned int)menu_0939C,
};
unsigned int D_8014AD14[16] = {
    (unsigned int)menu_09088, 0x00000000, (unsigned int)menu_093A0, (unsigned int)menu_0908C, 0x00000000, (unsigned int)menu_093A4,
    (unsigned int)menu_09090, 0x00000000, (unsigned int)menu_093A8, (unsigned int)menu_09094, 0x00000000, (unsigned int)menu_093AC,
    (unsigned int)menu_09098, 0x00000000, (unsigned int)menu_093B0, (unsigned int)menu_0909C,
};
unsigned int mOptionMenuEntries[21] = {
    0x00000000, (unsigned int)menu_09410, 0x00000000, 0x00000000, (unsigned int)menu_09414, 0x00000000,
    0x00000000, (unsigned int)menu_09418, 0x00000000, 0x00000000, (unsigned int)menu_0941C, 0x00000000,
    0x00000000, (unsigned int)menu_093F8, 0x00000000, 0x00000000, (unsigned int)menu_093FC, 0x00000000,
    0x00000000, (unsigned int)menu_09400, 0x00000000,
};
unsigned int D_8014ADA8[9] = {
    0x00000004, (unsigned int)menu_09424, 0x00000000, 0x00000000, (unsigned int)menu_09404, 0x00000000,
    0x00000000, (unsigned int)menu_09420, 0x00000000,
};
unsigned int mMapPlayerPointerOffsets[12] = {
    0x03FD0006, 0x0404FDFD, 0xFB0000FC, 0xFCFC06FF, 0x04FBFD03, 0x0005FA00,
    0xFD0300FA, 0xFBFB0303, 0x04000006, 0x0303FAFF, 0xFB0504FC, 0x00FB0300,
};
unsigned int mPlayerMapLocation = 0x0000000F;
unsigned int mMapStandinEntry = 0x00000000;
unsigned int D_8014AE04[2] = {
    0x00000000, 0x00000000,
};
unsigned int mControllerMenuEntries[2] = {
    0x00000003, (unsigned int)menu_09464,
};
unsigned int D_8014AE14[9] = {
    0x00000000, 0x00000002, (unsigned int)menu_09468, 0x00000000, 0x00000003, (unsigned int)menu_09478,
    0x00000000, 0x00000005, (unsigned int)menu_09470,
};
unsigned int D_8014AE38[34] = {
    0x00000000, 0x00000000, (unsigned int)menu_0946C, 0x00000000, 0x00000006, (unsigned int)menu_09434,
    0x00000000, 0x00000006, (unsigned int)menu_09438, 0x00000000, 0x00000006, (unsigned int)menu_0943C,
    0x00000000, 0x00000006, (unsigned int)menu_09440, 0x00000000, 0x00000006, (unsigned int)menu_09444,
    0x00000000, 0x00000006, (unsigned int)menu_09448, 0x00000000, 0x00000006, (unsigned int)menu_0944C,
    0x00000000, 0x00000006, (unsigned int)menu_09450, 0x00000000, 0x00000006, (unsigned int)menu_09454,
    0x00000000, 0x00000007, (unsigned int)menu_09458, 0x00000000,
};
unsigned int mQueryString = 0x00000000;
unsigned int mQueryMenuEntries[3] = {
    0x00000000, (unsigned int)menu_08D70, 0x00000000,
};
unsigned int D_8014AED0 = 0x00000000;
unsigned int D_8014AED4 = 0x00000000;
unsigned int D_8014AED8 = 0x00000000;
unsigned int mQueryType = 0x00000000;
unsigned int mQueryCallback = 0x00000000;
unsigned int mMenuStartTime = 0xFFFFFFFF;
unsigned int mMenuChangeTime = 0xFFFFFFFF;
unsigned int mMainLinks[2] = {
    0x0908060C, 0x0000030A,
};
unsigned int mMenuMode = 0x00000000;
unsigned int mPrevMenuDepth = 0x00000000;
unsigned int mMenuModes = 0x00000006;
unsigned int D_8014AF00[4] = {
    (unsigned int)menu_08BBC, (unsigned int)menu_01AE8, 0x00000000, 0x00000000,
};
unsigned int D_8014AF10 = 0x00000000;
unsigned int D_8014AF14 = (unsigned int)menu_02494;
unsigned int D_8014AF18 = 0x00000000;
unsigned int D_8014AF1C[8] = {
    0x00000000, (unsigned int)menu_090A8, (unsigned int)menu_01C34, (unsigned int)menu_04AC4, (unsigned int)menu_0645C, 0x00000000,
    (unsigned int)iMenuSetCheat, 0x00000000,
};
unsigned int D_8014AF3C[8] = {
    0x00000015, (unsigned int)menu_09138, (unsigned int)MenuFunction_01D20, (unsigned int)iInitializeLevel, 0x00000000, 0x00000000,
    (unsigned int)menu_022E0, 0x00000000,
};
unsigned int D_8014AF5C[16] = {
    0x00000009, (unsigned int)menu_08C04, (unsigned int)menu_01D54, (unsigned int)MenuSetPendingStateIfActive, (unsigned int)iInitializeOption, (unsigned int)MenuFunction_030C8,
    (unsigned int)menu_03780, 0x00000000, 0x0000000F, (unsigned int)menu_08CBC, 0x00000000, 0x00000000,
    (unsigned int)menu_066C4, 0x00000000, (unsigned int)menu_03CFC, 0x00000000,
};
unsigned int D_8014AF9C[8] = {
    0x00000002, (unsigned int)menu_08D74, (unsigned int)Menu_iExecuteQuery, 0x00000000, 0x00000000, 0x00000000,
    (unsigned int)iChangeQuery_menu, 0x00000000,
};
unsigned int D_8014AFBC[16] = {
    0x00000000, (unsigned int)menu_08AFC, (unsigned int)iExecuteWeapon, (unsigned int)menu_05284, 0x00000000, (unsigned int)iLeaveWeapon,
    (unsigned int)menu_02F00, 0x00000000, 0x00000000, 0x00000000, 0x00000000, (unsigned int)menu_056B0,
    0x00000000, (unsigned int)menu_03118, (unsigned int)menu_029AC, (unsigned int)menu_068C0,
};
unsigned int D_8014AFFC[8] = {
    0x00000000, (unsigned int)menu_08AFC, 0x00000000, (unsigned int)menu_05C94, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
unsigned int D_8014B01C[8] = {
    0x00000000, (unsigned int)menu_08AFC, 0x00000000, (unsigned int)menu_05F7C, 0x00000000, 0x00000000,
    0x00000000, 0x00000000,
};
unsigned int D_8014B03C[32] = {
    0x00000000, (unsigned int)menu_08AFC, (unsigned int)MenuFunction_01BCC, (unsigned int)menu_06178, 0x00000000, 0x00000000,
    (unsigned int)iChangeBriefing, 0x00000000, 0x00000000, 0x00000000, (unsigned int)MenuFunction_021D4, (unsigned int)menu_06204,
    0x00000000, (unsigned int)menu_032D4, (unsigned int)iChangeVertCentering, 0x00000000, 0x00000001, (unsigned int)menu_08CB0,
    0x00000000, (unsigned int)menu_063D0, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, (unsigned int)MenuFunction_06848, DISC_CALLBACK,
    0x00000000, (unsigned int)iCheckForSwappedCD,
};
unsigned int mMenuCheatKeys[3] = {
    0x20660400, 0x01E10100, 0x20E30000,
};
unsigned int mCheats[4] = {
    0x00000003, 0x00000004, 0x00000010, 0x003FFFFF,
};
char mCurrentInstructions[4] = "\n";
char D_8014B0DC[4] = "\n";
unsigned int controllerAssignments[3] = {
    0xFFFFFFFF, 0xFFFFFFFF, 0x000000FF,
};
unsigned int mPresetControllerConfiguration[5] = {
    0x02000403, 0x07060501, 0x07020108, 0x00040506, 0x00000803,
};
unsigned int D_8014B100 = 0x00000000;
unsigned int menuWordBeforeBuffers = 0;
unsigned int strbufPtr = (unsigned int)menu_09258;
unsigned int D_8014B108 = (unsigned int)menu_092BC;
unsigned int D_8014B10C = (unsigned int)menu_09320;
unsigned int D_8014B110 = 0x00000000;
unsigned int D_8014B114 = 0x00000000;
unsigned short D_8014B118 = 0x0840;
unsigned short D_8014B11A = 0x0000;
unsigned short D_8014B11C = 0x0000;
unsigned short D_8014B11E = 0x0004;
unsigned short D_8014B120 = 1;
