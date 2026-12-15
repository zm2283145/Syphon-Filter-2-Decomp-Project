#include "sf/recovered.h"
#include "field_view.h"

int32_t mLastTickAddedObjectives, mNextTickAllowMsgIncompleteObjectives;
uint32_t mNextTickAllowMsgMissionFailed;
uint8_t gLevelAlerted, gAddingObjectiveViaQuip;
uint32_t *gBriefings;
int16_t gSneakFailObjID, msggameDamageSenderID;
uint8_t gNotKilledByMovingObject, NPCEndActivationFlag;
int32_t gPlayerArmor, gPlayerHitpoints;
uint8_t sf_sys_demo_flag_8011F684;
SfAddress gStallCallback, demoData, D_8011F538;
int32_t D_8011F630, sf_sys_demo_string_8011F52C;
uint8_t sf_sys_demo_blink_8011F530;
_Alignas(4) uint8_t sf_sys_demo_sprites_80127958[5 * sizeof(SfTextGlyphView)];
_Static_assert(sizeof(SfTextGlyphView) == 16, "demo glyph stride");
int16_t gStallTicks;
char gStallName[16];
SfAddress D_8011F55C;
uint8_t D_8011F65C;
int32_t D_8011F560, D_8011F568;
SfAddress D_8011F5A4, gLevelSpecificFinishGobjInitCallback;
int32_t D_8011F70C;
int32_t gRotationPitch_8011F710;
uint8_t AirbasexLeafActive;
SfAddress extraObject, skinResources[2];

struct {
    int32_t count, state[8], subCount, indices[10];
    int16_t ids[2][10];
    uint8_t flags[3][10], pad96[2];
    char *strings[10];
    int16_t parameters[2][6];
    uint8_t attributes[8];
    char *labels[6];
    int32_t type[2], number[2], found[2];
    int16_t subIds[2][4];
    uint8_t subFlags[2][2];
    char *text[5][2];
    char buffer[2][256];
} mLevelObjectives;
_Static_assert(sizeof(mLevelObjectives) == 0x34c, "objectives end at texture animations");
__asm__(".globl D_80127CB8\n.set D_80127CB8, mLevelObjectives + 24\n.size D_80127CB8, 4");
struct {
    int16_t id, id2;
    int32_t count;
    int16_t pairs[16][2];
    uint8_t flags[16], mode[2], pad[2];
} gTextureAnimations[8];
struct { char *text[3]; int32_t count; char *extra[2]; } D_801282CC[2];
int32_t SfCamSpringScalar[9];
struct { int32_t vectors[6][4], maxVelocity, maxAcceleration, gain; } SfCamSpringVector;
uint8_t D_8012B094[26];
int16_t initResult_8011F6DC, gNPCNightVisionStringsGobjID;
uint8_t gNPCNightVisionStringsOn;
SfAddress lensFlareResults_8013C9B0[4];
uint8_t sf_sprite_foot_fx_texture_table_8012ebe4[2][44];
struct {
    uint32_t mode;
    uint16_t tpage;
    uint8_t u, v;
    uint16_t width, height, clutX, clutY;
} gMapList[67];
struct { SfAddress object; uint8_t flags[5], pad[3]; uint32_t words[2]; } D_8012F06C;
SfLosMatrix D_8012F080;
__asm__(".globl D_8012F082\n.set D_8012F082, D_8012F080 + 2\n.size D_8012F082, 2\n"
        ".globl D_8012F084\n.set D_8012F084, D_8012F080 + 4\n.size D_8012F084, 2\n"
        ".globl D_8012F086\n.set D_8012F086, D_8012F080 + 6\n.size D_8012F086, 2\n"
        ".globl D_8012F088\n.set D_8012F088, D_8012F080 + 8\n.size D_8012F088, 2\n"
        ".globl D_8012F08A\n.set D_8012F08A, D_8012F080 + 10\n.size D_8012F08A, 2\n"
        ".globl D_8012F08C\n.set D_8012F08C, D_8012F080 + 12\n.size D_8012F08C, 2\n"
        ".globl D_8012F08E\n.set D_8012F08E, D_8012F080 + 14\n.size D_8012F08E, 2\n"
        ".globl D_8012F090\n.set D_8012F090, D_8012F080 + 16\n.size D_8012F090, 2\n"
        ".globl D_8012F094\n.set D_8012F094, D_8012F080 + 20\n.size D_8012F094, 4\n"
        ".globl D_8012F098\n.set D_8012F098, D_8012F080 + 24\n.size D_8012F098, 4\n"
        ".globl D_8012F09C\n.set D_8012F09C, D_8012F080 + 28\n.size D_8012F09C, 4");

uint32_t mPlayerData[38], mLevelData[1589], sf_save_word_f9cc;
uint32_t gContinueLevel[1], gLevelIsGabe[1], gLevelIsCarryover[1];
int32_t mSaveEOLLock;
struct {
    struct { char name[5]; uint8_t pad[3]; uint32_t options; uint8_t rest[56]; } player[2];
    uint8_t a, b, pad[2], flags, tail[3];
} gMpGameInfo;
_Static_assert(sizeof(gMpGameInfo) == 144, "main clears two players and eight settings bytes");
__asm__(".globl gGameOptionFlags\n.set gGameOptionFlags, gMpGameInfo + 8\n.size gGameOptionFlags, 4");
int32_t npcPos[4], sf_npc_face_direction_delta_801333b4[4];
int32_t D_801333C4[4], D_801333D4[4], D_801333E4[4];
uint32_t npcSlots_801340D4[5];
int16_t aimID, npcGenSlotInc, losEndPointZ;
uint8_t npcDeathfallScreamFlag;
int16_t NPCPopAddID, NPCPopRemoveID;
uint32_t deactivatedIDTick;
uint8_t D_8011F8A4;
SfAddress D_8011F58C;
uint8_t D_8011F68C, gSuperAmmo;
int32_t playerWeaponActionPending, sf_mTargetLastMoving;
int32_t D_8011F5F4;
uint32_t D_8011F5FC;
SfAddress D_8011F600, D_8011F610;
uint8_t D_8011F6CC;
uint8_t (*volatile targetFilter)(int16_t);
struct { int16_t id, pad; uint32_t time; } mTargetTimerList[8];
uint32_t mFlashlightData[17];
struct {
    uint8_t active, pad[3];
    int32_t magnitude, duration, amplitude[4];
    SfAddress frame;
    uint8_t ownFrame[20];
    int32_t position[3], hasParent;
} D_8012C8C4;
_Static_assert(sizeof(D_8012C8C4) == 68, "catwalk shake stride");
int32_t D_8011F66C;
int16_t D_8011F678;
uint8_t D_8011F6A8;
int32_t rightHitMinCos, leftHitMinCos, frontHitMinCos, backHitMinCos;
uint32_t losSortedCount, losHitCount, losSectorHitCount, losWindowCount;
SfLosHitRec losHitArray[20], *losHitsSorted[20], *losBlocker, *losWindowHits[7];
SfLosWindow losSectorHitArray[20];
uint8_t *losWindowArray[7];
int32_t D_801360DC[3], losRay[2][4];
int32_t D_8011F634, D_8011F95C;
SfAddress D_8011F948;
uint16_t D_8011F94C;
/* FindTarget reads the low halfword of the terrain limit. */
__asm__(".globl targetDistanceLimit\n.set targetDistanceLimit, D_8011F634\n"
        ".size targetDistanceLimit, 2");
__asm__(".globl D_80135E94\n.set D_80135E94, losSectorHitArray + 8\n.size D_80135E94, 4\n"
        ".globl contactRayY\n.set contactRayY, losRay + 4\n.size contactRayY, 4\n"
        ".globl contactRayZ\n.set contactRayZ, losRay + 8\n.size contactRayZ, 4\n"
        ".globl contactDirX\n.set contactDirX, losRay + 16\n.size contactDirX, 4\n"
        ".globl contactDirY\n.set contactDirY, losRay + 20\n.size contactDirY, 4\n"
        ".globl contactDirZ\n.set contactDirZ, losRay + 24\n.size contactDirZ, 4");
SfMatrixRotation32View losMatrix, inverseLosMatrix;
/* losRevMatrix in the prototype, between the inverse and saved matrices. */
SfMatrixRotation32View contactScratchBase;

/* iEdgeValidate uses four sets of five vectors followed by validity flags. */
struct EdgeVector { int32_t x, y, z, pad; };
struct { struct EdgeVector points[4][5]; uint8_t valid[16]; } D_8013C7E8;
SfLosMatrix D_8013C938;
struct { int32_t count; struct EdgeVector vertices[4], normal; } D_8013C958;
_Static_assert(sizeof(D_8013C7E8) == 336 && sizeof(D_8013C938) == 32 && sizeof(D_8013C958) == 84,
               "edge workspace extents");

SfAddress masterAnimTMDs, masterAnims, gHanHogFile, gHanLvlHogFile;
SfAddress sf_level_menu_hog_header_word, sf_level_permanent_hog_word, mShadowRequestList;
int32_t gTrackBase, gNumSectors;
int16_t gNightVisionGobjID;
/* OBJ_PARA resets both pointers and moves chutes between idle and active lists. */
SfAddress D_8011F644, D_8011F67C;
uint32_t gNextTickAllowMsgLongText;
uint8_t sf3_player_no_fall_flag, gDeviceDetonated, gStallFaded, gStallLoaded, gInEOLState;
int32_t gMovieStartSector[27], gMovieEndSector[27];
uint8_t sf2_movie_status_bytes[4];
FIELD_VIEW(D_801279AB, sf2_movie_status_bytes, 3, 1);
SfHog D_8011F550, D_8011F584, D_8011F5B0;
uint8_t D_8011F578;
int32_t D_8011F690;
struct { int32_t count; int16_t ids[8]; uint8_t banks[8]; } gLevelEOLMSounds;
struct { int32_t count; int16_t ids[8]; uint8_t banks[8], periodic[8]; } gLevelSOLMSounds;

/* CASGetHipMotion writes fourteen rows starting at base + 4. */
int8_t D_8012C110[15][4];
uint8_t mActFlagList[149];
SfAddress gCASActionDataList[149], gCASAnimDataList[185];
int32_t npcCluelessVisibilityOverride, npcCombatVisibilityOverride, npcVisibilityDistance;
int16_t bossSafeThreshold;
uint8_t npcReturnEnemyNPCIDIndex;
struct { int32_t x, y, z, time; } npcGrenadeDestinationPos[3];
SfAddress sf_npc_hook_first, sf_npc_hook_second, sf_npc_hook_third;
struct {
    int32_t x, z;
    int16_t y, dir[3], target, part, owner, type;
    int32_t damage;
    uint8_t timer, next;
    uint16_t flags;
} damagePacketList[16];
uint8_t damagePacketListStart, damagePacketListAllocIndex;
int32_t D_80134AC0[4];
struct {
    int32_t position[3], pad0c, owner;
    uint32_t time;
    int32_t damage, poison;
    uint8_t landed;
} mGasDamageInfo;
int32_t forceBasis[4][4], forceWeights[3][2];
struct { SfAddress gobj; uint8_t rest[56]; } mShadowPool[6];
int16_t D_8011F9B0[4];
uint8_t gControllerBufSlot[2][34];
SfAddress objActivationList, gLevData2;
int8_t InitGlobal_8011F5A0;
SfAddress terrainHeader, terrainCacheBase, D_8011F9D4;
/* Only the fixed level header. The following room records and strings vary. */
struct { uint8_t fields[0x88]; int32_t rooms; uint32_t word8c; } D_8012B114;
SfAddress levelLoadHeader;
int16_t pointActionMoveMode;
uint8_t npcGrenadeLandedCheck, NPCNumActive;
int16_t npcGrenadeThrowerID[4], generatedID;
uint32_t generatedIDTick;
/* NPCInit resets two independent IDs and seeds the level alert countdown. */
int16_t D_8011F870, D_8011F874;
uint8_t D_8011F89C;
uint8_t D_8011F845, D_8011F8D4;
int16_t D_8011F846, D_8011F860, D_8011F8B4, D_8011F8D8;
/* NPCListAdd selects one of five slots; NPCInitSlot uses three distinct strides. */
_Alignas(4) uint8_t D_801333F4[5][236], D_80133894[5][416], D_801340E8[5][400];
int32_t mLosOverride[4], pcPos[4];
FIELD_VIEW(D_801348D8, mLosOverride, 12, 4);
SfNegFace *negatedList[400];
int32_t lensFlareLimitX[4], lensFlareLimitY[4];
int32_t gCameraOriginalProjections[5];
uint32_t CameraBuffer0[4][0x8c / 4], CameraBuffer1[20][0x144 / 4];
int32_t CameraGlobal1, CameraGlobal2, CameraGlobal3;
int32_t mFadeGobjID, mStartCamID;
int32_t wpnID;  /* Saved item slot, both the store and reload are GP-relative. */
uint8_t mFadeCameraFlag;
SfGsMatrixWords32 gCameraOriginalMatrices[5];
struct { int32_t type, port, value, count; } mVibInstr[6];
uint32_t gFrameTicks[100];
struct { uint32_t words[10]; int32_t used; } mSpareSprite[42];
int32_t mSpareUsed[42];
SfAddress mMMD, mSndMMD;
struct { uint8_t count, reg, channel[16], lo[16], hi[16], pad[2]; } gAMEGroups[16];
uint8_t gAMERegisters[16], *gAMEMacros[16];
struct {
    uint8_t *stream;
    uint32_t start;
    int32_t offset, user, volume, pan, group, reverb;
} TheCue[8], *CueNextRead, *CueNextWrite;
uint16_t sf_xa_sector_header[32];
uint32_t gStartPos, gEndPos;
int32_t gIndex;
uint32_t gUserXACallbackData;
int32_t gUserXACallbackFrame;
struct { int32_t x, y, z, pad; } D_8011FA4C;
FIELD_VIEW(D_8011FA50, D_8011FA4C, 4, 4);
FIELD_VIEW(D_8011FA54, D_8011FA4C, 8, 4);
struct SfRuntimeEvent {
    struct SfRuntimeEvent *prev, *next;
    uint32_t handle, sound;
    int32_t value;
    int16_t kind, reload, delta, countdown, repeat, pad;
    int32_t (*proc)(struct SfRuntimeEvent *, int32_t);
} gEventList[32];
struct { uint32_t address, size, used, links[3]; } gSRAMFreeNodeStorage[17];

SfAddress gTerrainCache, gTextureCache[1], gHogHeader;
SfAddress gSectorMap;
SfSwapState mSwapState;
uint32_t gHogPos, streamCdPosition;
int32_t gSectorsPerBlock, gNumTerrainDataBlocks, gTerrainCacheFreeBlocks, gTerrainCacheInactiveBlocks;
SfAddress gStreamReqListRun, gStreamReqListPause;
SfStreamPoolSlotView gStreamReqs[30];
uint8_t cdResult[8];
int16_t sf_text_window_rect[4];

char *gStringTable[32], *gUseMsgs[36][4];
int32_t D_8011F674;
char *D_8011F688, *D_801385D4[43];
int8_t InitBytes_8012B0BC[2][43];
#define WORD_VIEW(name, table, offset) \
    __asm__(".globl " #name "\n.set " #name ", " #table " + " #offset "\n.size " #name ", 4")
WORD_VIEW(D_80138558, gStringTable, 4);
WORD_VIEW(InitArray_8013BB10, mShadowPool, 4);
WORD_VIEW(InitArray_8013BB40, mShadowPool, 52);
WORD_VIEW(D_8012A504, gMpGameInfo, 76);
FIELD_VIEW(arenaWinLimit, gMpGameInfo, 137, 1);
WORD_VIEW(mpOptionIndex_8012A544, gMpGameInfo, 140);
__asm__(".globl tallyArena\n.set tallyArena, gMpGameInfo + 136\n.size tallyArena, 1");
WORD_VIEW(gLevelCheckpointText, gStringTable, 8);
WORD_VIEW(D_80138578, gStringTable, 36);
WORD_VIEW(D_8013857C, gStringTable, 40);
WORD_VIEW(D_80138580, gStringTable, 44);
WORD_VIEW(D_80138584, gStringTable, 48);
WORD_VIEW(D_80138590, gStringTable, 60);
WORD_VIEW(sniperTargetLabel, gStringTable, 64);
WORD_VIEW(scopeMessages, gStringTable, 68);
WORD_VIEW(InitArray_801385D0, gStringTable, 124);
WORD_VIEW(mMpArenaNamesSource, D_801385D4, 92);
WORD_VIEW(InitArray_8013867C, D_801385D4, 168);
uint8_t mSolData[43][152];
struct { int32_t count, ids[3]; } mObjectTargetableList;
struct { int32_t count, first[4], second[4]; } mHStringObjectInfo;
struct { int32_t id, time; } mStringSubObjectiveInfo[2];
struct {
    int32_t count;
    int16_t object[4], string[4];
    char *text[4];
} gLockedStringTable, gObjectStringTable;
struct {
    int32_t count;
    int16_t object[25], string[25], message[25];
    char *first[25], *second[25];
} gUseStringTable;
struct {
    int32_t count;
    int16_t ids[6], secondary[6];
    uint8_t flags[8];
    char *text[6];
} gSpecialNPCTable;
__asm__(".globl npcData_8013490C\n.set npcData_8013490C, gSpecialNPCTable + 4\n"
        ".size npcData_8013490C, 56");

uint32_t ssThis;
uint32_t gCheatInfo;
uint8_t gDifficultyHard, mStereoModeFlag;
uint32_t D_8011F914, D_8011F91C;
int32_t mXADisc, mXAScenesCDLoc;
uint8_t *mXAScenes, *mXATrash;
uint8_t syncResult[8], readyResult[8], endResult[8];
uint32_t cdWaitStart, cdWaitLimit, cdWaitCount;
uint8_t isoDirectoryCache[9216] __attribute__((aligned(4)));
SfAddress StFunc1, StFunc2, StEmu_Addr, StRingAddr;
uint32_t StCdIntrFlag, CChannel, StCHANNEL, Stframe_no, StRgb24;
uint32_t StEndFrame, StSTART_FLAG, StFinalSector, StStartFrame;
uint16_t Stsector_offset;
uint32_t StRingIdx1, StRingIdx2, StRingIdx3, StRingSize;
uint32_t StMode, StEmu_Idx;
SfAddress StRingBase;
uint32_t streamInterruptState[4], streamReadyState[4];
uint32_t _waitTime, _startTime;
struct { uint32_t words[4]; } padInterrupts[2];
uint32_t padCommandState[4], padPortState[156];
struct { uint32_t savedReturn, reserved[3]; } gtePatchState;
struct { SfAddress pattern; uint32_t reserved; char buffer[40]; } firstFileState;
SfAddress GlobalCallback[3];
uint16_t ssCurrentEvent, ssEventStack[10];
int32_t ssSubtitleFrames;
char ssSubtitleText[256];
uint32_t ssSubtitlePacket[8];
SfHog D_8011F9E8;
SfHog gStreamingHog;
int16_t gStreamingModelSlot, gStreamingModelGobjID;
char *gStreamingModelName;
uint8_t *gStreamingModel;
SfAddress gModelHogs[2];
uint32_t gModelHeaders[2][10];
struct {
    uint8_t pad00[12];
    SfAddress root;
    uint8_t pad10[8];
    SfAddress frames;
    uint8_t pad1c[8];
    SfAddress frameData;
} D_8013BF04;
FIELD_VIEW(D_8013BF10, D_8013BF04, 12, 4);
/* Retail references preserve the prototype's dummy movement and scenery array bounds. */
_Alignas(4) uint8_t dummyMoveInfo[400];
SfAddress gSceneryAnims[12], gSceneryMasterAnims[12];
SfAddress D_8013CBD0[8];
SfListNode tempList[880];
SfFileSlot gFileArray[5];
int16_t generatorSlotID;
uint32_t genData[5];
struct { int16_t id; uint8_t hold, pad; } gSHArray[125];
uint8_t gTexturePageMap[2][32], gVRAMMap[2][33][16];
char terrainHogName[40], D_80136BB4[40];
struct {
    int32_t count;
    int16_t category[8], subtype[8], song[8];
    uint8_t flag[8];
    int32_t type[8];
} gObjectSoundTable;
/* TargetInitGobj allocates 236 bytes when no shared target is supplied. */
uint32_t InitGlobal_8012C7D8[236 / 4];
uint8_t gPlayerRadioFlag;
SfAddress gMoveRequests[30], gPrevMoveRequests[30];
char D_80127BA0[256];
uint8_t gControllerInfo[8][60], gControllerSendBuf[2][2];
SfGraphicsDimensionsView sf2_graphics_dimensions;
_Static_assert(__builtin_offsetof(SfGraphicsDimensionsView, width) == 2 &&
               __builtin_offsetof(SfGraphicsDimensionsView, height) == 4, "screen dimensions");
__asm__(".globl gScreenWidth\n.set gScreenWidth, sf2_graphics_dimensions + 2\n.size gScreenWidth, 2\n"
        ".globl gScreenHeight\n.set gScreenHeight, sf2_graphics_dimensions + 4\n.size gScreenHeight, 2");
struct { int32_t enabled; uint32_t ticks; } gSystemClock;
__asm__(".globl sf2_clock_counter_word\n.set sf2_clock_counter_word, gSystemClock + 4\n"
        ".size sf2_clock_counter_word, 4");
SfAddress gCounterCallbackList;
uint8_t gIsCounterCallbackCodeInProgress;
uint32_t gCallbackArray[5][4];

uint8_t GsDRAWENV[92] __attribute__((aligned(4)));
uint32_t gpuScratch[84];
uint32_t _que[1536];
uint32_t gsClearState[8];
int16_t CLIP2[4], PSDGPU, PSDIDX;
int16_t PSDBASEX[2], PSDBASEY[2], PSDOFSX[2], PSDOFSY[2];
uint32_t GsDISPENV[5];
#ifdef SF_ENGLISH_PAL
FIELD_VIEW(palDisplayRect, GsDISPENV, 8, 8);
FIELD_VIEW(gPalMovieScreenLines, GsDISPENV, 14, 2);
#endif
int32_t HWD0, VWD0, GsCLIP3near, GsCLIP3far;
SfGsMatrixWords32 GsIDMATRIX, GsLIGHTWSMATRIX;
SfGsMatrixWords32 cameraDefaultParameters, D_8013CC50, _LC;
SfGsMatrixWords32 GsWSMATRIX_ORG, D_801208A0, D_801208C0, D_801208E0;
SfGsCoordinate80 D_80120850;
struct { SfGsMatrixWords32 view; SfGsCoordinate80 *super; } D_8011FB84;
/* The five camera slots each have a draw packet and center in both buffers. */
struct { uint32_t words[3]; } drawAreaPackets[10], drawOffsetPackets[10];
struct { int16_t x, y; } drawCenters[10];
SfAddress DSTACK[32];
int32_t PSDCNT, GsLIGHT_MODE;
int16_t GsORGOFSX, GsORGOFSY;
uint32_t scrimPackets[13][8];
SfRectangleWords8View D_8012A16C[13];
SfAddress gCameraList[2], gOutPacket[2];
__asm__(".globl sf2_packet_area_current\n.set sf2_packet_area_current, gOutPacket + 4\n"
        ".size sf2_packet_area_current, 4");
uint16_t gHMDVertTriplets;
char gFogDebugText[8];
uint32_t D_8011F4D8;
uint8_t D_8011F4B0;
int32_t counter1, counter2, D_8011F4E4;
int16_t D_8011F4EC;
int16_t gMaxPackets;
uint32_t sf_fog_scrim_info_word, gImageSize, gInfraredColor;
__asm__(".globl drawBackgroundG\n.set drawBackgroundG, gInfraredColor + 1\n.size drawBackgroundG, 1\n"
        ".globl drawBackgroundB\n.set drawBackgroundB, gInfraredColor + 2\n.size drawBackgroundB, 1");
uint8_t gOtbl[10 * 20] __attribute__((aligned(4)));
uint32_t gFogFlashlight[20];
struct { int32_t used; uint8_t rest[168]; } gHAnimationArray[14];
struct {
    int16_t corners[4][4];
    int32_t active, object;
    uint32_t uv[4];
} gDamagePolys[60];
struct {
    int32_t fields[3];
    uint8_t *data;
    uint8_t rest[52];
} gImages[5];

int32_t gLevelGameObjCount;
uint8_t *gObjectives;
volatile uint32_t gExeTick;
int8_t gCurrentDisc;
uint8_t gMultiPlayerFlag;
uint8_t gLevelReady;
uint8_t sf_main_cheat_available_8011f654;
int32_t gNPCGeneratorCount;
uint32_t gSystemTick[1];
int16_t mCASDelayGobjID;
uint32_t mCASDelayTime, mCASDelayStartTime;
int32_t D_8011F6EC;
uint32_t particleInitFlag;
int32_t *D_8011F904;
SfAddress gTextCamera;
SfTextStringView mStringCache[64];
uint8_t mTextSpriteCache[175 * sizeof(SfTextGlyphView)];
uint32_t mNextUpdate;
struct { int16_t x, y; } POSITION;
FIELD_VIEW(D_8013E6AA, POSITION, 2, 2);
uint8_t *GsOUT_PACKET_P;
uint8_t *D_8011F6E0;
uint8_t gAutoFreeState[24];
int16_t gEnvelopeStatus[24];
uint32_t _spu_RQ[5];
_Static_assert(sizeof(_spu_RQ) == 20, "LIBSPU common size");
SfAddress pathInfo;
SfScriptVarView *ssLevelScript;
uint32_t ssData;
SfScriptVarView *ssCurrentScript;
SfAddress ssScriptArray[64], ssScriptStack[10];
int16_t ssScriptCount;
uint8_t *gameObjectsModelInfo;
uint8_t gMissionFailed;
int32_t npcGetActiveIndex, npcList[11];
uint8_t D_8011F844, D_8011F880;
uint8_t npcActiveIQ[5][64];
SfAddress gNPCGrenadeGobj[3];
SfAddress gNPCGrenadeFrame[3];

struct {
    int16_t level, unknown02;
    SfAddress table;
    uint32_t unknown08;
} gSysInfo;
__asm__(".globl sf2_game_sys_table_slot\n.set sf2_game_sys_table_slot, gSysInfo + 4\n"
        ".size sf2_game_sys_table_slot, 4");
_Alignas(4) uint8_t sysMsgQueue[4 + 100 * sizeof(SfSystemMessageSlotView)];
_Alignas(4) uint8_t D_8012A020[sizeof(sysMsgQueue)];
_Static_assert(sizeof(sysMsgQueue) == 2804, "message queue count and 100 entries");
__asm__(".globl sf2_sys_messages\n.set sf2_sys_messages, sysMsgQueue + 4\n"
        ".size sf2_sys_messages, 2800");
SfAddress exeTickTimerList;
uint32_t fogHeader[144];
struct {
    SfAddress callback;
    int32_t ticks, argument;
} exeTickTimerArray[16];

struct TextureRecord { uint32_t words[11]; };
struct TextureRecord gBulletTextureList[6], D_8012E29C[4], D_8012E34C[4];

uint8_t mSndListenAtCamera, mSndFarSoundsEnabled;
int32_t mScriptedCamInUse;
void (*gGameCamScriptEndCallback)(void);
int32_t mPeriodicSndBankIndex, mPeriodicSongIndex;
uint8_t mPeriodicSongFlag;
SfAddress mSndBankList[10];
struct {
    int32_t state;
    int16_t a, b, id, pad;
    uint8_t mode, distance, reserved[2];
} mSndCallbackInfo[3];
_Static_assert(sizeof(mSndCallbackInfo[0]) == 16 &&
               __builtin_offsetof(typeof(mSndCallbackInfo[0]), id) == 8, "XA callback ID");
__asm__(".globl sf_main_half_80134d24\n.set sf_main_half_80134d24, mSndCallbackInfo + 8\n"
        ".size sf_main_half_80134d24, 2\n"
        ".globl sf_xa_queue_word\n.set sf_xa_queue_word, mSndCallbackInfo + 16\n.size sf_xa_queue_word, 4\n"
        ".globl D_80134D30\n.set D_80134D30, mSndCallbackInfo + 20\n.size D_80134D30, 2\n"
        ".globl D_80134D32\n.set D_80134D32, mSndCallbackInfo + 22\n.size D_80134D32, 2\n"
        ".globl D_80134D34\n.set D_80134D34, mSndCallbackInfo + 24\n.size D_80134D34, 2\n"
        ".globl D_80134D38\n.set D_80134D38, mSndCallbackInfo + 28\n.size D_80134D38, 1\n"
        ".globl D_80134D39\n.set D_80134D39, mSndCallbackInfo + 29\n.size D_80134D39, 1\n"
        ".globl D_80134D3C\n.set D_80134D3C, mSndCallbackInfo + 32\n.size D_80134D3C, 16");
SfLoopSongView mLoopSongUpdateList[8];
struct {
    int8_t bank, first, last, pad;
    int32_t tick, delay;
} D_80134E2C[5];

/* GameSysLevelStop clears both records; SetupMultiplayer indexes the second. */
SfPlayerInfoLocked gPlayerInfo[2];
_Static_assert(sizeof(gPlayerInfo[0]) == 0x55c, "player record stride");
FIELD_VIEW(flightState, gPlayerInfo, 0x398, 2);
FIELD_VIEW(D_8012A90D, gPlayerInfo, 0x399, 1);
__asm__(".globl sf_gPlayer2Info\n.set sf_gPlayer2Info, gPlayerInfo + 0x55c\n"
        ".size sf_gPlayer2Info, 0x55c\n"
        ".globl pickupPlayerQueue\n.set pickupPlayerQueue, gPlayerInfo + 0x424\n.size pickupPlayerQueue, 76");
WORD_VIEW(D_8012A58C, gPlayerInfo, 0x18);
WORD_VIEW(D_8012A640, gPlayerInfo, 0xcc);
WORD_VIEW(D_8012A64C, gPlayerInfo, 0xd8);
WORD_VIEW(gPlayerCameraF8, gPlayerInfo, 0xe0);
WORD_VIEW(D_8012A778, gPlayerInfo, 0x204);
WORD_VIEW(sf2_pause_title_display, sf_gPlayer2Info, 0xe0);
#undef WORD_VIEW

/* InitPointSources and SortHMDs share ten records. The initialized
 * camera pointer in _gp_etc.c selects the second record. */
struct PointSource {
    int32_t words[4];
    int16_t position[3], pad;
    int32_t divisor, red, green, blue;
    uint8_t *object;
} gPointSourceArray[10];
_Static_assert(sizeof(struct PointSource) == 44, "point-source stride");
_Static_assert(__builtin_offsetof(struct PointSource, position) == 16, "light coordinates");
__asm__(".globl D_801205DC\n.set D_801205DC, gPointSourceArray + 4\n.size D_801205DC, 4\n"
        ".globl D_801205E8\n.set D_801205E8, gPointSourceArray + 16\n.size D_801205E8, 6\n"
        ".globl D_80120608\n.set D_80120608, gPointSourceArray + 48\n.size D_80120608, 4\n"
        ".globl D_80120614\n.set D_80120614, gPointSourceArray + 60\n.size D_80120614, 6");
__asm__(".globl D_80120604\n.set D_80120604, gPointSourceArray + 44\n"
        ".size D_80120604, 44\n"
        ".globl D_801205E0\n.set D_801205E0, gPointSourceArray + 8\n.size D_801205E0, 4");

/* GTELOSLoop initializes the sector record up to the contact frame. */
struct {
    int32_t info;
    uint8_t flags[5], pad[3];
    int32_t wc, w10;
} D_80136028;
SfFrame D_8013603C;

SfTextWindowView mWindowList[8];
char mContactLianXingMsg[64];
struct {
    uint8_t slot, active, pad[66];
    uint8_t request, pad45[3];
    int32_t recoil;
    uint8_t tail[24];
} mAnimateAimListInfo[7];
SfLosMatrix mElectrocuteSaved14, mElectrocuteSaved6, mElectrocuteSaved12;
SfLosMatrix mElectrocuteCurrent14, mElectrocuteCurrent6, mElectrocuteCurrent12;
_Static_assert(sizeof(mAnimateAimListInfo[0]) == 100, "AnimateInit slot stride");

struct {
    SfAddress callback;
    uint32_t count, arg;
} gDisplayInterruptArray[12];
struct { int32_t x, y, z; uint32_t angle; } D_801212F0[4];
int32_t lightVector[4];
/* EGSDisplaySortSector appends only while count < 95. */
struct {
    SfAddress model;
    uint8_t type, pad;
    int16_t distance;
    int16_t colors[4];
    int32_t argument;
    SfAddress face;
    int32_t parameter;
    uint32_t flags;
} D_80121340[95];
_Static_assert(sizeof(D_80121340[0]) == 32, "Display subdivision stride");
SfAddress D_80122C60[6], D_80122C84[6], D_80122E80[6];
int16_t D_80122C78[6];
struct {
    uint32_t length;
    SfAddress org;
    uint32_t offset, point;
    SfAddress tag;
} hmdOtbl[24];
_Static_assert(sizeof(hmdOtbl[0]) == 20, "HMD ordering-table stride");

struct {
    int32_t fields[4], value, last;
} mJoyBtnInfo[2][8][16];
_Static_assert(sizeof(mJoyBtnInfo[0]) == 3072, "JoystickInfoReset player stride");

struct {
    uint32_t status, tick;
    uint8_t opaque08[0x20];
    int32_t priority;
    uint8_t opaque2c[0x14];
    uint32_t owner;
    SfAddress owner_proc;
} gChannelStatus[24];
_Static_assert(sizeof(gChannelStatus[0]) == 72, "snd_StartVoiceAllocation channel stride");

/* EGSDisplaySortFogScrim uses both the array base and the mode word.
 * HMDInitOT's historical gCameraArray binding starts at that word. */
struct {
    SfAddress frame;
    uint16_t projection, flags;
    uint8_t pad08[16];
    int32_t mode;
    SfGsMatrixWords32 view;
    uint8_t pad3c[80];
    SfAddress nodes;
    uint8_t pad90[12];
    uint32_t serial;
    uint8_t pada0[320];
} scrimViewSlot[5];
_Static_assert(sizeof(scrimViewSlot) == 0x960, "camera pool ends at display callbacks");
/* GsSetFogParam reads a halfword, a word and the three bytes at +8..10. */
FIELD_VIEW(D_801209E4, scrimViewSlot, 228, 11);
FIELD_VIEW(cameraSector, scrimViewSlot, 416, 2);
FIELD_VIEW(D_80120AE0, scrimViewSlot, 480, 480);
FIELD_VIEW(specialContact, scrimViewSlot, 418, 2);
FIELD_VIEW(sf2_pause_second_camera, scrimViewSlot, 1440, 480);
/* EGSDisplayStopLevel clears flags and word_a0 on camera 3. */
__asm__(".globl resetFlags\n.set resetFlags, scrimViewSlot + 1446\n.size resetFlags, 2\n"
        ".globl resetWord\n.set resetWord, scrimViewSlot + 1600\n.size resetWord, 4");
__asm__(".globl scrimViewMode\n.set scrimViewMode, scrimViewSlot + 24\n"
        ".size scrimViewMode, 4");
__asm__(".globl scrimProjection\n.set scrimProjection, scrimViewSlot + 4\n.size scrimProjection, 2\n"
        ".globl cameraFlags\n.set cameraFlags, scrimViewSlot + 6\n.size cameraFlags, 2\n"
        ".globl scrimViewMatrix\n.set scrimViewMatrix, scrimViewSlot + 28\n.size scrimViewMatrix, 32\n"
        ".globl cameraNodes\n.set cameraNodes, scrimViewSlot + 140\n.size cameraNodes, 4\n"
        ".globl sf_level_serial_8012099c\n.set sf_level_serial_8012099c, scrimViewSlot + 156\n"
        ".size sf_level_serial_8012099c, 4");

uint8_t *sf_npc_generator_table_8011f5b8;
/* The fallback addresses are one player or option record before the
 * corresponding real array. They land inside the HMD block vector. */
SfAddress animationResources[185];
__asm__(".globl sf_use_item_list_npc\n.set sf_use_item_list_npc, animationResources + 480\n"
        ".size sf_use_item_list_npc, 36\n"
        ".globl sf_use_string_list_npc\n.set sf_use_string_list_npc, animationResources + 516\n"
        ".size sf_use_string_list_npc, 100\n"
        ".globl pickupNpcQueue\n.set pickupNpcQueue, animationResources + 616\n.size pickupNpcQueue, 76\n"
        ".globl alternateOptions\n.set alternateOptions, animationResources + 672\n.size alternateOptions, 68");

/* CobjInit wires the two face records and builds the 115-slot free list. */
struct Sector {
    SfAddress model;
    uint8_t pad04[16];
    SfAddress info;
    uint8_t flags[5], pad1d[3];
    int32_t state[2];
    SfAddress lists[5];
    int32_t last;
} *gTerrSector, gCobjDummySector_RotBox, gCobjDummySector_Gobj;
_Static_assert(__builtin_offsetof(struct Sector, lists) == 40, "sector LOS list heads");
__asm__(".globl D_801360A8\n.set D_801360A8, gCobjDummySector_Gobj + 40\n"
        ".size D_801360A8, 20");
int32_t gTerrSectorCount;
uint32_t mCobjInfoAllocation[115][5];
struct {
    uint8_t pad00[8];
    int16_t *normal;
    int16_t vector[4];
    int32_t count;
    int16_t *vertices[4];
} losAnimFace, tempAnimFace;
FIELD_VIEW(contactModeBase, losAnimFace, 8, 4);
__asm__(".globl D_80136100\n.set D_80136100, losAnimFace + 20\n.size D_80136100, 4");
int16_t tempAnimFaceVertices[4][4];
uint8_t D_8011FA20[1];
SfAddress snSavedReturn;
struct FloorQuad {
    struct FloorQuad *prev, *next;
    int32_t flags;
    uint8_t *flag;
    int16_t *normal;
    int16_t vector[4];
    int32_t count;
    int16_t *vertices[4];
} D_8013C158[1];
_Static_assert(sizeof(struct FloorQuad) == 48, "floor quad precedes its vertices");
int16_t D_8013C188[1][4][4];

int16_t numGroups, numActiveParticles, groupUpdateListIndex;
uint8_t *particleGroupPool, *groupUpdateList;
uint8_t *camera, *camera2;
uint8_t D_8011F8EC;
int16_t D_8011F7C0, D_8011F800;
uint32_t D_8011F7D4;
uint8_t D_8011F7E0, D_8011F7E8;
uint8_t D_8011F828, D_8011F82C;
SfAddress D_8011F804;
int16_t D_8011F83C;
/* ParticleFree indexes full records; ParticleInit starts at flags (+32). */
struct ParticleRecord {
    uint8_t pad00[32];
    uint32_t flags;
    int16_t angle, life;
    uint8_t tail[76];
} D_8012FC9C[120];
_Static_assert(sizeof(D_8012FC9C) == 0x3660, "particle pool ends at particleWind");
SfAddress fireLightGroup, prevFireLightGroup;
int16_t D_8011F6B0, gTaserGobjID, fireLightScale;
SfAddress mVestMasterAnim, D_8011F768, D_8011F794, taserShooter;
uint8_t D_8011F724, taserTargetBone, D_8011F7A3, taserSniperFlag;
int32_t D_8011F72C, D_8011F730, D_8011F734, D_8011F74C;
int16_t phaseY0, phaseY1, phase1, phase3, phase5, phase7;
uint16_t phase0, phase2, phase4, phase6;
uint8_t sf_particle_update_fire_light_fader_8011f750;
uint8_t sf_particle_update_fire_light_blast_mark_flag_8011f751;
int16_t D_8011F79C, D_8011F79E, D_8011F7A0;
uint16_t gtVRamTP, gtCLUT;
int16_t gtVRamX, gtVRamY, gtVRamW, gtVRamH;
int16_t D_8011F7B2, D_8011F7B4, D_8011F7B6, D_8011F7B8;
int32_t D_8012FBDC[4], D_8012FBEC[4], fireLightPos[4];
int32_t D_8012FC2C[4], D_8012FC3C[4], D_8012FC4C[4], D_8012FC5C[4];
uint8_t particleHotboxFlag;
int32_t particleHotboxWidth, particleHotboxDepth, particleInHotboxCounter;
int32_t particleHotboxPos[4];
int16_t numActiveGroups, particleInitRadius, particleFloorY, particleTaserState;
int32_t particleInitLife, particleInitColor, particleInitColorMask, particleInitColorDelta;
int32_t particleInitVel[4], particleInitVelMask, particleInitVelShift;
int32_t emitterPos1[4], emitterPos2[4], emitterMask[4], emitterType, emitterLineSlope;
int32_t D_8011F764;
uint8_t D_8011F7FC;
uint8_t *glassBreakSoundPos;
SfParticleAngleView sf2_particle_angle;
__asm__(".globl D_8011F786\n.set D_8011F786, sf2_particle_angle + 2\n"
        ".size D_8011F786, 2\n"
        ".globl D_8011F788\n.set D_8011F788, sf2_particle_angle + 4\n"
        ".size D_8011F788, 4");
uint8_t player2UpdateFlag, particleFireWaveFlag, sf_particle_shatter_size_8011f838;
uint32_t sf_particle_find_floor_override_8011f7c8;
SfAddress camera2Particle, tracerGroup, shellGroup;
/* First flags word through the last life halfword, with stride 116. */
FIELD_VIEW(D_8012FCBC, D_8012FC9C, 32, 13812);
int32_t particleWind[4];
FIELD_VIEW(D_80133300, particleWind, 4, 4);
__asm__(".globl D_80133304\n.set D_80133304, particleWind + 8\n"
        ".size D_80133304, 4");
int16_t cosTable[32];
struct {
    int32_t mode, active, fields[8], intensity, reserved;
    SfAddress frame;
} mPointSrcLights[2];
_Static_assert(sizeof(mPointSrcLights[0]) == 52, "ParticleInit light stride");
__asm__(".globl D_80133350\n.set D_80133350, mPointSrcLights + 4\n.size D_80133350, 48\n"
        ".globl D_80133374\n.set D_80133374, mPointSrcLights + 40\n.size D_80133374, 4\n"
        ".globl D_8013337C\n.set D_8013337C, mPointSrcLights + 48\n.size D_8013337C, 4");
int32_t gPointSourceHMD;
uint8_t gGabeInCamera, gUsingSndBigFire;
SfAddress gCASActionData, gCASAnimData;

uint32_t mMovementTeleportRequestCount;
int32_t mMovementTeleportRequestList[4][15];

struct {
    int16_t matrix[3][3], pad;
    int32_t position[3], extra;
} mWeaponFramePool[30];
_Static_assert(sizeof(mWeaponFramePool[0]) == 36, "pickup save frame stride");
uint8_t mWeaponNext[34], mWeaponPrev[34];
SfAddress mWeaponAnimPool[30];
uint32_t mWeaponUsed[30];

/* iCmnFileWeaponTable caps the game item table at 34 records. */
struct {
    SfAddress name;
    int32_t value;
    uint16_t count, sprite;
    uint8_t fields[20];
    uint32_t flash;
} gWeaponInfo[34];
_Static_assert(sizeof(gWeaponInfo[0]) == 36, "item record stride");
_Static_assert(__builtin_offsetof(__typeof__(gWeaponInfo[0]), flash) == 32, "item flash offset");
FIELD_VIEW(sf_taser_flash_8012F8F0, gWeaponInfo, 19 * 36 + 32, 4);
_Static_assert(sizeof(gWeaponInfo) == 0x4c8, "item table ends at teleport queue");
__asm__(".globl contactClassParams\n.set contactClassParams, gWeaponInfo + 4\n.size contactClassParams, 4\n"
        ".globl gWeaponSpriteInfo\n.set gWeaponSpriteInfo, gWeaponInfo + 8\n.size gWeaponSpriteInfo, 4\n"
        ".globl D_8012F630\n.set D_8012F630, gWeaponInfo + 12\n.size D_8012F630, 4\n"
        ".globl npcItemView\n.set npcItemView, gWeaponInfo + 16\n.size npcItemView, 4\n"
        ".globl npcWeaponInfo\n.set npcWeaponInfo, gWeaponInfo + 20\n.size npcWeaponInfo, 4");
