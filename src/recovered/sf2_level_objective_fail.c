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
