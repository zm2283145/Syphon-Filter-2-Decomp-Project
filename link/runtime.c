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
SfScriptVarView *ssLevelScript;
uint32_t ssData;
SfScriptVarView *ssCurrentScript;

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
