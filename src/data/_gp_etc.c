/* MAIN .sdata 0x8011EC64-0x8011EF0C (680 bytes), 169 object(s).
 * gp-relative scalars split at the addresses the code reads or writes (by access width) and at named globals.
 * Names come from the prototype SYPHON.MAP where it has the object; D_/jtbl_<address> are placeholders.
 * Element types are storage widths; the original declarations are not reconstructed. */

extern char D_80120604[];
extern char gDLA_none[];
extern char gEGSMathIdentityMatrix[];

unsigned short _gp __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EC66 __attribute__((section(".sdata"))) = 0x0000;
unsigned int D_8011EC68 __attribute__((section(".sdata"))) = 0xFFFFFFFF;
unsigned int D_8011EC6C __attribute__((section(".sdata"))) = 0x00000000;
unsigned short gCameraID __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EC72 __attribute__((section(".sdata"))) = 0x0000;
unsigned int gMonitorCam __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EC78 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EC7C __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gObjectFog __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gTerrainFog __attribute__((section(".sdata"))) = 0x000107FF;
unsigned char D_8011EC88 __attribute__((section(".sdata"))) = 0x00;
unsigned char gSplitVertical __attribute__((section(".sdata"))) = 0x01;
unsigned short D_8011EC8A __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EC8C __attribute__((section(".sdata"))) = 0x0001;
unsigned short D_8011EC8E __attribute__((section(".sdata"))) = 0x0000;
unsigned int gFlashlightList __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFlashlightFrame __attribute__((section(".sdata"))) = 0x00000000;
unsigned char gFlashlightHeadFlag __attribute__((section(".sdata"))) = 0x01;
unsigned char gRearViewFlag __attribute__((section(".sdata"))) = 0x00;
unsigned short gFogScrimFlag __attribute__((section(".sdata"))) = 0x0000;
unsigned int gFlashEffect __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ECA0 __attribute__((section(".sdata"))) = 0xFFFFFFFF;
unsigned int gPointSourceList __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gTextureAnimationList[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned int D_8011ECB0 __attribute__((section(".sdata"))) = 0x00000003;
unsigned int dTicks[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned int D_8011ECBC[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned int D_8011ECC4 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ECC8 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ECCC __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_packet_area_word0 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_packet_area_word1 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_packet_area_reserved __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ECDC __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ECE0 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gCollideXZ __attribute__((section(".sdata"))) = 0x00000130;
unsigned char gCollideY __attribute__((section(".sdata"))) = 0x88;
unsigned char D_8011ECE9 __attribute__((section(".sdata"))) = 0x01;
unsigned short D_8011ECEA __attribute__((section(".sdata"))) = 0x0000;
unsigned int gFineCollideXZ __attribute__((section(".sdata"))) = 0x000000A5;
unsigned int D_8011ECF0 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gPointSourceCount[2] __attribute__((section(".sdata"))) = {
    0x00000000, (unsigned int)D_80120604,
};
unsigned int gDisplayInterruptList __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED00 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gDamagePolyPtr __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gScrimModel __attribute__((section(".sdata"))) = 0x00000000;
unsigned short initObjectCount_8011ED0C __attribute__((section(".sdata"))) = 0x00C8;
unsigned short initObjectIndex_8011ED0E __attribute__((section(".sdata"))) = 0xFFFF;
unsigned int D_8011ED10 __attribute__((section(".sdata"))) = 0x000000AD;
char D_8011ED14[8] __attribute__((section(".sdata"))) = "GPU ERR";
unsigned int D_8011ED1C __attribute__((section(".sdata"))) = 0x00000001;
unsigned int D_8011ED20 __attribute__((section(".sdata"))) = 0x00001E00;
char D_8011ED24[8] __attribute__((section(".sdata"))) = "SDPKFL";
unsigned int D_8011ED2C __attribute__((section(".sdata"))) = 0x00000001;
unsigned int D_8011ED30 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED34 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED38 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED3C __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED40 __attribute__((section(".sdata"))) = 0x00000001;
unsigned int D_8011ED44[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00780180,
};
unsigned int D_8011ED4C[2] __attribute__((section(".sdata"))) = {
    0x00780000, 0x00780180,
};
unsigned int D_8011ED54[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00F000C0,
};
unsigned int D_8011ED5C __attribute__((section(".sdata"))) = 0x000000C0;
/* a struct keeps byte alignment (a plain char array would be word aligned) */
struct { unsigned char b[3]; } D_8011ED60 __attribute__((section(".sdata"))) = { { 0xC0, 0x00, 0xF0 } };
unsigned char D_8011ED63 __attribute__((section(".sdata"))) = 0x00;
unsigned int D_8011ED64[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00F00180,
};
unsigned int D_8011ED6C[2] __attribute__((section(".sdata"))) = {
    0x01800200, 0x00800080,
};
unsigned int D_8011ED74 __attribute__((section(".sdata"))) = (unsigned int)gDLA_none;
unsigned int gInfraredModel __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED7C[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned int D_8011ED84 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED88 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED8C __attribute__((section(".sdata"))) = 0x00000000;
unsigned char gHADoneCallback __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011ED91 __attribute__((section(".sdata"))) = 0x00;
unsigned short D_8011ED92 __attribute__((section(".sdata"))) = 0x0000;
unsigned char gImagePtr __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011ED95 __attribute__((section(".sdata"))) = 0x00;
unsigned short D_8011ED96 __attribute__((section(".sdata"))) = 0x0000;
unsigned int gInfraredMode __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011ED9C __attribute__((section(".sdata"))) = 0x00000000;
/* a struct keeps byte alignment (a plain char array would be word aligned) */
struct { unsigned char b[3]; } mEGSHMDAnimationFinishedCallback __attribute__((section(".sdata"))) = { { 0x00, 0x00, 0x00 } };
unsigned char D_8011EDA3 __attribute__((section(".sdata"))) = 0x00;
unsigned short D_8011EDA4 __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EDA6 __attribute__((section(".sdata"))) = 0x0001;
char D_8011EDA8[8] __attribute__((section(".sdata"))) = "IR ERR";
unsigned char D_8011EDB0 __attribute__((section(".sdata"))) = 0x12;
unsigned char D_8011EDB1 __attribute__((section(".sdata"))) = 0x00;
unsigned short D_8011EDB2 __attribute__((section(".sdata"))) = 0x0000;
unsigned int D_8011EDB4 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EDB8[2] __attribute__((section(".sdata"))) = {
    0xFFFF0100, 0x0000FFFF,
};
unsigned int mColorMode __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EDC4 __attribute__((section(".sdata"))) = 0x00000001;
unsigned int gSystemCounter __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gLastFrameCount __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFrameCounter __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gGlobalFrameCounter __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFrameTickCount[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned short menuSourcePair_8011EDE0 __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EDE2 __attribute__((section(".sdata"))) = 0x0000;
unsigned int sf2_callbacks_initialized __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EDE8[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x02000400,
};
unsigned int D_8011EDF0 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EDF4[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned short D_8011EDFC __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EDFE __attribute__((section(".sdata"))) = 0x0000;
unsigned int D_8011EE00 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE04 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE08 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE0C __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE10 __attribute__((section(".sdata"))) = 0x00000000;
unsigned short D_8011EE14 __attribute__((section(".sdata"))) = 0x0000;
unsigned char D_8011EE16 __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011EE17 __attribute__((section(".sdata"))) = 0x00;
unsigned int D_8011EE18[4] __attribute__((section(".sdata"))) = {
    0x00000000, (unsigned int)gEGSMathIdentityMatrix, 0x00000000, 0x00000000,
};
unsigned int gStaticChunk __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gStaticChunkCurrent __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gStaticChunkEnd __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gEndOfMemory __attribute__((section(".sdata"))) = 0x00000000;
unsigned int listCache __attribute__((section(".sdata"))) = 0x00000000;
unsigned short listCount __attribute__((section(".sdata"))) = 0x0000;
unsigned short D_8011EE3E __attribute__((section(".sdata"))) = 0x0000;
unsigned int D_8011EE40[3] __attribute__((section(".sdata"))) = {
    0x00000000, 0x0A732509, 0x00000000,
};
unsigned int gStreamFilePointer __attribute__((section(".sdata"))) = 0x00000000;
unsigned char gIsStreamingFlag __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011EE51 __attribute__((section(".sdata"))) = 0x00;
unsigned short D_8011EE52 __attribute__((section(".sdata"))) = 0x0001;
unsigned int D_8011EE54 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE58 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE5C __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFileErrorCallback __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFogFilePtr __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gFogHeader __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_files_initialized __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_hog_name_sentinel __attribute__((section(".sdata"))) = 0x00000000;
char D_8011EE74[8] __attribute__((section(".sdata"))) = "GABE";
unsigned int D_8011EE7C __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE80 __attribute__((section(".sdata"))) = 0x00000000;
char D_8011EE84[8] __attribute__((section(".sdata"))) = "%s.BNR";
unsigned int mSystemStateDepth __attribute__((section(".sdata"))) = 0x00000001;
unsigned int gSystemState __attribute__((section(".sdata"))) = 0x00000000;
unsigned short gSysHaltState __attribute__((section(".sdata"))) = 0x0001;
unsigned char D_8011EE96 __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011EE97 __attribute__((section(".sdata"))) = 0x00;
unsigned int D_8011EE98 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EE9C[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x00000000,
};
unsigned int D_8011EEA4 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int mDemoWin[2] __attribute__((section(".sdata"))) = {
    0xFFFFFFFF, 0x00000000,
};
char D_8011EEB0[8] __attribute__((section(".sdata"))) = "DEMO";
unsigned int D_8011EEB8 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int sf2_change_clear_rectangle[2] __attribute__((section(".sdata"))) = {
    0x00000000, 0x01E00180,
};
unsigned int gLoadHogFile __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EEC8 __attribute__((section(".sdata"))) = 0x00000000;
char D_8011EECC[8] __attribute__((section(".sdata"))) = "GABERR";
char sf2_stall_name_format[8] __attribute__((section(".sdata"))) = "%s.OVL";
char D_8011EEDC[8] __attribute__((section(".sdata"))) = "MENU";
char D_8011EEE4[8] __attribute__((section(".sdata"))) = "MOVIE";
unsigned short gMoveRequestCount __attribute__((section(".sdata"))) = 0x0000;
unsigned short gPrevMoveRequestCount __attribute__((section(".sdata"))) = 0x0000;
unsigned int D_8011EEF0 __attribute__((section(".sdata"))) = 0x00000001;
unsigned char mMissionFailedMsgFlag __attribute__((section(".sdata"))) = 0x00;
unsigned char D_8011EEF5 __attribute__((section(".sdata"))) = 0x00;
unsigned short mGameOverFadeFlag __attribute__((section(".sdata"))) = 0x0000;
unsigned int gameObjectsInfo __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gGobjArray __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gLevelStartHeap __attribute__((section(".sdata"))) = 0x00000000;
unsigned int D_8011EF04 __attribute__((section(".sdata"))) = 0x00000000;
unsigned int gLevelPostSoundHeap __attribute__((section(".sdata"))) = 0x00000000;
