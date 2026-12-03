#include "sf/recovered.h"

int32_t ssXAIsDone(void)
{
    return 0;
}

void ssCheatEnable(uint32_t cheat)
{
    extern uint32_t gCheatInfo;
    gCheatInfo |= 1 << cheat;
}

int32_t ssCheatIsEnabled(uint32_t cheat)
{
    extern uint32_t sf_gCheatInfo_alias[] __asm__("gCheatInfo");
    return (sf_gCheatInfo_alias[0] & (1 << cheat)) != 0;
}

uint32_t ssHARD(void)
{
    extern uint8_t gDifficultyHard[];
    return gDifficultyHard[0];
}

void ssObjectiveCompleted(uint32_t objective)
{
    extern void LevelObjectiveComplete(int32_t objective);
    LevelObjectiveComplete((int16_t)objective);
}

void ssXAAttenuate(uint32_t value)
{
    extern int16_t ssXAAttenuation;
    ssXAAttenuation = value;
}

void ssXAStop(void)
{
    extern void SysStopXA(void);
    SysStopXA();
}

void ssXASetTimer(uint32_t frames)
{
    SysXASetFrameCB((uint16_t)frames);
}

void ssTimerSet(uint32_t timer, uint32_t value)
{
    extern uint8_t *ssCurrentScript;
    (*(int16_t **)(ssCurrentScript + 16))[(uint16_t)timer] = value;
}

void ssDo(void)
{
}

void ssFogTerrain(uint32_t near, uint32_t far)
{
    extern uint32_t gTerrainFog[];
    gTerrainFog[0] = (far << 16) | (uint16_t)near;
}

void ssFogObjects(uint32_t near, uint32_t far)
{
    extern uint32_t gObjectFog[];
    gObjectFog[0] = (far << 16) | (uint16_t)near;
}

void ssMoviePlay(uint32_t movie)
{
    extern void SysScriptPlayMovie(uint32_t movie);
    SysScriptPlayMovie((uint16_t)movie);
}

void ssOnScreenTimerSetParameterAndDeath(uint32_t parameter, uint32_t death)
{
    extern void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death);
    LevelTimerSetParameterAndDeath((uint16_t)parameter, death);
}

void BuildOpcodeDictionaries(void)
{
}

int32_t ssTimerIsEqual(uint32_t timer, uint32_t value)
{
    extern uint8_t *ssCurrentScript;
    return (*(int16_t **)(ssCurrentScript + 16))[(uint16_t)timer] == value;
}

void ssOnScreenTimerStop(void)
{
    extern uint8_t gPlayerInfo[];
    extern void InterfaceCountdownAbort(SfAddress countdown);
    InterfaceCountdownAbort(*(SfAddress *)(gPlayerInfo + 0xD8));
}

void ssOnScreenTimerStart(uint32_t seconds)
{
    extern void LevelTimerEndCallback(void);
    extern void InterfaceStartCountdown(uint32_t a, int32_t seconds, uint32_t c, void (*callback)(void));
    InterfaceStartCountdown(0, (int16_t)seconds, 0, LevelTimerEndCallback);
}

void ssObjectiveFailed(uint32_t objective)
{
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed((int16_t)objective, -1, 1);
}

void ssParameterFailed(uint32_t objective)
{
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed((int16_t)objective, -1, 0);
}

void ssObjectiveFailedFlag(uint32_t bit)
{
    extern uint8_t *gObjectives;
    if (gObjectives) {
        *(uint32_t *)(gObjectives + 8) |= 1 << bit;
    }
}

void ssParameterAdd(uint32_t bit)
{
    extern uint8_t *gObjectives;
    if (gObjectives) {
        *(uint32_t *)(gObjectives + 0x20) |= 1 << bit;
    }
}

void ssParameterRemove(uint32_t bit)
{
    extern uint8_t *gObjectives;
    if (gObjectives) {
        *(uint32_t *)(gObjectives + 0x20) &= ~(1 << bit);
    }
}

int32_t ssXAIsPlaying(uint32_t quip)
{
    return SysXAGetQuipID() == (uint16_t)quip;
}

void ssScriptEnable(uint32_t index)
{
    extern SfAddress ssScriptArray[];
    extern void ScriptEnable(SfAddress script);
    ScriptEnable(ssScriptArray[(uint16_t)index]);
}

void ssScriptDisable(uint32_t index)
{
    extern SfAddress ssScriptArray[];
    extern void ScriptDisable(SfAddress script);
    ScriptDisable(ssScriptArray[(uint16_t)index]);
}

uint8_t *FindScriptEntry(int32_t id)
{
    extern uint8_t *ssScriptList;
    uint8_t *entry = ssScriptList;
    while (entry) {
        if (*(int32_t *)entry == id) {
            return entry;
        }
        entry = *(uint8_t **)(entry + 8);
    }
    return 0;
}

void SubtitleStart(int32_t subtitle)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void iSubtitle(int32_t subtitle, int32_t duration);
    if (ssSubtitleXAPlaying != -1 && subtitle != 0) {
        iSubtitle(subtitle + 1, 0x50);
    }
}

void SubtitleContinue(uint8_t *subtitle)
{
    extern int32_t ssSubtitleXAPlaying;
    extern void sf_iSubtitle_alias(uint8_t *subtitle, int32_t duration) __asm__("iSubtitle");
    if (ssSubtitleXAPlaying != -1 && subtitle && subtitle[1]) {
        sf_iSubtitle_alias(subtitle + 1, 0);
    }
}

int32_t ssGabeIsNear(uint32_t index, uint32_t distance)
{
    extern uint8_t *sf_gPlayerInfo_alias __asm__("gPlayerInfo");
    extern uint32_t ssDistGobjToGobj(int32_t first, int32_t second);
    return ssDistGobjToGobj(*(int16_t *)(sf_gPlayerInfo_alias + 2), (int16_t)index) <= (distance << 5);
}

void ssSceneryOp(uint32_t op, uint32_t value)
{
    extern int16_t ssSceneryId;
    if (ssSceneryId >= 0) {
        SysPostMessage(15, 2, ((uint16_t)op << 12) | value, ssSceneryId, 0, 0, 0, 0);
    }
}

void ScriptEnable(SfAddress script)
{
    extern SfAddress sf_ssScriptList_alias __asm__("ssScriptList");
    extern uint8_t *sf_findScriptEntry_alias(SfAddress script) __asm__("FindScriptEntry");
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    if (!sf_findScriptEntry_alias(script)) {
        EGSListAdd(&sf_ssScriptList_alias, script);
        iScriptEvent(script, 1, 0);
    }
}

void ssNightVision(uint32_t on)
{
    extern uint8_t *sf_gPlayerInfo_221 __asm__("gPlayerInfo");
    extern void CASRequestAction(int32_t index, uint32_t action);
    if ((uint16_t)on) {
        CASRequestAction(*(int16_t *)(sf_gPlayerInfo_221 + 2), 0x7F);
    } else {
        CASRequestAction(*(int16_t *)(sf_gPlayerInfo_221 + 2), 0x80);
    }
}

void ScriptDisable(SfAddress script)
{
    extern SfAddress sf_ssScriptList_232 __asm__("ssScriptList");
    extern uint8_t ssScriptListChanged;
    extern uint8_t *sf_FindScriptEntry_234(SfAddress script) __asm__("FindScriptEntry");
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    uint8_t *entry = sf_FindScriptEntry_234(script);
    if (entry) {
        EGSListRemove(&sf_ssScriptList_232, (SfListNode *)entry);
        ssScriptListChanged = 1;
        iScriptEvent(script, 2, 0);
    }
}

void SubtitleXAStart(int16_t xa)
{
    extern char *ssQueuedSubtitleText;
    extern int32_t ssSubtitleXAPlaying;
    extern int16_t ssThisXA;
    extern char ssSubtitleText[];
    extern int32_t ssSubtitleFrames;
    extern char *strcpy(char *dest, const char *source);
    extern void sf_iSubtitle_alias_252(char *text, int32_t frames) __asm__("iSubtitle");
    ssSubtitleXAPlaying = xa;
    if (ssQueuedSubtitleText && xa == ssThisXA) {
        strcpy(ssSubtitleText, ssQueuedSubtitleText);
        ssQueuedSubtitleText = 0;
        sf_iSubtitle_alias_252(ssSubtitleText, ssSubtitleFrames);
    }
}

void ScriptEvent(uint32_t event, uint32_t argument)
{
    extern uint8_t *ssScriptList;
    extern uint8_t ssScriptListChanged;
    extern void iScriptEvent(SfAddress script, uint32_t event, uint32_t argument);
    uint8_t *entry = ssScriptList;
    uint8_t *next;
    ssScriptListChanged = 0;
    while (entry) {
        next = *(uint8_t **)(entry + 8);
        iScriptEvent(*(SfAddress *)entry, event, argument);
        if (ssScriptListChanged) {
            break;
        }
        entry = next;
    }
}

uint8_t *FindScriptByName(const char *name)
{
    extern int16_t ssScriptCount;
    extern uint8_t *sf_ssScriptArray_alias[] __asm__("ssScriptArray");
    extern int strcmp(const char *a, const char *b);
    int32_t i;
    uint8_t *script;
    for (i = 0; i < ssScriptCount; i++) {
        script = sf_ssScriptArray_alias[i];
        if (strcmp(*(const char **)(script + 0x14), name) == 0) {
            return script;
        }
    }
    return 0;
}

uint32_t ssProbIsPct(uint16_t percent)
{
    extern int rand(void);
    return rand() % 100 <= percent;
}

uint8_t ssObjectiveIsCompleted(uint32_t objective)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 4) & (1 << objective) : 0;
}

uint8_t ssObjectiveIsFailed(uint32_t objective)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 8) & (1 << objective) : 0;
}

uint8_t ssParameterIsFailed(uint32_t parameter)
{
    extern uint8_t *gObjectives;
    return gObjectives != 0 ? *(uint32_t *)(gObjectives + 0x1C) & (1 << parameter) : 0;
}

void PopScriptState(void)
{
    typedef struct SfScriptView SfScriptView;
    extern int32_t ssScriptStackDepth;
    extern uint16_t ssCurrentEvent;
    extern uint16_t ssEventStack[];
    extern SfScriptView *ssScriptStack[];
    extern SfScriptView *pop_current_script __asm__("ssCurrentScript");
    int32_t d = ssScriptStackDepth - 1;
    *(volatile int32_t *)&ssScriptStackDepth = d;
    *(volatile int32_t *)&ssScriptStackDepth = d;
    pop_current_script = ssScriptStack[d];
    ssCurrentEvent = ssEventStack[d];
}
