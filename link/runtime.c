#include "sf/recovered.h"

int32_t gLevelGameObjCount;
volatile uint32_t gExeTick;
int8_t gCurrentDisc;
uint8_t gMultiPlayerFlag;
uint8_t gLevelReady;
int32_t gNPCGeneratorCount;
uint32_t gSystemTick[1];
uint32_t particleInitFlag;
SfScriptVarView *ssLevelScript;
uint32_t ssData;
SfScriptVarView *ssCurrentScript;

/* GameSysLevelStop clears both records; SetupMultiplayer indexes the second. */
SfPlayerInfoLocked gPlayerInfo[2];
_Static_assert(sizeof(gPlayerInfo[0]) == 0x55c, "player record stride");
__asm__(".globl sf_gPlayer2Info\n.set sf_gPlayer2Info, gPlayerInfo + 0x55c\n"
        ".size sf_gPlayer2Info, 0x55c");
