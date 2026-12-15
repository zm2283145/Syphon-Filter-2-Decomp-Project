#include "sf/recovered.h"

void ssGeneratorSetMaxActive(uint32_t index, uint32_t limit)
{
    NPCSetGeneratorMaxActive((uint16_t)index, limit);
}

void ssGeneratorBegone(uint32_t index)
{
    extern void NPCGeneratorDeactivateNPCsImmediate(uint32_t index);
    index = (uint16_t)index;
    NPCDisableGenerator(index);
    NPCGeneratorDeactivateNPCsImmediate(index);
}

void ssGeneratorDeactivate(uint32_t index)
{
    extern void NPCGeneratorDeactivateNPCsImmediate(uint32_t index);
    NPCGeneratorDeactivateNPCsImmediate((uint16_t)index);
}

void ssGobjEnable(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~2;
    SysPostMessage(0x10, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

void ssGobjDisable(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 2;
    SysPostMessage(0x11, 4, (uint16_t)index, (uint16_t)index, 0, 0, 0, 0);
}

void ssGobjDamage(int16_t index, int32_t damage)
{
    extern void DamageGOBJ(int32_t source, int32_t weapon, int16_t target, int16_t damage, int16_t type);
    DamageGOBJ(-1, -1, index, damage == 666 ? -2 : (int16_t)damage, 16);
}

void ssGobjRadarBlink(uint32_t index, uint32_t blink)
{
    extern void ObjectSetBlinkingRadar(uint32_t index);
    extern void ObjectClearBlinkingRadar(uint32_t index);
    if (blink) {
        ObjectSetBlinkingRadar((uint16_t)index);
    } else {
        ObjectClearBlinkingRadar((uint16_t)index);
    }
}

void ssGobjSetActivationDist(uint32_t index, uint32_t distance)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x25] = (uint8_t)distance;
}

void ssGobjShow(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~2;
}

void ssGobjHide(uint32_t index)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 2;
}

void ssGobjSetState(uint32_t index, uint32_t bit)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] |= 1 << bit;
}

void ssGobjClearState(uint32_t index, uint32_t bit)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    object[0x27] &= ~(1 << bit);
}

void ssGobjSetDisableNever(uint32_t index, uint32_t never)
{
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[(int16_t)index];
    if (never) {
        object[0x27] |= 1;
    } else {
        object[0x27] &= ~1;
    }
}

void ssGobjDistanceFcn(uint32_t first, uint32_t second)
{
    extern int32_t ssDistGobjToGobj(int32_t first, int32_t second);
    ssData = ssDistGobjToGobj((int16_t)first, (int16_t)second) >> 5;
}

void ssGobjLookAt(int16_t index, int16_t target)
{
    extern void MovementGobjTeleport(void);
    extern void movementExecuteResetFunction_ByXZLookAtGobj(void (*function)(void), SfAddress gobj, uint32_t a, SfAddress target, uint32_t b);
    SfAddress g = gGobjArray[(int16_t)index];
    SfAddress t = gGobjArray[(int16_t)target];
    movementExecuteResetFunction_ByXZLookAtGobj(MovementGobjTeleport, g, 0, t, 0);
}

void ssGobjChangeData(uint32_t index, uint32_t data)
{
    extern uint8_t *gameObjectsInfo;
    *(int16_t *)(gameObjectsInfo + (uint16_t)index * 0x4C + 0x4A) = data;
}

/* ssGobjMessage: SYPHON.MAP name (SF2 port of the SF3 main-b source). Posts a script message to gobj 'index', sent from
   the player gobj, or from the gobj itself when it is of type 8 or 18. */
void ssGobjMessage(int16_t index, uint32_t message)
{
    extern SfAddress gPlayerInfo;
    int32_t from = *(int16_t *)(uintptr_t)(gPlayerInfo + 2u);
    SfAddress gobj = gGobjArray[(int16_t)index];
    uint8_t type = *(uint8_t *)(uintptr_t)(gobj + 0x26u);

    if (type == 8 || type == 18) {
        from = (uint16_t)index;
    }
    SysPostMessage((uint8_t)message, 2, from, (uint16_t)index, 0, 0, 0, 0);
}

void ssHumanSetDirection(uint32_t npc, uint32_t direction)
{
    extern void ObjectOrientHuman(SfAddress gobj, uint32_t direction);
    ObjectOrientHuman(gGobjArray[(int16_t)npc], direction);
}

void ssObjectiveCompleted(uint32_t objective)
{
    extern void LevelObjectiveComplete(int32_t objective);
    LevelObjectiveComplete((int16_t)objective);
}

void ssObjectiveFailed(uint32_t objective)
{
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed((int16_t)objective, -1, 1);
}

/* ssObjectiveAdd: Script command: adds an objective through LevelObjectiveAdd, or clears its bit from the three objective masks. */
void ssObjectiveAdd(int32_t id, int32_t add) {
    extern int32_t *gObjectives;
    /* Register hint: retail keeps a v0 copy of id for the shift below. */
    register int32_t n __asm__("$2") = id;
    int32_t mask;

    if (add != 0) {
        LevelObjectiveAdd((int16_t)id, -1);
        return;
    }
    if (gObjectives != 0) {
        mask = ~(1 << n);
        gObjectives[3] &= mask;
        gObjectives[4] &= mask;
        gObjectives[5] &= mask;
    }
}

void ssObjectiveFailedFlag(uint32_t bit)
{
    extern uint8_t *gObjectives;
    if (gObjectives) {
        *(uint32_t *)(gObjectives + 8) |= 1 << bit;
    }
}

/* ssCheckpoint: SYPHON.MAP name (SF2 port of the SF3 main-b source). gMissionFailed is the SF2 prototype SYPHON.MAP counterpart name (absolute
 * byte here). The checkpoint message routine name is a guess. */
void ssCheckpoint(void)
{
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern SfAddress gPlayerInfo;

    void LevelCheckpointMsg(void);

    uint32_t SaveCreateContinue(void);
    if (gMissionFailedFar[0] == 0) {
        SfAddress player = gPlayerInfo;

        if (*(int16_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x18u) + 8u) > 0) {
            if (*(uint8_t *)(uintptr_t)(*(SfAddress *)(uintptr_t)(player + 0x10u) + 0xcu) != 6) {
                LevelCheckpointMsg();
                SaveCreateContinue();
            }
        }
    }
}

void ssParameterFailed(uint32_t objective)
{
    extern void LevelMissionFailed(int32_t objective, int32_t parameter, int32_t flag);
    LevelMissionFailed((int16_t)objective, -1, 0);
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

void ssBoxEnable(uint16_t box)
{
    extern uint32_t *gbfHotboxOn;
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)(uintptr_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uintptr_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] |= mask;
}

void ssBoxDisable(uint16_t box)
{
    extern uint32_t *gbfHotboxOn;
    uint32_t *bits = gbfHotboxOn;
    int32_t index = box;
    int32_t word;
    uint32_t mask;
    uint32_t tag = (uint32_t)(uintptr_t)bits & 3;
    if (tag) {
        index += tag << 3;
        bits = (uint32_t *)((uintptr_t)bits & ~3u);
    }
    word = index >> 5;
    mask = 1 << (index & 0x1f);
    bits[word] &= ~mask;
}

void ssVarInc(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] += 1;
}

void ssVarDec(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] -= 1;
}

void ssVarAdd(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] += value;
}

void ssVarSub(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] -= value;
}

void ssVarSet(uint16_t var, uint16_t value)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] = value;
}

void ssVarSetPoint(uint16_t var)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    uint8_t *script;
    if (var & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    (*(uint16_t **)(script + 12))[(uint8_t)var] = ssData;
}

/* ssVarSetRandom: SYPHON.MAP name (retail 0x800B2318, 128 bytes): sets a script variable (bit 15
   selects the LEVEL script) to rand() % range through the inlined helper iSsVarSetRandom
   (sf/recovered.h). Ported from SF3 main-b. */
void ssVarSetRandom(uint32_t var, uint32_t range)
{
    iSsVarSetRandom(var, range);
}

void ssNpcGetHitpointsFcn(int16_t index)
{
    /* gGobjArray_far: authored alias of gGobjArray; the incomplete array type keeps absolute LUI addressing. */
    extern SfAddress *gGobjArray_far[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray_far[0][index];
    ssData = *(int16_t *)(*(uint8_t **)(object + 0x18) + 8);
}

void ssXAPlayGobj(xa, gobj) uint16_t xa; int16_t gobj;
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern int16_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAAttenuation;
    extern SfAddress *gGobjArray_far[] __asm__("gGobjArray");
    void SysPlayXA();
    uint8_t *script;
    SfAddress object;
    uint32_t cue;
    uint32_t id;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    id = xa;
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    object = gGobjArray_far[0][gobj];
    if (xa & 0x1000) {
        cue = (*(uint16_t **)(script + 12))[(uint8_t)xa];
    } else {
        cue = 0;
    }
    SysPlayXA(id, object, 1, cue, ssXAAttenuation);
    ssXAAttenuation = 80;
}

void ssXAPlay(uint16_t xa)
{
    extern uint8_t *ssLevelScript;
    extern uint8_t *ssCurrentScript;
    extern int32_t ssExecuteTime;
    extern int16_t ssThisXA;
    extern int32_t ssThisXATime;
    extern int16_t ssXAAttenuation;
    extern void SysPlayXA(uint32_t xa, SfAddress gobj, uint32_t priority, uint32_t value, int32_t attenuation);
    uint8_t *script;
    if (xa & 0x8000) {
        script = ssLevelScript;
    } else {
        script = ssCurrentScript;
    }
    ssThisXA = xa;
    ssThisXATime = ssExecuteTime;
    SysPlayXA(xa, 0, 1, (xa & 0x1000) ? (*(uint16_t **)(script + 12))[(uint8_t)xa] : 0, ssXAAttenuation);
    ssXAAttenuation = 0x50;
}
