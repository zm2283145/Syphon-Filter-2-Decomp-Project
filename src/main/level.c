#include "sf/recovered.h"

int32_t LevelGetGameObjectMatrix(int32_t index, void *output)
{
    struct matrix32 { uint32_t w[8]; };
    struct record76 { uint32_t definition; struct matrix32 matrix; uint8_t rest[40]; };
    extern int32_t gLevelGameObjCount;
    int32_t result;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    else {
        result = 1;
        *(struct matrix32 *)output = ((const struct record76 *)gameObjectsInfo)[index].matrix;
    }
    return result;
}

int32_t LevelGetGameObjectStartPosition(int32_t index, int32_t *position)
{
    extern int32_t gLevelGameObjCount;
    extern uint8_t *gameObjectsInfo_l __asm__("gameObjectsInfo");
    int32_t *start;
    if (index >= gLevelGameObjCount || index < 0)
        return 0;
    start = (int32_t *)((uint32_t)(index * 76) + (uint32_t)gameObjectsInfo_l + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
    return 1;
}

int LevelGetPathInfo(int id, int *type, int *path)
{
    extern int gLevelGameObjCount;
    if (id >= gLevelGameObjCount || id < 0)
        return 0;
    *path = *(int *)(gameObjectsInfo + id * 76 + 0x2c);
    *type = *(short *)(gameObjectsInfo + id * 76 + 0x28);
    return 1;
}

void LevelLoadHMD(int *names, int *blocks, int level)
{
    extern int gHanHogFile;
    extern int gHanLvlHogFile;
    extern void EGSHogGetBlockByName(int, int, int *);
    int hog;
    int i;
    if (level == 0)
        hog = gHanHogFile;
    else
        hog = gHanLvlHogFile;
    for (i = 0; names[i]; i++)
        EGSHogGetBlockByName(hog, names[i], &blocks[level + i]);
}

extern SfAddress sf_level_permanent_hog_word;
uint32_t sf_level_model_lookup_call_view(SfAddress header, uint32_t value,
                                         uint32_t *output);
uint32_t LevelGetModel(uint32_t value, uint32_t *output)
{
    uint32_t result =
        sf_level_model_lookup_call_view(sf_level_permanent_hog_word, value,
                                        output);

    if (result)
        *output = 0;
    return result;
}

int LevelGameObjectIsInvisibleClass(int16_t id)
{
    extern uint8_t *gameObjectsInfo;

    switch (gameObjectsInfo[id * 76 + 42]) {
    case 6: case 7: case 23: case 30: case 34: case 61: case 68: case 69:
    case 74: case 75: case 80: case 81: case 91: case 127:
        return 1;
    default:
        return 0;
    }
}

void LevelSetupLights(void)
{
    extern struct { char pad[0xe0]; uint8_t **display; char pad2[0x478]; } gPlayerInfo[];
    extern uint8_t *gLevData;
    if (*gLevData) {
        EGSDisplayFogOn(*gPlayerInfo[0].display);
        if (gMultiPlayerFlag)
            EGSDisplayFogOn(*gPlayerInfo[1].display);
        EGSDisplaySetFogColor(*gPlayerInfo[0].display, gLevData + 4);
        if (gMultiPlayerFlag)
            EGSDisplaySetFogColor(*gPlayerInfo[1].display, gLevData + 4);
    }
}

int LevelMissionCenterMsg(int text, int arg, unsigned char noshow)
{
    extern int TextAddString(int, int, int, int);
    extern void TextShowStringNow(int);
    extern void TextSetStringIntensity(int, int, int, int);
    extern void TextStringMakeNoise(int, int);
    int window;
    int string;
    window = TextAddWindow(-140, -6, 280, 25);
    TextSetWindowJustification(window, 0);
    string = TextAddString(window, text, arg, 0);
    if (!noshow)
        TextShowStringNow(string);
    TextSetStringIntensity(string, 255, 255, 255);
    TextStringMakeNoise(string, 1);
    return string;
}

/* LevelDoEOL: SYPHON.MAP name. Ends the level once the objectives are complete (and no mission failure is pending) or
 * when forced: unless a game-over / mission-failed message is already up it removes weapon 26 (and 17 on level 14),
 * raises both message flags, resets the interface, records the player's hit points and armour, buzzes the controller,
 * then either restarts (player dead: interface mode 11 with LevelDoRestart as the done callback) or stops the music
 * and pushes system state 11. Returns 1 when the level ends, otherwise reports the objectives as incomplete. */
int LevelDoEOL(uint8_t force)
{
    extern uint8_t gMissionFailed;
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint8_t *gPlayerInfo_v[] __asm__("gPlayerInfo");
    extern struct { short level; short pad[7]; } gSysInfo;
    extern int32_t gPlayerHitpoints;
    extern int32_t gPlayerArmor;
    extern uint8_t iLevelObjectivesAreComplete(void);
    extern void LevelObjectivesIncomplete(void);
    extern void WeaponRemove(uint8_t *gobj, int weapon);
    extern void LevelDoRestart(void);
    struct health { short pad[3]; short armor; short hp; };
    struct gobj { uint8_t pad[24]; struct health *health; };

    if (((!gMissionFailed && iLevelObjectivesAreComplete()) || force) && !mGameOverMsgFlag && !mMissionFailedMsgFlag) {
        WeaponRemove(gPlayerInfo_v[0], 26);
        if (gSysInfo.level == 14)
            WeaponRemove(gPlayerInfo_v[0], 17);
        mMissionFailedMsgFlag = 1;
        mGameOverMsgFlag = 1;
        InterfaceSetMode(0, 0);
        gPlayerHitpoints = ((struct gobj *)gPlayerInfo_v[0])->health->hp;
        gPlayerArmor = ((struct gobj *)gPlayerInfo_v[0])->health->armor;
        EGSDeviceControllerVibrate(2, 0, 0, 0);
        EGSDeviceControllerVibrate(2, 4, 0, 0);
        (*(uint8_t **)(*(uint8_t **)(gPlayerInfo_v[0] + 32) + 220))[21] = 1;
        if (*(short *)(*(uint8_t **)(gPlayerInfo_v[0] + 24) + 8) <= 0) {
            InterfaceSetMode(0, 11);
            InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
        } else {
            SysStopAllSongs();
            SysStatePush(11);
        }
        return 1;
    }
    LevelObjectivesIncomplete();
    return 0;
}

void LevelSetMidiFlag(int flag)
{
    extern short gSysInfo[];
    extern void snd_SetMIDIRegister(int, int);
    int reg = -1;
    short type = gSysInfo[0];
    if (type == 1 || type == 4)
        reg = 7;
    else if (type == 0)
        reg = 15;
    if (reg != -1)
        snd_SetMIDIRegister(reg, (short)flag);
}

void sf_level_restart_first_call_view(void);
void sf_level_restart_second_call_view(void);
void sf_level_restart_fourth_call_view(uint32_t value);
void LevelDoRestart(void)
{
    sf_level_restart_first_call_view();
    sf_level_restart_second_call_view();
    InterfaceForceOff(0, 0);
    sf_level_restart_fourth_call_view(0);
    SysHalt(3);
}

void iLevelGameOverFade(void)
{
    extern unsigned char mGameOverFadeFlag;
    if (!mGameOverFadeFlag) {
        mGameOverFadeFlag = 1;
        InterfaceSetMode(0, 0);
        InterfaceSetMode(0, 11);
        InterfaceSetDoneCallback(0, (SfAddress)LevelDoRestart);
    }
}

void LevelGameOverMsg(void)
{
    extern uint8_t gMultiPlayerFlag_l[] __asm__("gMultiPlayerFlag");
    extern uint8_t mGameOverMsgFlag;
    extern uint8_t mMissionFailedMsgFlag;
    extern char *gStringTable[];
    extern int strlen(const char *);
    extern void LevelMissionCenterMsg(char *text, int width, int flag);
    char **text;
    if (gMultiPlayerFlag_l[0]) return;
    if (mGameOverMsgFlag) return;
    mGameOverMsgFlag = 1;
    if (mMissionFailedMsgFlag) return;
    text = &gStringTable[8];
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 84, 0);
}

void LevelGameOver(void)
{
    extern unsigned char mMissionFailedMsgFlag;
    extern void iLevelGameOverFade(int);
    if (!mMissionFailedMsgFlag)
        iLevelGameOverFade(0);
}

void iLevelMissionFailedFade(int arg)
{
    extern char *gPlayerInfo;
    extern void iLevelGameOverFade(int);
    *(*(char **)(*(char **)(gPlayerInfo + 0x20) + 0xdc) + 0x15) = 1;
    iLevelGameOverFade(arg);
}

/* LevelMissionFailed (US 8002DA38, prototype MAP 8002DCD0).
 * Primary failures also mark their active, unfinished subobjectives.
 * XA -1 leaves speech alone; -2 requests the player's failure line.
 * The message cooldown does not suppress the delayed fade. */
void LevelMissionFailed(int16_t objective, int32_t xaTrack, uint8_t secondary)
{
    enum { KEEP_XA = -1, PLAY_FAILURE_LINE = -2, MESSAGE_TICKS = 60, FADE_DELAY = 60 };
    struct HealthState {
        uint8_t unknown_00[8];
        int16_t hitPoints;
    };
    struct PlayerObject {
        uint8_t unknown_00[0x18];
        struct HealthState *health;
    };
    struct ObjectiveState {
        int32_t count, resolved, failed, enabled;
        int32_t unknown_10[3];
        int32_t failedPrimary;
        int32_t unknown_20[2];
        int32_t parent[10];
        uint8_t unknown_50[0x48];
        int32_t secondaryText[10];
        uint8_t unknown_c0[0x20];
        int32_t primaryText[6];
    };
    extern struct ObjectiveState *gObjectives;
    extern uint8_t mMissionFailedMsgFlag;
    extern uint32_t mNextTickAllowMsgMissionFailed;
    extern struct PlayerObject *players[] __asm__("gPlayerInfo");
    /* Separate views keep GCC from hoisting the address across the branch. */
    extern uint8_t missionFailed[] __asm__("gMissionFailed");
    extern uint8_t missionFailedWrite[] __asm__("gMissionFailed");
    extern uint32_t tick[] __asm__("gExeTick");
    extern void iLevelMissionFailedFade(void);
    extern void SysStopXA(void);
    extern void PlayerFailMission(void);
    extern void SysPlayXA(int32_t, int32_t, int32_t, int32_t, int32_t);
    extern void StringObjectiveMsg(int32_t *, int32_t, int32_t, int32_t);
    extern int32_t LevelMissionCenterMsg(int32_t, int32_t, int32_t);
    extern void SysExeTickQueueTimer(void (*)(void), int32_t, int32_t);
    int32_t message;
    int32_t i;
    int32_t mask;

    message = 0;
    if (players[0]->health->hitPoints <= 0) {
        return;
    }
    if (secondary == 0) {
        if (gObjectives != 0) {
            int32_t failed = gObjectives->failedPrimary;
            int32_t bit = 1 << objective;
            if (failed & bit)
                return;
            gObjectives->failedPrimary = failed | bit;
        }
        for (i = 0; i < gObjectives->count; i++) {
            if (gObjectives->parent[i] == objective && gObjectives != 0) {
                mask = 1 << i;
                if ((gObjectives->enabled & mask) && !(gObjectives->resolved & mask))
                    gObjectives->failed |= mask;
            }
        }
    } else if (gObjectives != 0) {
        int32_t failed = gObjectives->failed;
        int32_t bit = 1 << objective;
        if (failed & bit)
            return;
        gObjectives->failed = failed | bit;
    }
    if (missionFailed[0] == 0) {
        missionFailedWrite[0] = 1;
    }
    if (mMissionFailedMsgFlag == 0) {
        mMissionFailedMsgFlag = 1;
    }
    if (xaTrack != KEEP_XA) {
        if (SysSoundIsXAPlaying() & 0xFF) {
            SysStopXA();
        }
        if (xaTrack == PLAY_FAILURE_LINE) {
            PlayerFailMission();
        } else {
            SysPlayXA(xaTrack, 0, 1, 0, 0x50);
        }
    }
    StringObjectiveMsg(&message, objective, secondary, 0);
    if (tick[0] > mNextTickAllowMsgMissionFailed) {
        LevelMissionCenterMsg(message, MESSAGE_TICKS, 0);
        mNextTickAllowMsgMissionFailed = tick[0] + LevelMissionCenterMsg(
            secondary ? gObjectives->secondaryText[objective] : gObjectives->primaryText[objective],
            MESSAGE_TICKS, 0) + 16;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgMissionFailed);
    }
    SysExeTickQueueTimer(iLevelMissionFailedFade, FADE_DELAY, 0);
}

extern SfAddress sf_level_timer_target_word;
void LevelTimerSetParameterAndDeath(uint32_t parameter, uint32_t death)
{
    ((uint8_t *)(uintptr_t)sf_level_timer_target_word)[45] = parameter;
    ((uint8_t *)(uintptr_t)sf_level_timer_target_word)[18] = death;
}

/* LevelTimerEndCallback: SYPHON.MAP name (prototype 0x8002DA24; anchor delta 0x2D0 as its
 * neighbours). When the level timer expires with the player alive, fails the timed objective and
 * applies the level's timer death. Registered by address (lui/addiu at 0x800B29EC). Ported from the
 * SF3 decomp. */
void LevelTimerEndCallback(void)
{
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *gLevData2;
    extern void LevelMissionFailed(int16_t objective, int32_t a, int32_t b);
    extern void DamageGOBJDestroy(uint8_t *target, uint8_t *source, int16_t cause);
    uint8_t *player = gPlayerInfo[0];
    uint8_t *healthState = *(uint8_t **)(player + 24);

    if (*(int16_t *)(healthState + 8) > 0) {
        {
            int16_t objective = gLevData2[45];

            if ((uint8_t)objective != 0xff)
                LevelMissionFailed(objective, -1, 0);
        }
        if (gLevData2[18])
            DamageGOBJDestroy(player, player, gLevData2[18]);
    }
}

void LevelMissionStatusMsg(char *text)
{
    extern unsigned int gExeTick_l[] __asm__("gExeTick");
    extern unsigned int gExeTick_m[] __asm__("gExeTick+0");
    extern unsigned int mNextTickAllowMsgIncompleteObjectives;
    extern int strlen(const char *text) __asm__("strlen");
    extern void SetNextTickAllowMsgLongText(unsigned int tick);
    extern int InterfaceMessage(char *iface, char *text, int width);
    if (gExeTick_l[0] > mNextTickAllowMsgIncompleteObjectives) {
        int width = strlen(text) * 2 + 24;
        SetNextTickAllowMsgLongText(mNextTickAllowMsgIncompleteObjectives = gExeTick_m[0] + width + 16);
        InterfaceMessage(0, text, width);
    }
}

int iLevelObjectivesAreComplete(void)
{
    extern struct SfLevelObjectives {
        int count;
        unsigned char unknown_04[0x88];
        unsigned char pending[32];
    } mLevelObjectives;
    extern unsigned int *gObjectives;
    int unused[1];
    int count = mLevelObjectives.count;
    int i;
    for (i = 0; i < count; i++) {
        unsigned int *objectives = gObjectives;
        if (objectives && (objectives[1] & (1 << i)))
            continue;
        if (mLevelObjectives.pending[i])
            return 0;
    }
    return 1;
}

void LevelObjectivesIncomplete(void)
{
    extern unsigned char gMissionFailed;
    extern int gStringTable[];
    extern void StringMissionFailedMsg(void);
    extern void LevelMissionStatusMsg(int);
    if (gMissionFailed)
        StringMissionFailedMsg();
    else
        LevelMissionStatusMsg(gStringTable[4]);
}

/* LevelCheckpointMsg: SF3 linker-symbol name, retail-only between LevelObjectivesIncomplete and
 * LevelObjectiveComplete. Centres the checkpoint message. Ported from the SF3 decomp; gate PASS. */
void LevelCheckpointMsg(void)
{
    extern char *gLevelCheckpointText[];
    extern int strlen(const char *);
    extern void LevelMissionCenterMsg(char *text, int width, int flag);

    char **text = gLevelCheckpointText;
    LevelMissionCenterMsg(*text, strlen(*text) * 2 + 24, 1);
}

/* LevelObjectiveFail: SF3 port (relocation-masked match). Marks an objective as
 * failed while the player is alive and the mission is running, shows and centres
 * the objective message and, unless the mission is over or the player is dying
 * or in state 6, shows the checkpoint message and creates a continue. SF2's
 * mLevelObjectives keeps parameterOn at +130 (SF3: +139). */
void LevelObjectiveFail(int16_t objective)
{
    typedef struct {
        uint32_t word_00;
        uint32_t failed_04;
        uint32_t word_08;
        uint32_t enabled_0c;
        uint32_t word_10;
        uint32_t word_14;
        uint32_t word_18;
        uint32_t word_1c;
        uint32_t parameters_20;
    } SfObjectiveWords;
    typedef struct {
        uint8_t pad0[40];
        int32_t parameter[22];
        uint8_t pad128[2];
        uint8_t parameterOn[24];
    } SfLevelObjectivesA;
    typedef struct {
        uint8_t pad0[12];
        uint8_t state;
    } SfPlayerState;
    typedef struct {
        uint8_t pad0[16];
        SfPlayerState *state;
        uint8_t pad20[4];
        uint8_t *health;
    } SfPlayerGobj;
    extern SfObjectiveWords *gObjectives;
    extern void StringObjectiveMsg_l(char **msg, int objective, int a, int b) __asm__("StringObjectiveMsg");
    extern int strlen_l(const char *s) __asm__("strlen");
    extern void SetNextTickAllowMsgLongText_l(int tick) __asm__("SetNextTickAllowMsgLongText");
    extern void LevelMissionCenterMsg_l(char *msg, int time, int flag) __asm__("LevelMissionCenterMsg");
    extern void LevelCheckpointMsg_l(void) __asm__("LevelCheckpointMsg");
    extern void SaveCreateContinue_l(void) __asm__("SaveCreateContinue");
    extern SfPlayerGobj *gPlayerGobj[] __asm__("gPlayerInfo");
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern int32_t gExeTickFar[] __asm__("gExeTick");
    extern SfLevelObjectivesA mLevelObjectives;
    char *msg;
    uint32_t bit;
    int time;
    int hp = *(int16_t *)(gPlayerGobj[0]->health + 8);

    msg = 0;
    if (hp <= 0 || gMissionFailedFar[0])
        return;
    StringObjectiveMsg_l(&msg, objective, 1, 1);
    if (gObjectives == 0)
        return;
    bit = 1 << objective;
    if ((gObjectives->failed_04 & bit) || !(gObjectives->word_14 & bit))
        return;
    if (!(gObjectives->enabled_0c & bit)) {
        gObjectives->enabled_0c |= bit;
        gObjectives->word_10 |= bit;
        gObjectives->word_14 |= bit;
    }
    gObjectives->failed_04 |= bit;
    if (mLevelObjectives.parameter[objective] != -1 && mLevelObjectives.parameterOn[objective] && gObjectives != 0)
        gObjectives->parameters_20 &= ~(1 << mLevelObjectives.parameter[objective]);
    time = strlen_l(msg) * 2 + 24;
    SetNextTickAllowMsgLongText_l(gExeTickFar[0] + time + 16);
    LevelMissionCenterMsg_l(msg, time, 1);
    if (gMissionFailedFar[0])
        return;
    if (*(int16_t *)(gPlayerGobj[0]->health + 8) <= 0 || gPlayerGobj[0]->state->state == 6)
        return;
    LevelCheckpointMsg_l();
    SaveCreateContinue_l();
}

/* LevelCheckObjectives: Evaluates the level objectives each frame: destroyed and interacted object counts, completion messages, checkpoints and failure. */
void LevelCheckObjectives(uint8_t *gobj, int32_t kind, int32_t destroyed) {
    typedef struct {
        int32_t numObjectives;
        uint8_t pad04[0x20];
        int32_t numInteract;
        uint8_t pad28[0x28];
        int16_t type[10];
        int16_t gobjType[10];
        uint8_t destroyed[10];
        uint8_t pad82[0x76];
        int32_t interactObj[2];
        int32_t total[2];
        int32_t count[2];
        uint8_t pad110[0x10];
        uint8_t checkpoint[2];
        uint8_t noFail[2];
        char *msg[2];
    } SfLvl;
    typedef struct {
        uint8_t pad00[0x14];
        uint32_t active;
        uint8_t pad18[0xE8];
        int32_t a100[2];
        int32_t a108[2];
        uint8_t pad110[0x14];
        int32_t a124[2];
        int32_t a12C[2];
        int32_t a134[2];
        int32_t a13C[2];
        int32_t a144[2];
        char buf[2][256];
    } SfObj;
    typedef struct { uint8_t pad[0x4A]; int16_t type; } SfGoi;
    typedef struct { uint8_t pad[12]; uint8_t state; } SfPs;
    typedef struct { uint8_t pad[16]; SfPs *state; uint8_t pad2[4]; uint8_t *health; } SfPg;
    extern SfLvl mLevelObjectives;
    extern SfObj *gObjectives;
    extern char D_80127BA0[];
    extern uint8_t gMissionFailed[];
    extern SfPg *gPlayerInfo[];
    extern void StringObjectiveObjectsRemaining();
    extern void StringInteractObjectsRemaining();
    extern void LevelCheckpointMsg();
    extern void SaveCreateContinue();
    extern void LevelObjectiveFail();
#define L mLevelObjectives
    int32_t i;
    int32_t obj;
    int32_t gtype;
    int32_t n;

    gtype = ((SfGoi *)gameObjectsInfo)[*(int16_t *)(gobj + 2)].type;
    n = L.numInteract;
    for (i = 0; i < n; i++) {
        obj = L.interactObj[i];
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed) {
            L.count[i]++;
            if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                StringObjectiveObjectsRemaining(gObjectives->buf[i], gObjectives->a124[i], gObjectives->a12C[i],
                    gObjectives->a134[i], gObjectives->a108[i], gObjectives->a100[i]);
            }
            if (L.count[i] < L.total[i]) {
                if (L.msg[i][0] != '.' || L.msg[i][1] != 0) {
                    StringInteractObjectsRemaining(D_80127BA0, gObjectives->a13C[i], gObjectives->a144[i],
                        gObjectives->a100[i] - gObjectives->a108[i]);
                }
                if (L.checkpoint[i] && !L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))
                    && !gMissionFailed[0] && *(int16_t *)(gPlayerInfo[0]->health + 8) > 0
                    && gPlayerInfo[0]->state->state != 6) {
                    LevelCheckpointMsg();
                    SaveCreateContinue();
                }
            } else if (!L.noFail[i] && gObjectives && (gObjectives->active & (1 << obj))) {
                LevelObjectiveFail((int16_t)obj);
            }
            return;
        }
    }
    n = L.numObjectives;
    for (obj = 0; obj < n; obj++) {
        if (L.type[obj] == kind && (L.gobjType[obj] == gtype || L.gobjType[obj] == -1)
            && L.destroyed[obj] == (uint8_t)destroyed && gObjectives && (gObjectives->active & (1 << obj))) {
            LevelObjectiveFail((int16_t)obj);
            return;
        }
    }
#undef L
}

void LevelCheckParametersForDeath(int16_t *gobj, int32_t type, uint8_t param)
{
    typedef struct {
        uint8_t unknown_00[0x18];
        int32_t count;
        uint8_t unknown_1c[0xa4];
        int16_t type[6];
        int16_t refID[6];
        uint8_t param[6];
    } SfLevelObjectives;
    extern uint8_t gMissionFailedFar[] __asm__("gMissionFailed");
    extern int16_t gSneakFailObjIDFar[] __asm__("gSneakFailObjID");
    extern SfLevelObjectives mLevelObjectives;
    extern uint8_t *gObjectives;
    extern uint8_t gLevelAlerted;
    extern void LevelMissionFailed(int16_t objective, int32_t a, int32_t b);
    int32_t refID;
    int32_t i;
    int32_t count;

    if (gMissionFailedFar[0])
        return;
    refID = *(int16_t *)(gameObjectsInfo + gobj[1] * 76 + 74);
    count = mLevelObjectives.count;
    for (i = 0; i < count; i++) {
        if (gObjectives != 0 && (*(uint32_t *)(gObjectives + 32) & (1 << i)) && mLevelObjectives.type[i] == type &&
            (mLevelObjectives.refID[i] == refID || mLevelObjectives.refID[i] == -1) &&
            (mLevelObjectives.param[i] == 0 || mLevelObjectives.param[i] == param)) {
            if (!gLevelAlerted && gSneakFailObjIDFar[0] != -1 &&
                *(int16_t *)(gameObjectsInfo + gSneakFailObjIDFar[0] * 76 + 74) == i) {
                SysPostMessage(18, 5, gSneakFailObjIDFar[0], gSneakFailObjIDFar[0], 0, 0, 0, 0);
            } else {
                LevelMissionFailed(i, -1, 0);
            }
            return;
        }
    }
}

void iLevelAddingObjectiveMsgDelayed(void)
{
    extern int gStringTable[];
    extern int InterfaceMessage(int, int, int);
    extern void TextStringMakeNoise(int, int);
    extern unsigned char gAddingObjectiveViaQuip;
    int id = InterfaceMessage(0, gStringTable[3], 0);
    if (id != -1)
        TextStringMakeNoise(id, 1);
    gAddingObjectiveViaQuip = 0;
}

extern uint8_t sf_level_objective_delay_byte;
void sf_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);
void sf_level_objective_delay_call_view(uint32_t value);
void iLevelAddingObjectiveMsgDelayedByXA(void)
{
    if (sf_level_objective_delay_byte) {
        sf_level_contact_queue_view(
            (SfAddress)(uintptr_t)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        sf_level_objective_delay_call_view(0);
    }
}

extern uint8_t sf_level_contact_message_byte;
extern uint8_t sf_level_contact_delayed_entry[];
void sf_level_replace_contact_message_view(uint32_t value);
void sf_level_contact_queue_view(SfAddress entry, uint32_t second,
                                  uint32_t third);
void LevelRemoveContactMeiXingMsgForRadio(void)
{
    sf_level_replace_contact_message_view(0);
    if (sf_level_contact_message_byte) {
        sf_level_contact_message_byte = 0;
        sf_level_contact_queue_view(
            (SfAddress)(uintptr_t)sf_level_contact_delayed_entry, 40, 0);
    }
}

void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(void)
{
    extern unsigned char gAddingObjectiveViaQuip;
    extern int gStringTable[];
    extern void StringReplaceContactMeiXingMsg(int);
    if (gAddingObjectiveViaQuip) {
        gAddingObjectiveViaQuip = 0;
        StringReplaceContactMeiXingMsg(gStringTable[3]);
    }
}

/* LevelObjectiveAdd: SYPHON.MAP name (ported from the SF3 main-a match) (276 bytes in both games). Marks objective 'bit' as added
 * (three objective masks at +12/+16/+20) the first time it is set, and - at most once per exe tick - announces it:
 * drops a pending contact message, plays the given quip (-1: none) and, without a quip, queues the delayed
 * objective message (the XA variant while the player radio is busy). Globals use the MAP names. */
void LevelObjectiveAdd(int32_t bit, int32_t quip)
{
    extern uint8_t *gObjectives;
    extern int32_t mLastTickAddedObjectives;
    extern uint8_t gAddingObjectiveViaQuip;
    extern uint8_t gPlayerRadioFlag;
    extern void LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(int32_t a);
    extern int32_t ObjectDoQuip(int32_t quip);
    extern void iLevelAddingObjectiveMsgDelayed(void);
    extern void iLevelAddingObjectiveMsgDelayedByXA(void);
    uint8_t *obj = gObjectives;
    uint32_t mask;
    int32_t r;
    int16_t q;

    if (obj == 0)
        return;
    mask = 1 << bit;
    if (((uint32_t *)obj)[3] & mask)
        return;
    ((uint32_t *)obj)[3] |= mask;
    ((uint32_t *)obj)[4] |= mask;
    ((uint32_t *)obj)[5] |= mask;
    if (mLastTickAddedObjectives == gExeTick)
        return;
    if (gAddingObjectiveViaQuip)
        LevelRemoveContactMeiXingMsgForAddingObjectiveMsg(0);
    gAddingObjectiveViaQuip = 0;
    q = quip;
    if (q != -1)
        r = ObjectDoQuip(q);
    else
        r = -1;
    if (r != -1) {
        gAddingObjectiveViaQuip = 1;
    } else if (gPlayerRadioFlag) {
        gAddingObjectiveViaQuip = 1;
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayedByXA, 1, 0);
    } else {
        SysExeTickQueueTimer((SfAddress)iLevelAddingObjectiveMsgDelayed, 1, 0);
    }
    mLastTickAddedObjectives = gExeTick;
}

extern uint32_t sf_level_menu_hog_header_word;
uint32_t LevelGetMenuHogHeader(void)
{
    return sf_level_menu_hog_header_word;
}

extern int16_t sf_level_death_land_selector;
int32_t LevelGetDeathLandDistance(void)
{
    int32_t selector = sf_level_death_land_selector;

    if (selector == 9)
        return 1024;
    if (selector == 17)
        return 2112;
    return 704;
}
