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
    extern uint32_t gCheatInfo[];
    return (gCheatInfo[0] & (1 << cheat)) != 0;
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
