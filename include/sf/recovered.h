#ifndef SF2_RECOVERED_H
#define SF2_RECOVERED_H

#include <stdint.h>

/* Bounded views of observed PS1 memory. Original type names are unknown. */
typedef uint32_t SfAddress;
typedef struct SfOffset4 { uint32_t word[4]; } SfOffset4;
typedef struct SfVector3Words12 { uint32_t word[3]; } SfVector3Words12;
typedef struct SfMatrixTranslation32View {
    uint8_t opaque_00[20];
    SfVector3Words12 translation;
} SfMatrixTranslation32View;
typedef struct SfMatrixRotation32View {
    uint16_t rotation[9];
    uint16_t unknown_12;
    uint32_t translation[3];
} SfMatrixRotation32View;
typedef struct SfFileSlot { uint32_t word[5]; } SfFileSlot;
typedef struct SfCdLocation { uint8_t byte[4]; } SfCdLocation;
typedef struct SfCdFileInfo {
    SfCdLocation location;
    uint32_t size;
    uint8_t unknown_08[16];
} SfCdFileInfo;
typedef struct SfListNode {
    uint32_t value;
    SfAddress previous, next;
} SfListNode;
typedef struct SfAnim {
    uint8_t unknown_00[0x0c];
    SfAddress frame;
    SfAddress bounds;
} SfAnim;
typedef struct SfBounds { uint32_t word[8]; } SfBounds;
typedef struct SfFrame {
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress node;
} SfFrame;
typedef struct SfFrameNode {
    uint8_t unknown_00[0x14];
    uint32_t x_14, y_18, z_1c;
    SfAddress parent;
    SfAddress next_sibling;
    SfAddress first_child;
    uint8_t dirty_2c, unknown_2d[3];
} SfFrameNode;
typedef struct SfHog { SfAddress header; } SfHog;
typedef struct SfHogHeader {
    uint8_t unknown_00[4];
    uint32_t block_count;
    uint32_t offsets_offset;
    uint32_t names_offset;
    uint32_t data_offset;
} SfHogHeader;
typedef struct SfHogSectorHeaderView {
    SfHogHeader prefix;
    uint8_t unknown_14[2020];
    int32_t start_sector;
    uint32_t tail_size_word;
} SfHogSectorHeaderView;
typedef struct SfStreamRequestView {
    SfAddress destination;
    uint32_t sector, sectors;
    uint8_t kind, unknown_0d[3];
    SfAddress dispatch;
    SfAddress completion;
    uint32_t context;
    int32_t marker_1c;
} SfStreamRequestView;
typedef struct SfStreamPoolSlotView {
    SfStreamRequestView request;
    int32_t index_20;
} SfStreamPoolSlotView;
typedef struct SfTextGlyphView {
    uint8_t unknown_00[8];
    int16_t x, y;
    uint8_t unknown_0c[2], width, unknown_0f;
} SfTextGlyphView;
typedef struct SfTextStringView {
    SfAddress glyphs;
    uint32_t unknown_04, deadline_08;
    uint16_t count;
    int16_t anchor_x;
    uint8_t unknown_10[4], flags, generation, unknown_16[2];
    SfAddress next;
} SfTextStringView;
typedef struct SfTextWindowView {
    uint32_t flags;
    uint8_t color[3], unknown_07;
    int16_t x, y, width, height;
    SfAddress background, strings;
} SfTextWindowView;
typedef struct SfCameraFlagsView {
    uint8_t unknown_00[6];
    uint16_t flags;
} SfCameraFlagsView;
typedef struct SfSystemMessageView {
    uint8_t unknown_00[12];
    uint32_t event;
} SfSystemMessageView;
typedef struct SfSystemMessageQueueView {
    int32_t count;
} SfSystemMessageQueueView;
typedef struct SfSystemMessageCursorView {
    uint8_t unknown_00[4];
    uint16_t type, priority;
} SfSystemMessageCursorView;
typedef struct SfSystemMessageSlotView {
    uint16_t type, priority;
    uint32_t first, second;
    uint32_t argument0, argument1, argument2, argument3;
} SfSystemMessageSlotView;
typedef void (*SfSystemMessageDispatch)(SfSystemMessageSlotView *);
typedef void (*SfSystemMessagePrepare)(SfSystemMessageSlotView *, uint32_t,
                                       uint32_t, uint32_t, uint32_t);
typedef void (*SfSystemMessageObjectDispatch)(SfSystemMessageSlotView *,
                                              uint32_t, SfAddress, uint32_t);
typedef struct SfSystemDispatchView {
    uint32_t unknown_00;
    SfSystemMessageDispatch dispatch;
    SfSystemMessagePrepare prepare;
} SfSystemDispatchView;
typedef struct SfSystemTablePointerView {
    uint32_t unknown_00;
    SfAddress table;
} SfSystemTablePointerView;
typedef struct SfDebugFlagView {
    uint8_t unknown_00[2], flag_02;
} SfDebugFlagView;
typedef struct SfGraphicsDimensionsView {
    uint8_t unknown_00[2];
    uint16_t width, height;
} SfGraphicsDimensionsView;
typedef struct SfGsMatrixWords32 {
    uint32_t words[8];
} SfGsMatrixWords32;
typedef struct SfGsCoordinate80 {
    uint32_t flags00;
    SfGsMatrixWords32 matrix04;
    uint32_t opaque36[9];
    uint32_t parent72;
    uint32_t child76;
} SfGsCoordinate80;
typedef struct SfDispatchWord20View {
    uint8_t unknown_00[20];
    uint32_t word_14;
} SfDispatchWord20View;
typedef struct SfRectangleView {
    int16_t x, y, width, height;
} SfRectangleView;
typedef union SfRectangleWords8View {
    SfRectangleView rectangle;
    uint32_t word[2];
} SfRectangleWords8View;
typedef struct SfDrawMove24View {
    uint8_t unknown_00[3], length;
    uint32_t word[5];
} SfDrawMove24View;
typedef struct SfParticleAngleView {
    uint16_t half_00, half_02;
    uint32_t word_04;
} SfParticleAngleView;
typedef struct SfDisplayHmdRequestStateView {
    uint8_t unknown_00[40];
    uint32_t flags_28;
} SfDisplayHmdRequestStateView;
typedef struct SfDisplayHmdRequestView {
    uint8_t unknown_00[8], flags_08, unknown_09[7];
    SfAddress state_10;
    uint32_t unknown_14;
    SfAddress pointer_18;
    uint32_t unknown_1c[2];
    SfAddress pointer_24;
} SfDisplayHmdRequestView;
typedef struct SfDisplayHaView {
    SfAddress node;
    int16_t type;
    uint8_t unknown_06[2];
    uint32_t flags;
    uint8_t unknown_0c[16];
    SfAddress callback;
    int32_t state_20;
    uint32_t word_24;
    uint8_t unknown_28[4];
    int32_t state_2c;
} SfDisplayHaView;
typedef struct SfMidiNode {
    uint8_t unknown_00[8];
    uint32_t id;
    SfAddress next;
} SfMidiNode;
typedef struct SfCollisionBoxOwner12 {
    uint32_t opaque_00[2];
    uint32_t pointer_08;
} SfCollisionBoxOwner12;
typedef struct SfCollisionBoxFlags12 {
    uint8_t opaque_00[11];
    uint8_t flags_0b;
} SfCollisionBoxFlags12;
typedef struct SfNpcSlot {
    uint8_t unknown_00[0x0c];
    uint32_t word_0c;
    uint8_t unknown_10[4];
    uint32_t word_14;
    uint8_t unknown_18[4];
    SfAddress flags_owner_1c;
} SfNpcSlot;
typedef struct SfNpcFlags {
    uint8_t unknown_00[0x0c];
    uint32_t flags_0c;
} SfNpcFlags;
typedef struct SfCollisionGobj {
    uint8_t unknown_00[0x0c];
    SfAddress collision_0c;
} SfCollisionGobj;
typedef struct SfCollisionModeRoot {
    uint8_t unknown_00[0x160];
    SfAddress mode_pointer_160;
} SfCollisionModeRoot;
typedef struct SfSniperOwner {
    uint8_t unknown_00[0x20];
    SfAddress mode_state_20;
} SfSniperOwner;
typedef struct SfSniperModeState {
    uint8_t unknown_00[0x204];
    uint32_t mode_204;
} SfSniperModeState;
typedef union SfMultiRecord44 {
    uint32_t word[11];
    struct { uint32_t opaque_00; int16_t x,y; uint32_t opaque_08[8],link; } field;
} SfMultiRecord44;
typedef struct SfSpriteMulti {
    int16_t x,y;
    int32_t count;
    uint32_t sprites;
} SfSpriteMulti;
#ifdef SF_PS1_MATCHING
typedef int32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) (pointer)
#define SF_MULTI_SPRITE(pointer) (pointer)
#else
typedef uint32_t SfMultiDelta;
#define SF_MULTI_ACCESS(pointer) ((volatile SfSpriteMulti *)(pointer))
#define SF_MULTI_SPRITE(pointer) ((volatile SfMultiRecord44 *)(pointer))
#endif

/* The PS1 matching path keeps the same 32-bit accesses as the SF1 source. */
#ifdef SF_PS1_MATCHING
#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)(uintptr_t)((owner)->pointer_08))
#else
void *sf_address_to_pointer(SfAddress address);
#define SF_COBJ_FLAGS(owner) ((SfCollisionBoxFlags12 *)sf_address_to_pointer((owner)->pointer_08))
#endif

typedef signed long long SfLinearWide;
#define SF_LINEAR_PRODUCT(a,b) ((uint32_t)((SfLinearWide)(a)*(SfLinearWide)(b)))
#define SF_LINEAR_READ(p,i) ((p)[i])
#define SF_LINEAR_WRITE(p,i,v) ((p)[i]=(v))

#define SF_BITFIELD_TEST(flags_, bit_) \
    __extension__ ({ \
        const uint8_t *sf_flags = (flags_); \
        uint32_t sf_offset = (uint32_t)(uintptr_t)sf_flags & 3u; \
        uint32_t sf_address = (uint32_t)(uintptr_t)sf_flags; \
        int32_t sf_bit, sf_word, sf_index; \
        uint32_t sf_mask; \
        sf_bit = (bit_); \
        if (sf_offset) { \
            sf_bit += sf_offset << 3; \
            sf_address &= ~3u; \
        } \
        sf_word = sf_bit >> 5; \
        sf_index = sf_bit & 31; \
        sf_mask = 1u << sf_index; \
        ((const uint32_t *)(uintptr_t)sf_address)[sf_word] & sf_mask; \
    })

int32_t CobjAddCollisionBoxGobj(SfCollisionBoxOwner12 *owner, uint32_t unused_1,
                                 uint32_t unused_2, uint8_t enable_bit_1,
                                 uint8_t enable_bit_2);
int32_t CobjRemoveCollisionBoxGobj(SfCollisionBoxOwner12 *owner);
int32_t EGSAnimGetBox(const SfAnim *animation, uint32_t reserved, SfBounds *output);
int32_t EGSAnimGetFrame(const SfAnim *animation, SfAddress *frame);
uint32_t EGSHogGetBlockCount(const SfHog *hog);
int32_t EGSHogGetBlock(const SfHog *hog, int32_t index, SfAddress *block);
int32_t EGSHogGetBlockSize(const SfHog *hog, int32_t index, uint32_t *size);
int32_t EGSHogGetIdByName(SfHog *hog, const char *name);
int32_t EGSHogGetBlockName(SfHog *hog, int32_t index, SfAddress *name);
int32_t EGSHogGetBlockInfoFromHeader(SfHogSectorHeaderView *header,
                                    const char *name, uint32_t *offset,
                                    uint32_t *size);
int32_t EGSFileReadHogDirectory(SfFileSlot *file, SfHogSectorHeaderView *header);
SfStreamRequestView *StreamRequest(SfAddress destination, uint32_t sector,
                                   uint32_t sectors, uint32_t kind,
                                   void (*done)(SfStreamRequestView *),
                                   uint32_t context);
void InitStreamRequests(void);
extern SfStreamPoolSlotView gStreamReqs[];
extern SfAddress gTextureCache[];
extern uint8_t sf2_texture_cache_base[];
void DataStreamCallback(SfStreamRequestView *request);
SfStreamRequestView *DataStream(SfAddress destination, uint32_t sector,
                                uint32_t sectors, uint32_t context,
                                SfAddress completion);
int32_t StreamOverlay(const char *name, SfAddress destination, uint32_t capacity,
                      uint32_t context, SfAddress completion);
int32_t OpenHogForStreaming(const char *name, SfHogSectorHeaderView *header);
int32_t StreamHogBlock(const char *name, SfAddress destination, uint32_t capacity,
                       uint32_t context, SfAddress completion);
void FlushStreamReqList(SfAddress *list);
void FlushAllStreamRequests(void);
void iStopCD(void);
void PauseTerrainStream(void);
int32_t StreamLock(void);
void StreamSynchronous(void);
void FlushStreamRequests(uint32_t context);
void CheckStreamRequests(int32_t mode);
void FlushedStreamCallback(SfStreamRequestView *request);
int32_t CdControlF(uint8_t command, const uint8_t *parameters);
int32_t CdControlB(uint8_t command, const uint8_t *parameters, uint8_t *result);
int32_t CdSync(int32_t mode, uint8_t *result);
extern int32_t gSystemState[];
extern SfAddress gStreamReqListRun, gStreamReqListPause, gCurrentStreamReq;
extern uint8_t cdResult[8], sf2_ack_vram_identity[];
int32_t EGSHogOpen(const char *name, uint32_t parameter, SfAddress *hog);
int32_t EGSHogOpenDirectoryOnly(const char *name, uint32_t parameter,
                               SfAddress *header);
int32_t EGSHogOpen_Common(SfAddress file, uint32_t parameter, SfAddress *hog,
                         uint8_t *buffer, uint32_t reserved);
int32_t EGSMathINT_Solve2LinearEquationsIn2Unknowns(const int32_t *input, uint32_t *output);
int32_t EGSMathINT_Solve3LinearEquationsIn3Unknowns(const int32_t *input, uint32_t *output);
int32_t EGSMathINT_SolveLinear3VectorEquationForParameters(
    const int32_t *input, uint32_t *output);
uint32_t EGSMath_VectorINTtoFIX(const uint32_t *input, uint32_t *output);
uint32_t TextComputeChecksum(const uint8_t *text);
void SpriteSetMultiXY(SfSpriteMulti *multi, int32_t x, int32_t y);
void SpriteDestroyMulti(SfSpriteMulti *multi);
int32_t EGSFrameLinkParent(SfFrame *frame, SfFrame *parent);
int32_t EGSFrameUpdateNode(SfFrame *frame);
int32_t iEGSFrameUpdateHierarchyAbove(SfFrame *frame);
int32_t EGSFrameRotateLocalYXZ(SfFrame *frame, const void *rotation);
int32_t EGSFrameRotateYXZ(SfFrame *frame, SfFrame *reference,
                          const void *rotation);
int32_t EGSFrameGetOrientation(const SfFrame *frame, const SfFrame *relative,
                                SfVector3Words12 *orientation);
int32_t EGSFrameGetLocalZ(const SfFrame *frame, const SfFrame *relative,
                           SfVector3Words12 *output);
int32_t EGSFrameGetLocalAxes(const SfFrame *frame, const SfFrame *relative,
                              SfVector3Words12 *x, SfVector3Words12 *y,
                              SfVector3Words12 *z);
int32_t EGSFrameGetRotationMatrix(const SfFrame *frame, const SfFrame *relative,
                                   SfMatrixRotation32View *output);
int32_t EGSFrameGetMatrix(const SfFrame *frame, const SfFrame *relative,
                          SfMatrixTranslation32View *output);
int32_t EGSFrameGetPosition(const SfFrame *frame, const SfFrame *relative,
                            uint32_t *output);
int32_t EGSFrameSetPosition(SfFrame *frame, const SfFrame *relative,
                            const uint32_t *position);
int32_t EGSFrameTransformPoint(const uint32_t *vector, const SfFrame *frame,
                               const SfFrame *relative, uint32_t *output);
int32_t EGSFrameTransformVector(const uint32_t *vector, const SfFrame *frame,
                                const SfFrame *relative, uint32_t *output);
int32_t EGSDisplaySetFogColor(uint8_t *state, const uint8_t *color);
uint32_t EGSDisplayGetHAWithType(const uint8_t *owner, int32_t type);
uint32_t EndFlash(uint8_t *flash);
uint32_t AddFaceToFaceList(uint8_t *object, uint32_t *node);
void NPCUninitSlot(SfNpcSlot *slot);
uint32_t CollisionGobjSetMode(const SfCollisionGobj *gobj, const uint8_t *mode);
uint32_t ObjectHelicopterPartsCheck(uint32_t unused, int32_t part);
uint32_t SniperModeHasCursor(const SfSniperOwner *owner);
uint32_t SniperModeHasScope(const SfSniperOwner *owner);
void ObjectSoundBlockInit(uint32_t *block);
uint32_t Textstrlen(const uint8_t *text);
void EGSCameraSetReferenceAnim(uint8_t *camera, const uint32_t *animation);
void GameCameraCurrentModeGetDefaultDistance(uint8_t *camera, uint32_t *output);
void GameCameraCurrentModeGetDefaultPitchAngle(uint8_t *camera, uint32_t *output);
uint32_t iCASRequest(uint8_t *queue, uint32_t request);
void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2, uint32_t a3);
void iMovementInfoInitPathInfo(uint32_t *movement);
void SYSMovementInit(void);
void SetNextTickAllowMsgLongText(uint32_t value);
uint32_t WeaponNumAvailable(const uint8_t *owner);
void CollisionGetHumanSphereCenter(const uint8_t *gobj, uint32_t height, int32_t *output);
void iCollisionAugmentBox(const int32_t *delta, uint32_t *box);
void CollisionClearFakeFaces(const uint8_t *object);
uint32_t IsWideDoor(const uint8_t *gobj);
uint32_t iBonesModGetSkeletonState(uint8_t a0, uint8_t a1, uint8_t a2,
                                   uint8_t a3, uint8_t a4, uint8_t a5);
void EGSListInit(void);
SfAddress EGSListAdd(SfAddress *list, uint32_t value);
SfAddress EGSListAddToEnd(SfAddress *list, SfListNode *end, uint32_t value);
void EGSListRemove(SfAddress *list, SfListNode *node);
void EGSListFlush(SfAddress *list);
uint8_t *EGSListFind(const uint8_t *list, const uint8_t *end, uint32_t value);
void EGSMiscBitCopy(uint8_t *destination, const uint8_t *source, int32_t bits);
void FileCloseFog(void);
uint32_t EGSFileGetBufferSize(const uint8_t *file, uint32_t *size);
int32_t EGSFileClose(SfAddress *file);
SfAddress FindFreeFile(void);
int32_t fileSetCdLocation(SfFileSlot *file);
int32_t EGSFileRewind(SfFileSlot *file);
void fileCallErrorCallback(int32_t error);
int32_t CdInit(void);
int32_t CdControl(uint8_t command, const SfCdLocation *parameters, uint8_t *result);
int32_t EGSFileStreamPause(int32_t mode);
int32_t CdRead(int32_t sectors, void *buffer, int32_t mode);
int32_t CdReadSync(int32_t mode, uint8_t *result);
int32_t EGSFileRead(SfFileSlot *file, void *buffer, uint32_t size, uint32_t *read);
int32_t EGSFileOpen(const char *name, SfAddress *file);
SfCdFileInfo *EGSFileSearchCD(SfCdFileInfo *entry, const char *name);
SfCdFileInfo *CdSearchFile(SfCdFileInfo *entry, const char *name);
char *strrchr(const char *text, int32_t character);
char *strchr(const char *text, int32_t character);
char *strcpy(char *destination, const char *source);
int32_t strcmp(const char *left, const char *right);
void BFSet(uint32_t *dst, const uint32_t *src, int32_t bits);
uint32_t BFCompEQ(const uint32_t *data, const uint32_t *mask, int32_t bits);
uint8_t BFCompNZ(const uint32_t *data, const uint32_t *mask, int32_t bits);
void npcForcePath(const uint8_t *gobj, uint8_t path);
void EGSDisplayBuildLineF(uint8_t *packet, uint32_t color, uint32_t xy0, uint32_t xy1);
void EGSDisplayBuildTile1(uint8_t *packet, uint32_t color, uint32_t xy);
uint8_t *EGSDisplayGetHA(const uint8_t *gobj, int32_t type);
int32_t EGSDisplayHAStop(uint8_t *owner, int32_t type);
uint8_t *iGameCameraFindFirstFixedCamWithMatchingCameraMode(const uint8_t *camera,
                                                            uint32_t mode);
uint8_t *iGameCameraFindFixedCamListEntry(const uint8_t *camera, uint32_t mode,
                                          const uint8_t *frame, SfAddress wanted);
uint32_t JoystickGobjIsInPureStrafeAndDefaultCASModeAndNotCollidingWithWall(
    const uint8_t *object);
uint32_t *TransMatrix(uint32_t *matrix, const uint32_t *translation);
uint8_t *TransposeMatrix(const uint8_t *source, uint8_t *output);
uint32_t *ApplyMatrixLV(const uint8_t *matrix, const uint32_t *input,
                        uint32_t *output);
void EGSDisplayFlashlightInit(uint32_t *light);
uint32_t GetTPage(uint32_t type, uint32_t abr, uint32_t x, uint32_t y);
uint32_t ReadVarLen(const uint8_t *data, uint32_t *length);
int32_t CdPosToInt(const uint8_t *position);
uint8_t *CdIntToPos(int32_t sector, uint8_t *position);
int32_t snd_CDPosToLong(const uint8_t *position);
uint8_t *snd_CDLongToPos(uint32_t sector, uint8_t *position);
int32_t npcIsPosInThisDirection(const int32_t *position,
                                const int32_t *direction,
                                const int32_t *origin);
void snd_ResetControllers(uint8_t *state);
void SpriteInit(uint8_t *sprite, int32_t count);
void PhysicsGobjDampenRotation(const uint8_t *object, uint32_t coefficient);
uint32_t iInterpColor(uint32_t from_color, uint32_t to_color,
                      int32_t duration, int32_t phase);
void iUseUpdateStringData(uint8_t *data, int32_t index);
void iPickupUpdateData(uint8_t *data, int32_t index);
uint32_t SaveVerifyData(const uint32_t *data);
uint32_t EGSGeometry_GetDistancePoint2Plane(const uint32_t *point,
                                           const uint32_t *plane,
                                           uint32_t *output);
uint32_t EGSGeometry_VectorProjectOnPlane(const uint32_t *vector,
                                          const uint32_t *normal,
                                          uint32_t *output);
uint32_t EGSGeometry_VectorReflectAboutUnitNormal(const uint32_t *vector,
                                                  const uint32_t *normal,
                                                  uint32_t *output);
void iAnimateFrameSaveOffLocalMatrix(const uint8_t *frame, uint8_t *output);
SfAddress EGSDisplayGetPointSector(const uint8_t *display,
                                   const int32_t *position);
SfAddress EGSDisplayGetHMDSector(const uint8_t *display, const uint8_t *hmd);
int32_t EGSDisplayGetAnimSector(const uint8_t *display, const uint8_t *hmd);
void iDamageGetDir(const int32_t *source, const uint8_t *object, int32_t *output);
uint8_t *EGSDisplayHAGetHipMotionArray(const uint8_t *owner);
void iFaceCollisionClearOutTempProximityBits(uint8_t *face);
void snd_ToneOwnerProc(uint32_t tone, uint8_t *owner, int32_t event);
void TextSpriteInitialize(uint8_t *sprites, uint32_t count);
void ShadowCalculateProjectionMatrixTranslation(const uint8_t *shadow,
                                                 uint8_t *projection);
int32_t GameVelocityToMilesPerHour(int32_t value);
void getClosestEquivalentAngle(int32_t angle, int32_t reference, int32_t *output);
int32_t snd_GetDopplerPitchMod(int32_t value);
void iTranslateString(uint8_t *node, int32_t dx, int32_t dy);
void iPlaceString(SfTextStringView *string);
void iMoveString(SfTextStringView *string, int32_t x, int32_t y);
void iMaybeTextUpdate(void);
extern uint32_t gSystemTick[], mNextUpdate;
extern uint8_t sf2_text_update_entry[];
int32_t SysIsPaused(void);
extern uint32_t sf2_system_state;
extern uint8_t gSysHaltState, gLevelReady;
void SysSaveScreen(uint32_t value);
void SysReallyHalt(void);
void SysHalt(uint32_t state);
void SysStartLevel(void);
void SysStatePush(uint32_t state);
void SysStatePop(void);
extern uint32_t mSystemStateDepth, mSystemStateStack[];
void iSysStartState(uint32_t state, uint32_t pushing);
void RestoreIRMode(void);
extern uint8_t gCameraArray[];
void EGSDisplayInfraredOn(uint8_t *camera, uint32_t mode);
void EGSDisplayInfraredOff(uint8_t *camera);
void EGSDisplayRequestAnimateHMD(SfDisplayHmdRequestView *display);
void EGSDisplayAnimateHMD(SfDisplayHmdRequestView *display);
extern uint32_t sf2_infrared_active;
void EGSDisplayPacketAreaFree(void);
extern uint32_t sf2_packet_area_word0, sf2_packet_area_word1;
extern uint32_t sf2_packet_area_reserved, sf2_packet_area_base;
extern uint32_t sf2_packet_area_current;
int32_t DrawSync(int32_t mode);
void ClearImage(const SfRectangleView *rectangle, uint32_t red,
                uint32_t green, uint32_t blue);
void SetDrawMove(SfDrawMove24View *packet,
                 const SfRectangleWords8View *rectangle, int32_t x, int32_t y);
extern uint32_t sf_video_mode_word;
uint32_t GetVideoMode(void);
void ParticleInitAngle(uint32_t first, uint32_t second, uint32_t third);
extern SfParticleAngleView sf2_particle_angle;
void ParticleInitLifeColorNoInfrared(uint32_t life, uint32_t color);
void ParticleInitLifeColor(uint32_t life, uint32_t color);
void ParticleInitDirectionZero(void);
extern uint32_t sf2_particle_direction_word0, sf2_particle_direction_word1;
extern uint32_t sf2_particle_direction_vector[];
extern uint32_t sf2_particle_life_color_word0, sf2_particle_life_color_word1;
extern uint32_t sf2_particle_life_color_word2, sf2_particle_life_color_word3;
void iSysFinallyPause(void);
extern SfCameraFlagsView sf2_pause_camera, sf2_pause_second_camera;
extern uint8_t gMultiPlayerFlag;
extern SfAddress sf2_pause_title_display;
void InterfaceForceOff(uint32_t first, uint32_t second);
void sf2_pause_object_mode(SfAddress object, uint32_t mode);
void SysStall(const char *name, uint32_t unused, SfAddress callback);
void SysStallCheck(void);
void StallOverlayCallback(void);
void StallFadeCallback(void);
extern uint8_t gStallLoaded, gStallFaded;
extern int16_t gStallTicks;
extern SfAddress gStallCallback;
extern char gStallName[];
/* Address-only format binding; its original extent and payload are unknown. */
extern const char sf2_stall_name_format;
uint32_t InterfaceSetMode(uint32_t first, uint32_t second);
SfAddress InterfaceSetDoneCallback(uint32_t first, SfAddress callback);
void SysPauseXA(uint32_t value);
int32_t sprintf(char *destination, const char *format, ...);
void SysStreamTextureCacheOverlay(const char *name, SfAddress callback);
void SysLoadTextureCacheOverlay(char *name, uint32_t flags);
uint32_t SysLoadOverlay(char *name, uint8_t *destination, uint32_t flags);
extern char sf2_texture_overlay_name[];
void TitleSaveScreen(uint32_t value);
int32_t EGSDeviceControllerVibrate(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
void SysStopAllSongs(void);
void SysStopSound(void);
void iSysCloseWindows(void);
extern int32_t mDemoWin;
void SysScriptEvent(const SfSystemMessageView *message);
void ScriptEvent(uint32_t first, uint32_t second);
void SysCopyMsgQueue(uint8_t *input, uint8_t *output);
extern uint8_t gInEOLState;
void EGSMiscMemcpy(void *destination, const void *source, uint32_t words);
void SysChangeLevel(int32_t level, uint32_t no_continue, uint32_t pushing);
extern const SfRectangleView sf2_change_clear_rectangle;
extern uint32_t gContinueLevel[];
extern uint8_t sf2_change_multiplayer[];
extern int16_t sf2_level_index[];
extern const SfAddress sf2_level_names[];
extern const char sf2_change_fog_format[], sf2_change_sound_format[];
extern char sf2_change_overlay_name[];
extern uint8_t sf2_change_overlay_destination[];
extern SfAddress gLevelStartHeap[], gLevelPostSoundHeap[];
int32_t EGSFileOpenFog(char *name);
void sf2_change_init_sound(char *name, uint32_t second, void *third,
                           uint32_t fourth);
void sf2_change_clear_heap(SfAddress heap);
void TextInitialize(uint32_t value);
extern const SfOffset4 sf2_text_camera_defaults;
extern uint8_t sf2_text_camera_parameter;
extern uint32_t mCurSpriteIndex, mCurStringIndex;
extern SfAddress mPersistentText;
extern SfTextStringView mStringCache[];
extern uint8_t mTextSpriteCache[];
void EGSCameraCreate(uint32_t first, const SfOffset4 *defaults, uint32_t third,
                     uint8_t *fourth, uint32_t fifth, uint32_t sixth,
                     uint32_t seventh, SfAddress *output);
uint32_t SysGetMovieStatus(void);
extern uint8_t sf2_movie_status_bytes[4];
int32_t InterfaceSetRadarWorldRadius(int32_t radius);
extern int16_t sf2_radar_scales[2];
void SysStopMovie(void);
void EGSDisplayQueueInterrupt(SfAddress callback, uint32_t first, uint32_t second);
extern uint8_t sf_shooting_excite_byte;
extern uint8_t sf_shooting_excite_clear_entry[];
void SysPostMessage(uint8_t arg0, uint8_t arg1, uint32_t arg2, uint32_t arg3,
                    uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7);
extern uint8_t sysMsgQueue[];
extern SfSystemMessageSlotView sf2_sys_messages[];
extern SfSystemDispatchView sysTable[];
extern uint8_t *gameObjectsInfo;
extern SfAddress *gGobjArray;
extern SfSystemMessageObjectDispatch gDispatchFunctions[];
extern SfTextWindowView mWindowList[];
extern SfAddress gTextCamera;
static __inline__ SfTextWindowView *sf2_text_window_for_index(uint32_t index)
{
    if (index >= 8)
        return 0;
    return &mWindowList[index];
}
void TextSetWindowJustification(uint32_t index, int32_t justification);
void TextSetWindowMini(uint32_t index, uint32_t mini);
void TextSetWindowColor(uint32_t index, uint32_t color0, uint32_t color1,
                        uint32_t color2);
uint8_t *TextSetWindowBackground(uint32_t index, uint8_t *packet);
uint32_t iTextRemoveWindow(SfTextWindowView *window);
uint32_t TextRemoveWindow(uint32_t index);
uint32_t TextRemoveWindowNow(uint32_t index);
void iTextRemoveString(SfTextStringView *string);
void iTextDeleteString(SfTextStringView *string);
int32_t EGSDisplayDeletePoly(SfAddress camera, uint8_t *packet);
int32_t TextAddWindow(int32_t x, int32_t y, int32_t width, int32_t height);
uint32_t MovementBasicInfoReset(uint32_t *movement, const SfOffset4 *initial);
uint32_t MovementBasicInfoUpdate(uint32_t *movement, const SfOffset4 *position);
uint32_t MovementBasicInfoUpdateCurrent(uint32_t *movement);
int32_t GetHighestSetState(const uint8_t *flags, int32_t count);
int32_t movementGobjIsStopMoving(uint8_t *object);
void iGameCameraScriptedCamCollapsePathToSinglePoint(uint8_t *path,
                                                      int32_t count);
void iTextAnimateStringOff(uint8_t *node);
int32_t movementGobjIsStopMovingAndRotating(uint8_t *object);
int32_t iJoystickGobjIsInRegularOrFallingRunAnimation(uint8_t *object);
void EGSMiscMemset(uint32_t *dest, uint32_t value, uint32_t size);
int32_t JoystickGobjIsStrafeKeyPressedAndInPureStrafe(uint8_t *object);
void a_prim(uint32_t *primitive, uint32_t *head);
void AddPrim(uint32_t *primitive, uint32_t *head);
int32_t EGSGeometry_GetFuzzyDistancePoint2Point(const int32_t *left,
                                                const int32_t *right,
                                                int32_t *output);
void EGSDisplayBuildPoly3F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2);
void EGSDisplayBuildLineG(uint8_t *packet, uint32_t color0, uint32_t xy0,
                          uint32_t color1, uint32_t xy1);
void EGSDisplayBuildPoly3G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t color1,
                           uint32_t color2);
void EGSDisplayBuildPoly3FT(uint8_t *packet, uint32_t color, uint32_t xy0,
                            uint32_t uv0, uint32_t xy1, uint32_t uv1,
                            uint32_t xy2, uint32_t uv2);
void EGSDisplayBuildPoly4F(uint8_t *packet, uint32_t color, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3);
void EGSDisplayBuildPoly4G(uint8_t *packet, uint32_t color0, uint32_t xy0,
                           uint32_t xy1, uint32_t xy2, uint32_t xy3,
                           uint32_t color1, uint32_t color2, uint32_t color3);
void EGSDisplayBuildPoly4FTrans(uint8_t *packet, uint32_t color, uint32_t xy0,
                                uint32_t xy1, uint32_t xy2, uint32_t xy3,
                                uint32_t blend_mode);
int32_t GTEMath_VectorNormal(const uint32_t *direction, uint32_t *output);
int32_t EGSMathFIXMul(int32_t value, int32_t factor);
int32_t EGSMathFIXDiv(int32_t numerator, int32_t denominator);
int32_t rsin(int32_t value);
int32_t rcos(int32_t value);
int32_t SquareRoot12(int32_t value);
int32_t ratan2(int32_t first, int32_t second);
uint32_t EGSMath_ValueTan(int32_t value, int32_t *output);
int32_t EGSMathArccos(int32_t value);
uint32_t EGSMath_MatrixInvert(const SfMatrixTranslation32View *input,
                             SfMatrixTranslation32View *output);
uint32_t EGSMath_VectorApplyReverseMatrix(const uint32_t *vector,
                                          const SfMatrixTranslation32View *matrix,
                                          uint32_t *output);
uint32_t EGSMath_VectorGetModulusAndNormalize(const SfOffset4 *vector,
                                             uint32_t *normal);
int32_t NPCPathDeltaToAction(uint32_t unused, const uint8_t *object,
                             const uint32_t *target, uint32_t *output);
int32_t NPCDeltaToPathPoint(const uint8_t *path, const uint8_t *object,
                            uint32_t index, uint32_t *output);
void iMovementGobjUpdateMovement(uint8_t *object, uint8_t translate,
                                  uint8_t rotate);
int32_t EGSDisplayAddMovie(uint8_t *movie);
int32_t EGSDisplayInit(void);
void EGSHAnimationInit(void);
void EGSDisplayClear(void);
void EGSDeviceRender(void);
extern uint16_t gCameraID, gHMDVertTriplets;
extern uint8_t gOtbl[];
int32_t EGSDisplayAddChar(uint8_t *display, uint8_t *object);
int32_t EGSDisplayAddSprite(uint8_t *display, uint8_t *object);
int32_t EGSDisplayAddPoly(uint8_t *display, uint8_t *object);
int32_t EGSDisplayDeleteChar(uint8_t *display, uint8_t *object);
int32_t EGSDisplayDeleteSprite(uint8_t *display, uint8_t *object);
int32_t EGSDisplayDeleteMovie(uint8_t *movie);
int32_t EGSDisplayFogOn(uint8_t *display);
void EGSDisplayPointSourceInit(uint8_t *light);
uint32_t EGSDisplayPointSourceOn(uint32_t *light);
uint32_t EGSDisplayPointSourceOff(uint32_t *light);
extern SfAddress gPointSourceList;
void EGSDisplayPointSourceParams(uint8_t *light, int16_t parameter,
                                  uint32_t value);
void EGSDisplayFlashlightParams(uint32_t *light, uint32_t x, uint32_t y,
                                 uint32_t z);
void iTextGetWindowOffsets(const uint8_t *window, uint16_t *x, uint16_t *y);
void iGameCameraScriptedCamGetMidPoint(const int16_t *left,
                                       const int16_t *right, int16_t *output);
void EGSDisplayFlashlightFrame(uint32_t *light, SfAddress frame,
                                uint8_t enabled);
SfAddress GameCameraGetPrimaryGobj(const uint8_t *camera);
void GameCameraRequestCut(uint8_t *camera);
int32_t snd_RegisterXABlockWithLoc(uint8_t *state, SfAddress block);
void snd_MuteMIDIChannel(uint8_t *state, uint32_t channel);
void snd_UnmuteMIDIChannel(uint8_t *state, uint32_t channel);
int32_t imovementGobjIsFrozen(const uint8_t *object, const uint8_t *movement);
int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output);
void MovementGobjRegisterCharacterFacing(const uint8_t *object,
                                           const SfOffset4 *direction);

extern uint32_t gCollideXZ;
extern uint16_t gCollideY;
extern uint32_t gFineCollideXZ;
extern SfAddress gInfraredModel;
extern volatile uint32_t gExeTick;
extern uint8_t gameSysTable[];
extern SfAddress sf2_game_sys_table_slot;
extern SfAddress sf2_joystick_actor_0;
extern SfAddress sf2_joystick_actor_1;
extern uint32_t gStaticChunkCurrent;
extern uint32_t gStaticChunk;
extern uint32_t gStaticChunkEnd;
extern uint32_t gEndOfMemory;
extern uint8_t sf2_static_chunk_start[];
extern SfListNode tempList[880];
extern SfAddress listCache;
extern uint16_t listCount;
extern int32_t sf2_global_excite;
extern SfAddress gBankListHead;
extern SfAddress gMIDIListHead;
extern uint32_t gTransfering;
extern uint32_t gPauseMIDIPlayback;
extern uint32_t gLockoutEventProcessing;
extern uint32_t gSEventsPaused;
extern uint8_t sf_xa_process_tick_entry[];
extern SfAddress sf_xa_tick_handler_word;
extern uint32_t sf_xa_callback_word;
extern uint32_t sf_xa_callback_argument_word;
extern uint32_t sf_xa_callback_context_word;
extern int32_t sf_xa_queue_word;
extern int8_t sf_master_volume_bytes[];
extern uint32_t sf_damage_damaged_callback_word;
extern uint32_t sf_use_object_interaction_callback_word;
extern uint32_t sf_damage_destroyed_callback_word;
extern uint8_t sf_damage_zero_byte;
extern uint8_t sf_damage_sixteen_byte;
extern uint32_t sf_level_menu_hog_header_word;
extern SfAddress sf_level_timer_target_word;
extern SfAddress sf_level_permanent_hog_word;
extern int16_t sf_level_death_land_selector;
extern uint8_t sf_level_contact_message_byte;
extern uint8_t sf_level_objective_delay_byte;
extern uint32_t sf_terrain_fog_word;
extern uint32_t sf_registered_level_word;
extern uint16_t sf_move_request_count_halfword;
extern uint16_t sf_previous_move_request_halfword;
extern uint32_t sf_fog_scrim_info_word;
extern uint8_t sf_fog_scrim_registered_byte;
void sf_level_objective_delay_call_view(uint32_t value);
extern uint8_t sf_level_contact_delayed_entry[];
void sf_level_replace_contact_message_view(uint32_t value);
void sf_level_contact_queue_view(SfAddress entry, uint32_t second,
                                uint32_t third);
extern SfAddress gTransferDoneCallback;
extern SfAddress gFogFilePtr;
extern SfAddress gFogHeader;
extern const char sf2_hog_name_sentinel;
extern SfAddress gHogHeader;
extern uint32_t gHogPos;
extern uint8_t tcOverlay;
extern SfAddress gStreamFilePointer;
extern uint8_t gIsStreamingFlag;
extern SfFileSlot gFileArray[5];
extern uint8_t sf2_files_initialized;
extern void (*gFileErrorCallback)(int32_t error);
extern uint8_t gTerrainStreamPause;
extern uint8_t cdError[];
void EGSDisplaySetCollideXZ(uint32_t collide, uint32_t fine);
void EGSDisplaySetCollideY(uint16_t collide);
void EGSDisplayPointSourceFrame(uint32_t *light, SfAddress frame);
void EGSDisplaySetScreenWashOutBrightness(uint8_t *display, uint8_t brightness);
void EGSDisplayRegisterInfraredModel(SfAddress model);
void EGSHMDSetAnimationFinishedCallback(SfAddress callback);
int32_t EGSDisplayHMDSortOffset(const uint8_t *camera, const uint8_t *display);
extern SfAddress mEGSHMDAnimationFinishedCallback;
void GameCameraSetCollision(uint8_t *camera, uint8_t collision);
uint32_t SniperModeHasZoomScope(const SfSniperOwner *owner);
void JoystickDirInputDeactivate(const uint8_t *object, uint32_t value,
                                  uint8_t state);
void iJoystickUpdateLookState(const uint8_t *object);
uint32_t MovementGobjGetPivotPointHeightAboveLowestPoint(const uint8_t *object);
void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id);
int32_t GameSysIsTime(uint32_t start, uint32_t duration);
void GameSysTableHook(void);
int32_t JoystickGobjIsInRetreat(const uint8_t *object);
int32_t JoystickGobjIsInFullRetreat(const uint8_t *object);
int32_t iJoystickGobjShouldAllowTurning(const uint8_t *object);
int32_t JoystickIsDirInputDeactivated(const uint8_t *object);
int32_t JoystickGobjIsInFastWalkBack(const uint8_t *object);
uint32_t EGSMemAvail(void);
uint32_t EGSDebugInit(uint32_t value);
extern SfDebugFlagView sf2_debug_flags;
uint32_t EGSDeviceCounterInitSystemClock(void);
extern uint32_t sf2_clock_counter_word;
extern SfAddress gCounterCallbackList;
extern uint8_t gIsCounterCallbackCodeInProgress;
extern uint8_t sf2_clock_callback_entry[];
SfAddress VSyncCallback(SfAddress callback);
SfAddress FindFreeCallback(void);
extern uint8_t sf2_callbacks_initialized;
extern uint32_t gCallbackArray[][4];
uint32_t EGSDeviceCounterSetPeriodicCallback(SfAddress callback, uint32_t value,
                                           SfAddress *output);
uint32_t EGSDeviceGraphicsGetDrawingEnvironment(SfAddress *output);
extern uint8_t GsDRAWENV[];
int32_t EGSDeviceGraphicsReInit(int32_t width, int32_t height, uint32_t mode);
extern SfGraphicsDimensionsView sf2_graphics_dimensions;
extern uint32_t sf2_graphics_color_mode;
int32_t EGSDeviceGraphicsSetColorMode(uint32_t mode);
uint32_t EGSDeviceGraphicsGetColorMode(uint32_t *output);
int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height);
uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width, uint16_t *height);
uint32_t EGSDeviceCdInit(void);
void SYSRelocInit(void);
void GsInitCoordinate2(uint32_t parent, uint32_t output_word);
extern SfGsMatrixWords32 GsIDMATRIX;
void EGSMemInit(SfAddress end);
void EGSMemRegisterVariableOverlayEnd(SfAddress end);
SfAddress EGSMemMalloc(int32_t size);
void EGSMemFree(SfAddress address);
void EGSMemSetHeap(SfAddress address);
SfAddress EGSMemGetHeap(void);
void *memset(void *destination, int32_t value, uint32_t count);
void UnpauseTerrainStream(void);
void snd_SetGlobalExcite(int32_t value);
int32_t snd_GetGlobalExcite(void);
void snd_InitLoader(void);
uint32_t snd_IsCurrentTransferComplete(void);
SfAddress snd_FindMIDIBlock(uint32_t id);
void snd_InitVoiceAllocator(void);
void snd_PauseAllMIDIStreams(void);
void snd_UnpauseAllMIDIStreams(void);
void snd_UnlockEventProcessing(void);
void snd_PauseAllSoundEvents(void);
void snd_UnpauseAllSoundEvents(void);
void snd_XAFunctionsNeeded(void);
void snd_SetXACallbackFunction(uint32_t callback, uint32_t argument, uint32_t context);
SfAddress snd_GetVoiceStatusPtr(uint32_t voice);
uint32_t snd_GetTick(void);
uint32_t snd_GetXAPos(void);
int32_t snd_PlayingXA(void);
int32_t SysSoundIsXAPlaying(void);
int32_t SysSoundIsXAQueued(void);
void sf_unprepare_xa_call_view(void);
int32_t SysSoundGetMasterVolume(uint32_t index);
int32_t SysSoundGetStereoFlag(void);
int32_t NPCDebugGetNoDamageFlag(void);
uint32_t LOSOverrideGetValue(void);
uint32_t CheckCallback(void);
void GameCameraSetScrimFlag(void *camera, uint8_t flag);
void GameCameraSetScrimFR(void *camera, uint32_t fr);
uint32_t NPCGetGeneratorNumRemaining(uint32_t index);
void NPCSetGeneratorMaxActive(uint32_t index, uint32_t limit);
void NPCSetGeneratorForceFlag(uint32_t index, uint32_t flag);
void iCollisionGobjGetLowCeilingBox(void *gobj, void **out);
void ResetProbTimers(void *state);
uint8_t *CdLastPos(void);
uint8_t *SpriteFootFxTextureGet(int index);
void NPCDisableGenerator(uint32_t index);
int32_t SysXAGetQuipID(void);
void SysFlushXA(void);
void sf_auto_reverb_call_view(int32_t first, int32_t second, uint32_t third);
void SysSoundSetReverbDepth(uint32_t depth, uint32_t value);
void SysSoundSetShootingExciteLevel(void);
uint32_t DamageSetDamagedCallback(uint32_t callback_word);
uint32_t UseSetLevSpecObjCallback(uint32_t callback_word);
uint32_t DamageSetDestroyedCallback(uint32_t callback_word);
void DamageInit(void);
void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death);
void sf_level_restart_first_call_view(void);
void sf_level_restart_second_call_view(void);
void sf_level_restart_fourth_call_view(uint32_t value);
void LevelDoRestart(void);
uint32_t LevelGetModel(uint32_t value, uint32_t *output);
int32_t LevelGetDeathLandDistance(void);
void LevelRemoveContactMeiXingMsgForRadio(void);
void iLevelAddingObjectiveMsgDelayedByXA(void);
void GameSysFrameInit(void);
void EGSDisplaySetTerrainFog(uint32_t first, uint32_t second);
void EGSDisplayRegisterLevel(uint32_t value);
void SYSGameInit(void);
void EGSDisplayRegisterFogScrim(uint32_t value);
void EGSDisplayTextOverMovies(uint8_t *display, uint8_t enabled);
void EGSDisplayFlushCamera(uint8_t *display);
uint32_t sf_level_model_lookup_call_view(SfAddress header, uint32_t value,
                                       uint32_t *output);
uint32_t LevelGetMenuHogHeader(void);
void SysSetMusicExciteLevel(uint8_t value);
void SysUpdateMusicExciteLevel(int32_t target);
void EGSDisplayNoSort(void);
int EGSGeometry_ReverseTransformPoint(void *point);
int EGSGeometry_ReverseTransformVector(void *source, void *dest);
void GameCameraDisplay(void *camera, unsigned int flags);
int32_t iSniperGetHighestSetMode(const uint8_t *state);
void SF2Mission_GarageSetFlagIfZero(const uint8_t *input);
void DarkmuseInit(void);
void Gulag2Init(void);
void Labs2Init(void);
void SlumsInit(void);
void iAirbaseLevSpecObjCallback(int16_t index);
void iChinbossFinishInit(uint8_t *object, int32_t event);
void iMoscowDamageDestroyedCallback(int16_t index);
void Arena1Init(void);
void SF2Mission_Train2ActorHook(uint8_t *object);
void AirbaseInit(void);
void ChinbossInit(void);
void MoscowInit(void);
void SpriteCreateFootFx(SfAddress arg);
void iTrain2DamageDestroyedCallback(int16_t index);
void Train2Init(void);
void Moscow3Init(void);
void GarageInit(void);
void InterfaceHealthMeterTexture(uint8_t *texture);
void iReinitMpInfo(void);
void iLevelSoundStartAmbients(void);
void SpriteCreateMap(uint8_t *tim, int32_t index);
void iLevelTextureAnimationInit(void);
void iFinishElevatorSwitchInit(uint8_t *object);
void SetupMultiplayer(void);
void Title_iCreateMultiString(int32_t count, char *buffer, char **locations, ...);
void iInitializeNamer(void);
int32_t iVerifyFileBuffers(void);
void iTitlePopMode(void);
void iSetupMpOptions(void);
void iFinishDoorInit(uint8_t *object);
int32_t CollisionDetectorCreate(SfAddress *detector, int32_t first, int32_t second, uint8_t *buffer);
void iSndLoadToSoundRam(int32_t slot, char *name, int32_t unused, SfHog *hog);
void SysInitMenuSoundBank(void);
void iFinishWeaponCrateInit(uint8_t *object, int32_t kind);
void FixupTerrain(void);
void DOORObjInit(uint8_t *gobj, int32_t kind);
void OBJ_GEN_Dispatch(uint8_t *message);
/* Mission overlay views (ovl-b): authored type/field names, observed layouts only. */
typedef struct SF2MissionEntry76 {
    uint32_t unknown_00[10];
    uint8_t unknown_28[2];
    uint8_t kind;
    uint8_t unknown_2b[31];
    int16_t group;
} SF2MissionEntry76;

typedef struct SF2PlayerInfoView {
    uint8_t unknown_00[0xd8];
    SfAddress countdown_d8;
} SF2PlayerInfoView;

typedef struct SF2MissionNode {
    uint8_t unknown_00[12];
    SfMatrixTranslation32View *frame;
} SF2MissionNode;

typedef struct SF2MissionHealth {
    uint8_t unknown_00[6];
    int16_t maximum;
    int16_t current;
} SF2MissionHealth;

typedef struct SF2MissionBody {
    uint8_t unknown_00[0x2e];
    int16_t value_2e;
    uint8_t unknown_30[7];
    uint8_t value_37;
} SF2MissionBody;

typedef struct SF2MissionInfo {
    uint32_t flags;
    uint8_t unknown_04[4];
    SF2MissionBody *body;
    uint8_t unknown_0c[6];
    uint8_t record;
} SF2MissionInfo;

typedef struct SF2MissionRecord12 {
    uint8_t unknown_00[6];
    uint16_t flags;
    uint8_t unknown_08[4];
} SF2MissionRecord12;

typedef struct SF2MissionActor {
    uint8_t flags;
    uint8_t unknown_01;
    int16_t id;
    uint8_t unknown_04[4];
    SF2MissionNode *node;
    uint8_t *state;
    uint8_t unknown_10[8];
    SF2MissionHealth *health;
    SF2MissionInfo *info;
    uint8_t unknown_20[6];
    uint8_t kind;
    uint8_t flags_27;
} SF2MissionActor;

void GulagInit(void);
void Moscow2Init(void);
void iBridgeDamageDestroyedCallback(int16_t index);
void iDiscoDamageDestroyedCallback(int16_t index, int16_t target);
void wreckBossAction(SF2MissionActor *actor);
void iTrainDamageDestroyedCallback(int16_t index);
void iColoTimerEndCallback(void);
void npcSetupHooks(uint32_t index, SfAddress first, SfAddress second, SfAddress third);
void npcCrouchRelease(const uint8_t *input);
void sf3_npc_crouch_request_action(int32_t index, uint32_t action);
extern uint32_t sf3_sound_excite_constant_word;
void SysSoundSetExciteConstant(uint32_t value);
void iSndExciteShootCB(void);
extern uint32_t sf3_friendly_word;
void FriendlyInit(void);
extern SfAddress mNPCDeactivateCallback;
SfAddress NPCSetDeactivateCallback(SfAddress callback);
extern uint8_t sf3_enemy_npc_iteration_cursor;
int32_t npcReturnNextEnemyNPCID(SfAddress object);
int32_t npcReturnFirstEnemyNPCID(SfAddress object);
extern uint8_t sf3_player_no_fall_flag;
void PlayerClearNoFallFlag(void);
extern uint32_t ssThis;
int32_t ssTHISIsEqual(uint32_t identity);
void ssGobjSetActivationDist(uint32_t index, uint32_t distance);
void SysXASetFrameCB(uint32_t argument);
void ssSndSetReverb(uint32_t depth, uint32_t value);
extern uint32_t ssData;
int32_t ssDATAIsEqual(uint32_t identity);
void SHReq(int32_t object_id, uint32_t active);
void GSActivateGameObject(const uint8_t *object);
void GSDeactivateGameObject(const uint8_t *object);
uint8_t *iGetString(uint32_t ticket);
uint32_t TextSetStringSpeed(uint32_t ticket, uint32_t speed);
int32_t GetFuzzyDistancePoint2Point(const int32_t *left, const int32_t *right);
int32_t GameSysFuzzyDistPt2Pt(const int32_t *left, const int32_t *right);


/* Inline helpers recovered from inlined code (names authored). */
/* Tagged bit-array test: low two pointer bits select a byte bias (authored name). */
static inline uint32_t iBitArrayTest(int32_t index, uint32_t bits)
{
    uint32_t tag = bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag * 8;
        bits &= ~3u;
    }
    word = index >> 5;
    mask = 1u << (index & 0x1f);
    return (((uint32_t *)(uintptr_t)bits)[word] & mask) != 0;
}

/* BonesMod* gate: the gobj is player 1 or 2, or its state bits have bit 30 set (authored helper name).
 * The uint8_t return reproduces retail's copy of the result into v0 before the test (SF3 main-b). */
static inline uint8_t iBonesModApplies(uint8_t *gobj)
{
    extern SfAddress bones_mod_players[] __asm__("gPlayerInfo");
    uint32_t result = 0;
    if (gobj == (uint8_t *)(uintptr_t)bones_mod_players[0] || gobj == (uint8_t *)(uintptr_t)bones_mod_players[0x157]
        || iBitArrayTest(30, *(uint32_t *)(gobj + 0x10)))
        result = 1;
    return result;
}
/* Objective completion test (authored helper name). */
static inline uint32_t iObjectiveIsIncomplete(uint8_t *state, uint32_t mask)
{
    return (*(uint32_t *)(state + 4) & mask) == 0;
}

/* Generic byte/halfword/word swap used by several engine routines (authored helper name). */
static inline void sf_swap(void *a, void *b, uint32_t size)
{
    uint8_t *pa = (uint8_t *)a;
    uint8_t *pb = (uint8_t *)b;
    uint32_t bits = (uint32_t)(uintptr_t)pa | (uint32_t)(uintptr_t)pb | size;
    uint32_t step;
    uint32_t n;

    if (bits & 1) {
        step = 1;
    } else if (bits & 2) {
        step = 2;
    } else {
        step = 4;
    }
    for (n = size / step; n-- != 0;) {
        switch (step) {
        case 1: {
            uint8_t t = *pa;
            *pa = *pb;
            *pb = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)pa;
            *(uint16_t *)pa = *(uint16_t *)pb;
            *(uint16_t *)pb = t;
            break;
        }
        case 4: {
            uint32_t t = *(uint32_t *)pa;
            *(uint32_t *)pa = *(uint32_t *)pb;
            *(uint32_t *)pb = t;
            break;
        }
        }
        pa += step;
        pb += step;
    }
}

/* Camera movement-channel views (shared layout with the SF3 reconstruction).
 * Field names describe observed offsets; function names from SYPHON.MAP. */
typedef struct SfCameraMoveChannel {
    uint8_t active;
    uint8_t unknown_01[3];
    uint32_t word_04;
    uint8_t unknown_08[4];
    SfOffset4 value_0c;
    SfOffset4 state_1c;
    SfOffset4 state_2c;
    uint8_t unknown_3c[0x50];
    SfOffset4 value_8c, value_9c, value_ac, auxiliary_bc, auxiliary_cc;
    SfOffset4 value_dc, value_ec, value_fc;
    SfOffset4 auxiliary_10c, auxiliary_11c, auxiliary_12c;
    uint8_t unknown_13c[8];
} SfCameraMoveChannel;
typedef struct SfCameraMoveScratch {
    uint32_t unknown_00, unknown_04;
    SfOffset4 packet_08;
    SfAddress source_18;
    SfOffset4 components_1c;
    uint8_t enabled_2c;
    uint8_t unknown_2d[3];
} SfCameraMoveScratch;
typedef struct SfPositionState {
    SfOffset4 value_00;
    SfOffset4 velocity_10;
    SfOffset4 acceleration_20;
} SfPositionState;

#include "sf/psx_inline.h"

/* Button-name lookup inlined into StringContactMeiXingMsg (authored helper name, from SF3 main-b):
 * the inline parameter copy is what puts 'li a1,1' before 'i = 0'. */
static inline char *iStringGetButtonForAction(int32_t action)
{
    extern char *string_button_names[] __asm__("gButtonStrings");
    extern int32_t string_joy_map[] __asm__("gJoyMap");
    uint32_t i;
    for (i = 0; i < 9; i++) {
        if (string_joy_map[i] == action)
            return string_button_names[i];
    }
    return 0;
}
/* Generic element swap inlined into iCollisionRemoveFaceFromListAndDecrementIndex (authored helper name, from
 * SF3 main-b; signed unit and 4/2/1 case order differ from sf_swap). */
static inline void iCollisionSwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}

/* XZ line pair used by iEdgeINT_IsIntersectXZLine2Line(+Segment): point at +0, direction at +0x10.
   Authored names (SF3 main-b); the addressable num/den/t locals filled by these helpers reproduce
   retail's stack reloads. */
typedef struct SfEdgeLine {
    int32_t x, y, z, pad;
    int32_t dx, dy, dz, pad2;
} SfEdgeLine;

static inline void iEdgeXZCross(SfEdgeLine *a, SfEdgeLine *b, int32_t *num, int32_t *den)
{
    int32_t ndx = -a->dx;
    int32_t ndz = -a->dz;
    int32_t p1 = ndx * b->dz;
    int32_t p2 = ndz * b->dx;
    int32_t p3 = (a->z - b->z) * ndx;
    int32_t p4 = (a->x - b->x) * ndz;

    *den = p1 - p2;
    *num = p3 - p4;
}

static inline void iEdgeXZFraction(int32_t *t, int32_t num, int32_t den)
{
    *t = EGSMathFIXDiv(num, den);
}

/* Types/helpers for iFriendlyGobjHandleEdges (i_friendly_gobj_handle_edges.c; authored names). */
typedef struct SfHeEdges {
    int32_t mode_any;
    int32_t mode_a;
    int32_t mode_b;
    uint8_t pad_0c[24];
    uint8_t *faces;
} SfHeEdges;

typedef struct SfHeEdge {
    uint8_t pad_00[68];
    uint32_t flags;
} SfHeEdge;

typedef struct SfHeState {
    uint8_t pad_000[340];
    uint32_t edge_modes;
} SfHeState;

typedef struct SfHeGobj {
    uint8_t pad_00[12];
    SfHeState *state;
    uint8_t *bits;
} SfHeGobj;

static inline uint8_t iEdgeBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

/* Types/helpers for iFriendlyGobjPutUpFakeEdgePolys (i_friendly_gobj_put_up_fake_edge_polys.c; authored names). */
typedef struct SfFpVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} SfFpVec;

typedef struct SfFpFace {
    int32_t count;
    SfFpVec v[4];
    SfFpVec normal;
} SfFpFace;

typedef struct SfFpEdge {
    SfFpVec p0;
    SfFpVec p1;
    uint8_t pad_20[16];
    SfFpVec normal;
    uint8_t pad_40[40];
    int32_t id_68;
} SfFpEdge;

typedef struct SfFpEdgeList {
    uint8_t pad_00[72];
    int32_t count;
    SfFpEdge *edges[1];
} SfFpEdgeList;

/* Types/helpers for iEdgeCheckYRange (edge_check_y_range.c; authored names). */
typedef struct SfYrVec4 {
    int32_t x, y, z, pad;
} SfYrVec4;

typedef struct SfYrLine {
    SfYrVec4 point;
    SfYrVec4 dir;
} SfYrLine;

typedef struct SfYrRange {
    uint8_t opaque_00[0x0c];
    int32_t low_0c;
    int32_t high_10;
    uint8_t opaque_14[0x14];
    uint32_t flags_28;
} SfYrRange;

/* Types/helpers for iFriendlyGobjHandleEdges0 (friendly_gobj_handle_edges0.c; authored names). */
typedef struct SfEdgeList {
    uint8_t opaque_00[0x48];
    int32_t count_48;
    uint8_t *edges_4c[1];
} SfEdgeList;

static inline void iFriendlySwap(void *first, void *second, uint32_t size)
{
    uint8_t *a = first;
    uint8_t *b = second;
    uint32_t align = (uint32_t)a | (uint32_t)b | size;
    int32_t unit;
    uint32_t count;

    if (align & 1)
        unit = 1;
    else if (align & 2)
        unit = 2;
    else
        unit = 4;
    count = size / unit;
    while (count--) {
        switch (unit) {
        case 4: {
            uint32_t t = *(uint32_t *)a;
            *(uint32_t *)a = *(uint32_t *)b;
            *(uint32_t *)b = t;
            break;
        }
        case 2: {
            uint16_t t = *(uint16_t *)a;
            *(uint16_t *)a = *(uint16_t *)b;
            *(uint16_t *)b = t;
            break;
        }
        case 1: {
            uint8_t t = *a;
            *a = *b;
            *b = t;
            break;
        }
        }
        a += unit;
        b += unit;
    }
}

/* Types/helpers for CollisionGobjRegisterShake (collision_gobj_register_shake.c; authored names). */
typedef struct SfShakeVector {
    int32_t vx, vy, vz, pad;
} SfShakeVector;

/* Types/helpers for iPlasmaHotspot (plasma_hotspot.c; authored names). */
typedef struct SfPlasma {
    uint32_t type : 8;
    uint32_t flag : 1;
    uint32_t mode : 7;
    uint32_t width : 8;
    uint32_t height : 8;
    uint8_t x_4;
    uint8_t y_5;
    uint8_t range_x_6;
    uint8_t range_y_7;
    int32_t speed;
    uint8_t data[1];
} SfPlasma;

/* Types/helpers for iCollisionCopy_tEGSAnimFace_To_tEGSFace (collision_copy_anim_face.c; authored names). */
typedef struct SfAnimFace {
    uint8_t pad_00[8];
    int16_t *normal_08;
    uint8_t pad_0c[8];
    int32_t count_14;
    int16_t *vertex_18[4];
} SfAnimFace;

typedef struct SfFaceVertex { int32_t x, y, z, pad; } SfFaceVertex;

typedef struct SfFace {
    int32_t count_00;
    SfFaceVertex vertex_04[4];
    int32_t normal_44[3];
    int32_t pad_50;
    uint8_t valid_54;
} SfFace;

/* Types/helpers for iGameSysGobjForceFemaleSkeletonHackStep1 (game_sys_force_female_skeleton.c; authored names). */
typedef struct SfBoneFrame {
    uint8_t pad_00[0x14];
    int32_t x_14;
    int32_t y_18;
    uint8_t pad_1c[0x10];
    uint8_t dirty_2c;
} SfBoneFrame;

typedef struct SfBone {
    uint8_t pad_00[0x20];
    SfBoneFrame *frame_20;
} SfBone;

/* Types/helpers for CollisionGetBox / CollisionHumanSphere2Cylinder (collision_get_box.c; authored names). */
typedef struct SfCollisionBox {
    int32_t min[4];
    int32_t max[4];
} SfCollisionBox;

static inline int32_t iCollisionMax(int32_t a, int32_t b)
{
    if (a < b)
        a = b;
    return a;
}

/* Point-in-grown-box test inlined into CollisionHumanSphere2Box (writes the flag through a pointer; authored name). */
static inline void iCollisionIsPointInBox(int32_t *point, SfCollisionBox *box, int32_t grow, uint8_t *inside)
{
    if (point[0] >= box->min[0] - grow && box->max[0] + grow >= point[0]
        && point[1] >= box->min[1] - grow && box->max[1] + grow >= point[1]
        && point[2] >= box->min[2] - grow && box->max[2] + grow >= point[2]) {
        *inside = 1;
    } else {
        *inside = 0;
    }
}
/* Types/helpers for iFriendlyGobjEdgeProcess (i_friendly_gobj_edge_process.c; authored names). */
typedef struct SfFeVec {
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t w;
} SfFeVec;

typedef struct SfFeBone {
    uint8_t pad_00[20];
    int32_t x;
    int32_t y;
    int32_t z;
} SfFeBone;

typedef struct SfFeHandler {
    uint8_t done;
    uint8_t pad_01[3];
    int32_t count;
    uint8_t pad_08[288];
} SfFeHandler;

typedef struct SfFeWork {
    uint8_t pad_0000[68];
    SfFeHandler handler[5];
    uint8_t last_done;
    uint8_t pad_060d[3];
    int32_t last_count;
    uint8_t pad_0614[220];
    uint8_t processed;
    uint8_t pad_06f1[3];
    SfFeVec pos;
    uint8_t pad_0704[16];
    int32_t vel[3];
    uint8_t pad_0720[4];
    SfFeVec ref;
    int32_t bone0[3];
    int32_t pad_0740;
    int32_t bone1[3];
    int32_t pad_0750;
    uint8_t *ptr_0754;
    uint8_t edges[3480];
    int32_t edge_count;
} SfFeWork;

typedef struct SfFeMotion {
    uint8_t pad_00[96];
    int32_t a[3];
    int32_t pad_6c;
    int32_t b[3];
} SfFeMotion;

typedef struct SfFeSkeleton {
    uint8_t pad_00[8];
    SfFeBone *bone8;
    uint8_t pad_0c[20];
    SfFeBone *bone32;
} SfFeSkeleton;

typedef struct SfFeInfo {
    uint8_t pad_00[24];
    SfFeSkeleton *skeleton;
} SfFeInfo;

typedef struct SfFeGobj {
    uint8_t pad_00[8];
    SfFeInfo *info;
    SfFeVec *pos;
    uint8_t pad_10[16];
    uint8_t *player;
} SfFeGobj;

/* Types/helpers for FriendlyGobjEdgeProcess (friendly_gobj_edge_process.c; authored names). */
typedef struct SfFepVec {
    int32_t v[4];
} SfFepVec;

typedef struct SfFepEdge {
    SfFepVec p0;
    uint8_t pad_10[16];
    SfFepVec p1;
    SfFepVec p2;
    uint8_t pad_40[8];
    SfFepVec a;
    int32_t b[3];
    uint8_t pad_64[4];
    int32_t kind_68;
} SfFepEdge;

typedef struct SfFepGrabData {
    SfFepVec p0;
    SfFepVec p1;
    SfFepVec p2;
    SfFepVec a;
    int32_t d[3];
    int32_t pad_e4;
    int32_t kind_e8;
} SfFepGrabData;

typedef struct SfFepGrab {
    uint8_t pad_000[152];
    SfFepGrabData data;
} SfFepGrab;

typedef struct SfFepState {
    uint8_t pad_000[340];
    uint32_t edge_modes;
    uint8_t *grab;
} SfFepState;

/* Types/helpers for ssModelOp (script_model_op.c; authored names). */
typedef struct SfMoModel {
    uint8_t pad_00[40];
    uint32_t flags_28;
} SfMoModel;

typedef struct SfMoInfo {
    int32_t active_00;
    int32_t pad_04;
    uint8_t flags_08;
    uint8_t pad_09[7];
    SfMoModel *model_10;
} SfMoInfo;

typedef struct SfMoGobj {
    int16_t pad_00;
    int16_t id_02;
    int32_t pad_04;
    SfMoInfo *info_08;
    uint8_t pad_0c[27];
    uint8_t flags_27;
} SfMoGobj;

typedef struct SfMoObjInfo {
    int32_t model_00;
    uint8_t pad_04[72];
} SfMoObjInfo;

typedef struct SfMoModelInfo {
    int32_t pad_00;
    char *name_04;
    uint8_t pad_08[12];
} SfMoModelInfo;

/* Script variable store view and the inlined random-set helper of ssVarSetRandom (authored names,
   as in SF3 main-b; the retail code is consistent with an inline). */
typedef struct SfScriptVarView {
    uint8_t pad_00[12];
    uint16_t *vars_0c;
    int16_t *timers_10;
} SfScriptVarView;

static inline void iSsVarSetRandom(uint16_t var, uint32_t range)
{
    extern SfScriptVarView *iSsLevelScriptView __asm__("ssLevelScript");
    extern SfScriptVarView *iSsCurrentScriptView __asm__("ssCurrentScript");
    int rand(void);
    SfScriptVarView *script;

    if (var & 0x8000) {
        script = iSsLevelScriptView;
    } else {
        script = iSsCurrentScriptView;
    }
    script->vars_0c[(uint8_t)var] = (uint32_t)rand() % range;
}

/* Types/helpers for iCollisionTallyUpPositionAdjustments (collision_tally_position_adjustments.c; authored names). */
typedef struct SfTallyVector { int32_t x, y, z, pad; } SfTallyVector;

/* Types for LosTransformFaceToWorld (los_transform_face_to_world.c; authored names). */
typedef struct SfLosMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfLosMatrix;
typedef struct SfLosVector { int32_t vx, vy, vz, pad; } SfLosVector;
typedef struct SfLosAnimFace {
    uint8_t pad_00[0x18];
    int16_t *vertex_18[3];
} SfLosAnimFace;

/* Types/helpers for LOSGeometry_GetIntersectLine2AnimFacePlane (los_geometry_intersect_line2animfaceplane.c; authored names). */
typedef struct SfLgSVec { int16_t x, y, z, pad; } SfLgSVec;

typedef struct SfLgVec { int32_t x, y, z, pad; } SfLgVec;

typedef struct SfLgAnimFace {
    uint8_t pad_00[8];
    SfLgSVec *normal;
    uint8_t pad_0c[8];
    int32_t count;
    SfLgSVec *verts[4];
} SfLgAnimFace;

typedef struct SfLgLine {
    SfLgVec pos;
    SfLgVec dir;
} SfLgLine;

typedef struct SfLgPoly {
    int32_t count;
    SfLgVec pts[4];
    SfLgVec normal;
} SfLgPoly;

/* Types/helpers for ActivateSector (activate_sector.c; authored names). */
typedef struct SfAsTerr {
    uint8_t *sector;
    SfAddress parts[14];
    uint8_t pad_3c[0x0];
    uint8_t mode_3c;
    uint8_t pad_3d[3];
} SfAsTerr;

typedef struct SfAsCounts { int16_t c[4]; } SfAsCounts;

typedef struct SfAsMap { int32_t w0; uint8_t loc[4]; uint8_t pad_08[8]; } SfAsMap;

/* Types/helpers for iDamageTerrain (damage_terrain_internal.c; authored names). */
typedef struct SfDamageTerrainPacket {
    int32_t x_00;
    int32_t z_04;
    int16_t y_08;
    int16_t dir_0a[3];
    int16_t gobj_10;
    int16_t pad_12;
    int16_t index_14;
    int16_t pad_16;
    int32_t effect_18;
    uint32_t delay_1c : 8;
    uint32_t next_1d : 8;
    uint32_t pending : 1;
    uint32_t rest : 15;
} SfDamageTerrainPacket;

/* Types/helpers for iFaceListNegateY (face_list_negate_y.c; authored names). */
typedef struct SfNegFace {
    int16_t x;
    int16_t y;
    int16_t z;
    uint16_t flags;
} SfNegFace;

typedef struct SfNegNode {
    uint32_t pad_00;
    struct SfNegNode *next;
    uint32_t pad_08[2];
    SfNegFace *origin;
    uint32_t pad_14[2];
    int32_t count;
    SfNegFace *faces[1];
} SfNegNode;

/* Types/helpers for iPickupObjectTakenMsg (pickup_object_taken_msg.c; authored names). */
typedef struct SfTakenMsgList {
    int32_t string_00[35];
    uint8_t checksum_8c[35];
} SfTakenMsgList;

/* Types/helpers for CollisionGobjSetModeEdgeGrab (collision_gobj_set_mode_edge_grab.c; authored names). */
typedef struct SfGrabEdge {
    uint8_t type_00;
    uint8_t opaque_01[0x17];
    SfAddress callback_18;
    struct SfGrabEdge *data_1c;
    uint8_t opaque_20[0x5c];
    uint32_t flags_7c;
} SfGrabEdge;

typedef struct SfGrabMode {
    uint8_t opaque_00[0x18];
    SfGrabEdge edges[2];
    SfGrabEdge *current_118;
} SfGrabMode;

typedef struct SfEdgeVector {
    int32_t vx, vy, vz, pad;
} SfEdgeVector;

/* Types/helpers for SysStopSound (sound_stop_sound.c; authored names). */
typedef struct SfLoopSongView {
    int32_t bank_00;
    int32_t sound_04;
    int32_t word_08;
    int32_t word_0c[3];
    int32_t word_18;
} SfLoopSongView;

/* Types/helpers for DeactivateCurrentTerrain (deactivate_current_terrain.c; authored names). */
typedef struct SfActivationList {
    int32_t count_00;
    uint8_t **objects_04;
} SfActivationList;

/* Types/helpers for PickupObjectIsNotMaxed (pickup_object_is_not_maxed.c; authored names). */
typedef struct SfWeaponPickupView {
    uint8_t ammo_00;
    uint8_t pad_01[2];
    uint8_t clips_03;
    uint8_t pad_04[12];
    uint8_t message_10;
    uint8_t pad_11[19];
} SfWeaponPickupView;

/* Types/helpers for CollisionGobjUpdate (collision_gobj_update.c; authored names). */
typedef struct SfCollisionMode {
    uint8_t mode_00;
    uint8_t opaque_01[3];
    uint32_t flags_04;
    int32_t push_08[3];
    uint8_t opaque_14[0x108];
    uint8_t enable_11c[3];
} SfCollisionMode;

/* Types/helpers for RegisterScenery (register_scenery.c; authored names). */
typedef struct SfSceneryObjectInfo {
    uint8_t pad_00[40];
    int16_t kind_28;
    uint8_t pad_2a[34];
} SfSceneryObjectInfo;

typedef struct SfSceneryGobjId { int16_t pad_00; int16_t id_02; } SfSceneryGobjId;

/* Bit-array helpers inlined into SaveEOL (save_eol.c; port of SF3's iBitArrayTest/iBitArrayGet; authored names). */
static inline int32_t iSaveBitArrayTest(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return (bits[word] & mask) != 0;
}

static inline uint32_t iSaveBitArrayGet(uint32_t *bits, int32_t index)
{
    uint32_t tag = (uint32_t)bits & 3;
    int32_t word;
    uint32_t mask;

    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uint32_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    return bits[word] & mask;
}

/* Types/helpers for iCollisionGobjUpdateDetectorsInfo (collision_gobj_update_detectors_info.c; authored names). */
typedef struct SfDetVec { int32_t x, y, z, pad; } SfDetVec;

/* Types/helpers for iCollisionGobjUpdateStiffDetectorInfo (collision_gobj_update_stiff_detector_info.c; authored names). */
typedef struct SfStiffVec { int32_t x, y, z, pad; } SfStiffVec;

/* Types/helpers for GTELOSFinish (gte_los_finish.c; authored names). */
typedef struct SfLosWindow {
    uint8_t *poly_00;
    uint32_t *verts_04;
    uint8_t *gobj_08;
    int32_t data_0c;
} SfLosWindow;

typedef struct SfLosFaceBuf {
    uint8_t pad_00[0x14];
    int32_t count_14;
    uint32_t *vertex_18[4];
    uint8_t pad_28[0x28 - 0x28];
} SfLosFaceBuf;

typedef struct SfLosHitRec {
    uint8_t pad_00[8];
    int32_t data_08;
    int32_t type_0c;
    int32_t normal_10[4];
    int32_t point_20[4];
    uint8_t pad_30[0x18];
    uint8_t *gobj_48;
    uint8_t *poly_4c;
} SfLosHitRec;

/* Types/helpers for UseLockedStringMsg (use_locked_string_msg.c; authored names). */
typedef struct SfLockedStringHud {
    uint8_t pad_000[0xB0];
    uint32_t handle_0b0;
    uint8_t checksum_0b4;
} SfLockedStringHud;

typedef struct SfPlayerInfoLocked {
    uint8_t *gobj_000;
    uint8_t pad_004[0xD4];
    char *iface_0d8;
    uint8_t pad_0dc[0x470 - 0xDC];
    SfLockedStringHud hud_470;
    uint8_t pad_525[0x55C - 0x470 - sizeof(SfLockedStringHud)];
} SfPlayerInfoLocked;

typedef struct SfLockedObjectInfo {
    uint8_t pad_00[74];
    int16_t locked_4a;
} SfLockedObjectInfo;

/* Types/helpers for EdgeGobjInit (edge_gobj_init.c; authored names). */
typedef struct SfEdgeDetectionInfo {
    int32_t words[1341];
} SfEdgeDetectionInfo;

/* Types/helpers for iSndRegisterXA (sound_register_xa.c; authored names). */
typedef union SfXaName {
    char s[12];
    int32_t align;
} SfXaName;

/* Types/helpers for SwapStart (swap_start.c; authored names). */
typedef struct SfSwapState {
    uint8_t disc : 1;
    uint8_t busy : 1;
    uint8_t started : 1;
    uint8_t opened : 1;
} SfSwapState;

/* Types/helpers for TerrainStreamCallback (terrain_stream_callback.c; authored names). */
typedef struct SfTerrSectorEntry {
    uint8_t *model_00;
    uint32_t *blocks_04[4];
    uint8_t pad_14[44];
} SfTerrSectorEntry;

/* iFriendlyGobjGetEdge0 helper (inlined in retail; SF3 main-b name, authored). */
static inline uint8_t iFriendlyEdgeListHasRoom(uint8_t *friendly)
{
    if (*(int32_t *)(friendly + 0x48) < 25) return 1;
    return 0;
}

/* ShadowCalculateProjectionMatrix (shadow_calculate_projection_matrix.c): types, rdata constants (names guessed) and
 * the axis projection helper that the original inlined twice (SF3 main-b port). */
typedef struct SfSpVec { int32_t x, y, z, pad; } SfSpVec;
typedef struct SfSpPlane { SfSpVec point; SfSpVec normal; } SfSpPlane;
typedef struct SfSpMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfSpMatrix;
/* unprototyped: the definition (sf2_egsgeometry_int_point_project_on_plane_along_y.c) takes void pointers */
extern uint8_t EGSGeometryINT_PointProjectOnPlaneAlongY();
extern const SfSpPlane mShadowZeroPlane;
extern const SfSpVec mShadowAxisY;
extern const SfSpVec mShadowAxisX;
extern const SfSpVec mShadowAxisZ;
extern const SfSpVec mShadowZero;

static inline uint8_t iShadowProjectAxis(SfSpVec *axis, SfSpVec *normal)
{
    SfSpPlane plane;
    int32_t y;
    uint8_t ok;

    axis->x /= 32;
    axis->y /= 32;
    axis->z /= 32;
    plane = mShadowZeroPlane;
    plane.normal = *normal;
    ok = EGSGeometryINT_PointProjectOnPlaneAlongY(axis, &plane, &y);
    axis->x = axis->x;
    axis->y = y;
    axis->z = axis->z;
    axis->x <<= 5;
    axis->y <<= 5;
    axis->z <<= 5;
    return ok;
}

#endif
