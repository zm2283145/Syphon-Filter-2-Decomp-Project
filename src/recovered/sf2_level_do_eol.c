#include "sf/recovered.h"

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