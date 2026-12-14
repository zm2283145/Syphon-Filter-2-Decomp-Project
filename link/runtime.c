#include "sf/recovered.h"

int32_t gLevelGameObjCount;
uint8_t *gObjectives;
volatile uint32_t gExeTick;
int8_t gCurrentDisc;
uint8_t gMultiPlayerFlag;
uint8_t gLevelReady;
int32_t gNPCGeneratorCount;
uint32_t gSystemTick[1];
int16_t mCASDelayGobjID;
uint32_t mCASDelayTime, mCASDelayStartTime;
uint32_t particleInitFlag;
int32_t *D_8011F904;
SfAddress gTextCamera;
SfTextStringView mStringCache[64];
uint8_t mTextSpriteCache[175 * sizeof(SfTextGlyphView)];
uint32_t mNextUpdate;
struct { int16_t x, y; } POSITION;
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
uint8_t npcActiveIQ[5][64];
SfAddress gNPCGrenadeGobj[3];

struct {
    int16_t level, unknown02;
    SfAddress table;
    uint32_t unknown08;
} gSysInfo;
__asm__(".globl sf2_game_sys_table_slot\n.set sf2_game_sys_table_slot, gSysInfo + 4\n"
        ".size sf2_game_sys_table_slot, 4");
_Alignas(4) uint8_t sysMsgQueue[4 + 100 * sizeof(SfSystemMessageSlotView)];
_Static_assert(sizeof(sysMsgQueue) == 2804, "message queue count and 100 entries");
__asm__(".globl sf2_sys_messages\n.set sf2_sys_messages, sysMsgQueue + 4\n"
        ".size sf2_sys_messages, 2800");
SfAddress exeTickTimerList;
struct {
    SfAddress callback;
    int32_t ticks, argument;
} exeTickTimerArray[16];

struct TextureRecord { uint32_t words[11]; };
struct TextureRecord gBulletTextureList[6], D_8012E29C[4], D_8012E34C[4];

uint8_t mSndListenAtCamera, mSndFarSoundsEnabled;
int32_t mScriptedCamInUse;
int32_t mPeriodicSndBankIndex, mPeriodicSongIndex;
uint8_t mPeriodicSongFlag;
SfAddress mSndBankList[10];
struct {
    int32_t state;
    int16_t a, b, id, pad;
    uint8_t mode, distance, reserved[2];
} mSndCallbackInfo[3];
SfLoopSongView mLoopSongUpdateList[8];
struct {
    int8_t bank, first, last, pad;
    int32_t tick, delay;
} D_80134E2C[5];

/* GameSysLevelStop clears both records; SetupMultiplayer indexes the second. */
SfPlayerInfoLocked gPlayerInfo[2];
_Static_assert(sizeof(gPlayerInfo[0]) == 0x55c, "player record stride");
__asm__(".globl sf_gPlayer2Info\n.set sf_gPlayer2Info, gPlayerInfo + 0x55c\n"
        ".size sf_gPlayer2Info, 0x55c");

/* InitPointSources and SortHMDs share ten records. The initialized
 * camera pointer in _gp_etc.c selects the second record. */
struct PointSource {
    int32_t words[4];
    int16_t position[3], pad;
    int32_t divisor, red, green, blue;
    uint8_t *object;
} gPointSourceArray[10];
_Static_assert(sizeof(struct PointSource) == 44, "point-source stride");
__asm__(".globl D_80120604\n.set D_80120604, gPointSourceArray + 44\n"
        ".size D_80120604, 44");

/* GTELOSLoop initializes the sector record up to the contact frame. */
struct {
    int32_t info;
    uint8_t flags[5], pad[3];
    int32_t wc, w10;
} D_80136028;

SfTextWindowView mWindowList[8];
struct {
    uint8_t slot, active, pad[66];
    uint8_t request, pad45[3];
    int32_t recoil;
    uint8_t tail[24];
} mAnimateAimListInfo[7];
_Static_assert(sizeof(mAnimateAimListInfo[0]) == 100, "AnimateInit slot stride");

struct {
    SfAddress callback;
    uint32_t count, arg;
} gDisplayInterruptArray[12];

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
    uint8_t pad1c[452];
} scrimViewSlot[5];
_Static_assert(sizeof(scrimViewSlot) == 0x960, "camera pool ends at display callbacks");
__asm__(".globl scrimViewMode\n.set scrimViewMode, scrimViewSlot + 24\n"
        ".size scrimViewMode, 4");

uint8_t *sf_npc_generator_table_8011f5b8;
struct {
    int32_t count;
    int16_t object[8], message[8];
} sf_use_item_list_npc;

/* CobjInit wires the two face records and builds the 115-slot free list. */
struct Sector {
    SfAddress model;
    uint8_t pad04[16];
    SfAddress info;
    uint8_t flags[5], pad1d[3];
    int32_t state[2], lists[5], last;
} *gTerrSector, gCobjDummySector_RotBox, gCobjDummySector_Gobj;
int32_t gTerrSectorCount;
uint32_t mCobjInfoAllocation[115][5];
struct {
    uint8_t pad00[8];
    int16_t *normal;
    int16_t vector[4];
    int32_t count;
    int16_t *vertices[4];
} losAnimFace, tempAnimFace;
int16_t tempAnimFaceVertices[4][4];

int16_t numGroups, numActiveParticles, groupUpdateListIndex;
uint8_t *particleGroupPool, *groupUpdateList;
uint8_t *camera, *camera2;
int16_t D_8011F7C0, D_8011F800;
/* ParticleFree indexes full records; ParticleInit starts at flags (+32). */
struct ParticleRecord {
    uint8_t pad00[32];
    uint32_t flags;
    int16_t angle, life;
    uint8_t tail[76];
} D_8012FC9C[120];
_Static_assert(sizeof(D_8012FC9C) == 0x3660, "particle pool ends at particleWind");
SfAddress fireLightGroup, prevFireLightGroup;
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
int32_t particleWind[4];
__asm__(".globl D_80133304\n.set D_80133304, particleWind + 8\n"
        ".size D_80133304, 4");
int16_t cosTable[32];
int32_t gPointSourceHMD;
uint8_t gGabeInCamera, gUsingSndBigFire;
SfAddress gCASActionData;

struct {
    int32_t count;
    SfAddress entries[8];
    int16_t object[8], pending[8], hotbox[8], string[8];
} sf_use_string_list_npc;
uint32_t mMovementTeleportRequestCount;
int32_t mMovementTeleportRequestList[4][15];

/* iCmnFileWeaponTable caps the game item table at 34 records. */
struct {
    SfAddress name;
    int32_t value;
    uint16_t count, sprite;
    uint8_t fields[24];
} gWeaponInfo[34];
_Static_assert(sizeof(gWeaponInfo) == 0x4c8, "item table ends at teleport queue");
__asm__(".globl npcItemView\n.set npcItemView, gWeaponInfo + 16\n"
        ".size npcItemView, 4");
