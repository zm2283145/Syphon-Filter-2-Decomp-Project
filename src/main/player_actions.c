#include "sf/recovered.h"

void PlayerChangeSniperWpnCAS(short id)
{
#define BIT_ARRAY_TEST(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        (bits_[word_] & mask_) != 0; \
    })

    extern int SniperSetMode(uint8_t *, unsigned char);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];

    if (BIT_ARRAY_TEST(*(uint32_t **)(gobj + 16), 9))
        SniperSetMode(gobj, 1);
}

/* PlayerReloadCAS: SYPHON.MAP name (ported from the SF3 main-a match) (PlayerChangeSniperWpnCAS area: PlayerReloadCAS, PlayerReinit;
 * 280 bytes in both games; SF2 retail differs from the prototype, placed positionally at the gap start). CAS callback for the reload animation of game object id: event 100 plays the reload
 * sound; otherwise (when SniperModeHasScope) it reloads the current weapon (+204 of the object info) and, if
 * that worked or the weapon is one of types 8/21/28, requests action 6 when the CAS state is 6 and then action 85
 * (types 8/21/28) or 62. */
void PlayerReloadCAS(int16_t id, int32_t event)
{
    extern uint8_t **gGobjArrayP __asm__("gGobjArray");
    extern void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty);

    extern uint8_t WeaponReload(uint8_t *gobj, int weapon);
    extern void CASRequestAction(int16_t id, int32_t action);
    uint8_t *gobj = gGobjArrayP[id];
    int32_t weapon = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
    uint8_t special;

    if (event == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
        return;
    }
    if ((uint8_t)SniperModeHasScope((const SfSniperOwner *)gobj)) {
        special = 0;
        if (weapon == 8 || weapon == 21 || weapon == 28)
            special = 1;
        if (WeaponReload(gobj, weapon) || special) {
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 12) + 344) + 56) == 6)
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            if (!special)
                CASRequestAction(*(int16_t *)(gobj + 2), 62);
            else
                CASRequestAction(*(int16_t *)(gobj + 2), 85);
        }
    }
}

/* sf_func_80040CBC: Level-start player loadout: copies two level values into the player record, picks the Gabe or Lian loadout row (always row 1 in multiplayer), adds up to five weapons with their ammo scaled by the weapon table, then selects the first weapon, sets its CAS type and refreshes the HUD; saves the preserved player state in single player. */
void sf_func_80040CBC(uint8_t *gobj) {
    extern uint8_t *gLevData2;
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void PlayerCASInit(uint8_t *gobj, int32_t type);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponReplace(uint8_t *gobj);
    extern void InterfaceWeaponChange(int32_t weapon);
    extern void SavePlayerPreserve(void);
    int32_t gabe;
    int32_t i;
    int32_t idx;
    int32_t weapon;
    int32_t count;
    uint8_t *slot;
    uint8_t *info;

    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[4] = ((uint16_t *)gLevData2)[23];
    ((uint16_t *)*(uint8_t **)(gobj + 0x18))[3] = ((uint16_t *)gLevData2)[24];
    if (gMultiPlayerFlag != 0) {
        gabe = 1;
    } else {
        gabe = iSaveBitArrayTest(gLevelIsGabe, gSysInfo[0]);
    }
    for (i = 0; (gLevData2 + (idx = i + gabe * 10))[0x15] != 0 && i < 10; i += 2) {
        int32_t w;
        int32_t ammo;
        int32_t total;
        slot = gLevData2 + (i + gabe * 10);
        w = slot[0x15];
        ammo = gWeaponPickupAmmo[w].ammo_00;
        count = slot[0x16];
        if (ammo != 0) {
            if (gWeaponPickupAmmo[w].clips_03 & 7) {
                total = ammo * count;
            } else {
                total = gWeaponPickupAmmo[w].pad_01[1] * count;
            }
        } else {
            total = count;
        }
        WeaponAdd(gobj, w, total);
    }
    { uint8_t *p = gLevData2 + gabe * 10; weapon = p[0x15]; }
    *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC) = weapon;
    info = *(uint8_t **)(gobj + 0x20);
    *(int32_t *)(info + 0xD4) = *(int32_t *)(info + 0xCC);
    PlayerCASInit(gobj, (*(uint32_t *)&gWeaponPickupAmmo[weapon] >> 27) & 7);
    WeaponSelect(gobj, weapon, 1);
    WeaponReplace(gobj);
    InterfaceWeaponChange(*(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xD8));
    if (gMultiPlayerFlag == 0) {
        SavePlayerPreserve();
    }
}

void PlayerConfirmOrders(void)
{
    extern void SysStopXA(void);
    extern unsigned char gPlayerRadioFlag;
    extern struct { short *gobj; char pad[0xdc]; char *camera; char pad2[0x478]; } gPlayerInfo[];
    char *camera;
    SysStopXA();
    if (gPlayerRadioFlag) {
        camera = gPlayerInfo[0].camera;
        SysPostMessage(42, 4, gPlayerInfo[0].gobj[1], gPlayerInfo[0].gobj[1], 0, 0, 0, 0);
        if (*(int *)(camera + 0x134) == 17) {
            short *gobj = GameCameraGetPrimaryGobj(camera);
            SysPostMessage(43, 4, gobj[1], gobj[1], 0, 0, 0, 0);
        }
    }
}

/* PlayerFailMission: SYPHON.MAP name. Empty in the retail build. */
void PlayerFailMission(void)
{
}

void PlayerRollSndCASAnimCB(void)
{
    extern void SysPlaySong(int, int, int, int);
    SysPlaySong(0, 7, 0, 0);
}

void PlayerExitSniperMode(void)
{
    extern struct { short *gobj; char pad[0x200]; int sniper; char pad2[0x354]; } gPlayerInfo[];
    extern void CASRequestAction(int, int);
    if (gPlayerInfo[0].sniper)
        CASRequestAction(gPlayerInfo[0].gobj[1], 14);
    if (gMultiPlayerFlag && gPlayerInfo[1].sniper)
        CASRequestAction(gPlayerInfo[1].gobj[1], 14);
}

/* PlayerRequestRadio: SYPHON.MAP name (port of SF3's match). Queues radio XA 'xa'; mode 1 / 0 make player 1 play the radio
 * action (98 / 92) and switch the weapon off through WeaponTaser (callee named by position in the MAP; SF3 port), any
 * other mode shows the contact message. */
void PlayerRequestRadio(int xa, int mode, int arg)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern void SysSoundQueueXA(int xa, int arg);
    extern void CASRequestAction_l(int id, int action) __asm__("CASRequestAction");
    extern void WeaponTaser(uint8_t *gobj, int on);
    extern void StringContactMeiXingMsg(void);
    uint8_t *gobj = gPlayerInfo_p[0];

    SysSoundQueueXA(xa, arg);
    if (mode == 1) {
        CASRequestAction_l(*(int16_t *)(gobj + 2), 98);
        WeaponTaser(gobj, 0);
    } else if (mode == 0) {
        CASRequestAction_l(*(int16_t *)(gobj + 2), 92);
        WeaponTaser(gobj, 0);
    } else {
        StringContactMeiXingMsg();
    }
}

/* WeaponFlameThrower: SYPHON.MAP name. Tells the flamethrower overlay (FlamethrowerActivate) the new state; turning it on
 * clears the player flag byte (gPlayerInfo+512), remembers the current weapon in wpnID (a function-local static of this
 * routine in the MAP), adds and selects weapon 31, resets the sniper mode and plays CAS actions 118/43; turning it off removes
 * the weapon, reselects the remembered one and plays action 118. Ported from the SF3 match (SF2: weapon 31, +204). */
void WeaponFlameThrower(uint8_t *gobj, uint8_t on)
{
    extern uint8_t gPlayerInfo[];
    extern int32_t wpnID;
    extern void FlamethrowerActivate(int on);
    extern void WeaponAdd(uint8_t *gobj, int weapon, int flag);
    extern void WeaponRemove(uint8_t *gobj, int weapon);
    extern void WeaponSelect(uint8_t *gobj, int weapon, int quiet);
    extern void SniperSetMode(uint8_t *gobj, int mode);
    extern void CASRequestAction(int id, int action);
    int cur;

    FlamethrowerActivate(on);
    if (on) {
        gPlayerInfo[512] = 0;
        cur = *(int32_t *)(*(uint8_t **)(gobj + 32) + 204);
        if (cur == 31)
            return;
        wpnID = cur;
        WeaponAdd(gobj, 31, 0);
        WeaponSelect(gobj, 31, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 1);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
        CASRequestAction(*(int16_t *)(gobj + 2), 43);
    } else {
        gPlayerInfo[512] = 1;
        if (*(int32_t *)(*(uint8_t **)(gobj + 32) + 204) != 31)
            return;
        WeaponRemove(gobj, 31);
        WeaponSelect(gobj, wpnID, 0);
        SniperSetMode(gobj, 0);
        SniperSetMode(gobj, 0);
        CASRequestAction(*(int16_t *)(gobj + 2), 118);
    }
}

void PlayerBeatCASAnimCB(int id)
{
    extern short gSysInfo[];
    extern void SysPlaySong(int, int, SfAddress, int);
    extern void CASRequestAction(int, int);
    if (gSysInfo[0] == 14)
        SysPlaySong(0, 32, gGobjArray[(short)id], 0);
    CASRequestAction(*(int *)(gameObjectsInfo + (short)id * 76 + 0x30), 138);
    CASRequestAction((short)id, 141);
}

void PlayerPeekCASAnimCB(short id)
{
    struct vec4 { int x, y, z, w; };
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void EGSMathINT_VectorClipToLength(struct vec4 *, int, struct vec4 *);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    struct vec4 pos;
    struct vec4 d;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj) {
        pos = **(struct vec4 **)(gobj + 12);
        d.x = *(int *)(*(uint8_t **)(gobj + 32) + 1328) - pos.x;
        d.y = *(int *)(*(uint8_t **)(gobj + 32) + 1332) - pos.y;
        d.z = *(int *)(*(uint8_t **)(gobj + 32) + 1336) - pos.z;
        EGSMathINT_VectorClipToLength(&d, 12, &d);
        pos.x += d.x;
        pos.y += d.y;
        pos.z += d.z;
        *(struct vec4 *)(*(uint8_t **)(gobj + 12) + 64) = pos;
    }
}

/* SYPHON.MAP ParachuteCAS (anchor delta 0x1258, 96 bytes in both builds). */
void ParachuteCAS(int16_t gobjId, int32_t event)
{
    extern int32_t D_8011F6EC;
    if (event == 0x72) {
        SysPostMessage(0x10, 5, gobjId, D_8011F6EC, 0, 0, 0, 0);
    } else if (event == 0x73) {
        SysPostMessage(0x11, 5, gobjId, D_8011F6EC, 0, 0, 0, 0);
    }
}

extern uint8_t sf3_player_no_fall_flag;
void PlayerClearNoFallFlag(void)
{
    sf3_player_no_fall_flag = 0;
}

/* GameCamDeathViewCASAnimCB: player death-animation callback (single player only): sets interface mode 10 unless anim 20, takes a randomised side-on direction from the player facing, and picks the death camtroller - fixed position 320 units back along it (anims 16-19, 77, 81 on a coin flip), circle (16-21), freeze (142) - unless the controller state is 4-5; anim 96 also clears the camera collision; stops a playing XA */
void GameCamDeathViewCASAnimCB(int16_t id, uint32_t anim, int32_t flag)
{
    typedef struct { int32_t x, y, z, pad; } DeathVec;
    extern uint8_t **death_gobjs[] __asm__("gGobjArray");
    extern uint8_t *death_p1[] __asm__("gPlayerInfo");
    extern uint8_t *death_p2[] __asm__("sf_gPlayer2Info");
    extern uint8_t death_multi[] __asm__("gMultiPlayerFlag");
    extern int rand(void);
    extern void sf_func_8003B5FC(int16_t id, int32_t anim, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFixedPosition(uint8_t *gobj, int32_t a1, DeathVec *eye, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathFreeze(uint8_t *gobj, int32_t a1, int32_t a2, uint8_t *cam, int32_t flag);
    extern void JoystickSetCamtrollerModeDeathCircle(uint8_t *gobj, int32_t a1, int32_t flag);
    extern void SysStopXA(void);
    uint8_t *gobj;
    uint8_t *pi;
    uint8_t *camera;
    uint8_t *ctl;
    uint8_t *cam;
    DeathVec pos;
    DeathVec dir;
    DeathVec eye;
    DeathVec side;
    DeathVec *eyep;
    int32_t view;
    int32_t freeze;
    int16_t *m;

    eyep = 0;
    freeze = 0;
    gobj = death_gobjs[0][id];
    pi = *(uint8_t **)(gobj + 0x20);
    camera = *(uint8_t **)(pi + 0xE0);
    ctl = *(uint8_t **)(pi + 0xDC);
    cam = pi + 0xE4;
    if (gobj != death_p1[0] && gobj != death_p2[0]) {
        return;
    }
    if (death_multi[0] != 0) {
        return;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 15) < 2) {
        return;
    }
    if (anim != 20) {
        InterfaceSetMode(*(int32_t *)(pi + 0xD8), 10);
    }
    pos = **(DeathVec **)(gobj + 12);
    m = *(int16_t **)(*(uint8_t **)(gobj + 8) + 12);
    dir.x = m[2];
    dir.y = m[5];
    dir.z = m[8];
    dir.y = -dir.y;
    if (anim == 18 && (rand() & 1)) {
        dir.x = -dir.x;
        dir.y = dir.y;
        dir.z = -dir.z;
    }
    side.x = dir.z / 2;
    side.y = 0;
    side.z = -dir.x / 2;
    if (rand() & 1) {
        dir.x = dir.x + side.x;
        dir.y = dir.y + side.y;
        dir.z = dir.z + side.z;
    } else {
        dir.x = dir.x - side.x;
        dir.y = dir.y - side.y;
        dir.z = dir.z - side.z;
    }
    GTEMath_VectorNormal((uint32_t *)&dir, (uint32_t *)&dir);
    switch (anim) {
    case 96:
        view = 15;
        break;
    case 16:
    case 17:
    case 18:
    case 19:
    case 77:
    case 81:
        if ((rand() & 1) || anim == 96) {
            view = 15;
            freeze = 1;
            if (anim == 96) {
                eye.x = EGSMathFIXMul(dir.x, 0);
                eye.y = EGSMathFIXMul(dir.y, 0);
                eye.z = EGSMathFIXMul(dir.z, 0);
            } else {
                eye.x = EGSMathFIXMul(dir.x, 320);
                eye.y = EGSMathFIXMul(dir.y, 320);
                eye.z = EGSMathFIXMul(dir.z, 320);
            }
            eye.x += pos.x;
            eye.y += pos.y;
            eye.z += pos.z;
            if (anim == 96) {
                eye.y += 624;
            }
            eyep = &eye;
        } else {
            view = 16;
        }
        break;
    case 20:
        view = 16;
        break;
    case 21:
        sf_func_8003B5FC(id, 21, flag);
        view = 16;
        break;
    case 142:
        view = 14;
        break;
    }
    if ((uint32_t)(*(int32_t *)(ctl + 0x1D8) - 4) >= 2) {
        switch (view) {
        case 14:
            JoystickSetCamtrollerModeDeathFreeze(gobj, 1, 0, cam, freeze);
            break;
        case 15:
            JoystickSetCamtrollerModeDeathFixedPosition(gobj, 1, eyep, cam, freeze);
            break;
        case 16:
            JoystickSetCamtrollerModeDeathCircle(gobj, 1, freeze);
            break;
        }
    }
    if (anim == 96) {
        GameCameraSetCollision(camera, 0);
    }
    if (SysSoundIsXAPlaying() & 0xFF) {
        SysStopXA();
    }
}

void iParachuteIncreasePlayerCollisionRadiusWhileAttached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e) * 2, *(short *)(gLevData + 0x50) * 2);
    ((void (*)(int))EGSDisplaySetCollideY)((short)(gLevDataCollideY * 2));
}

void iParachuteRevertPlayerCollisionRadiusAfterDetached(void)
{
    extern char *gLevData;
    extern short gLevDataCollideY;
    EGSDisplaySetCollideXZ(*(short *)(gLevData + 0x4e), *(short *)(gLevData + 0x50));
    ((void (*)(int))EGSDisplaySetCollideY)(gLevDataCollideY);
}

void sf_func_80041920(uint8_t *gobj) {
    extern void iParachuteIncreasePlayerCollisionRadiusWhileAttached(uint8_t *);
    extern void iParachuteRevertPlayerCollisionRadiusAfterDetached(uint8_t *);
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    uint8_t *g = gobj;

    if (BFT(*(uint8_t **)(gobj + 0x10), 0x22)) {
        iParachuteIncreasePlayerCollisionRadiusWhileAttached(gobj);
        EGSDisplayQueueInterrupt((SfAddress)sf_func_80041920, 1, (uint32_t)gobj);
    } else {
        iParachuteRevertPlayerCollisionRadiusAfterDetached(g);
    }
}

/* MultiPlayerLensFlare: SYPHON.MAP name. Adds (on == 1) or removes a lens-flare light source on player 1's camera and,
 * in multiplayer, on player 2's camera (gPlayerInfo + 0x55C). gPlayerInfoP2 is a second local name for gPlayerInfo
 * (same symbol) so the player-2 access is addressed on its own, as in retail. */
void MultiPlayerLensFlare(void *source, uint8_t on, int32_t offset, int32_t flag, uint8_t occlude)
{
    typedef struct {
        void *source;
        int16_t offset;
        int16_t unknown_06;
        int32_t id : 16;
        uint32_t flag : 1;
        uint32_t unknown_bit17 : 1;
        uint32_t unknown_bit18 : 1;
        uint32_t occlude : 1;
    } SfLensFlareSource;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gPlayerInfoP2[] __asm__("gPlayerInfo");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void EGSLensFlareAddLightSourceToCamera(void *camera, void *light);
    extern void EGSLensFlareRemoveLightSourceFromCamera(void *camera, void *light);
    SfLensFlareSource light;
    SfLensFlareSource *p;

    if (on == 1) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = -1;
        light.flag = flag;
        light.unknown_bit17 = 0;
        light.unknown_bit18 = 0;
        light.occlude = occlude;
        p = &light;
        EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfo + 0xE0), p);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), p);
    } else {
        EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfo + 0xE0), source);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), source);
    }
}

/* MultiPlayerIRLensFlare: SYPHON.MAP name. Infrared variant of MultiPlayerLensFlare (SF3 main-a port): adds (on != 0) a
 * lens-flare source with the caller's id and flag bits 16-18 set to player 1's camera and, in multiplayer, player 2's
 * camera (gPlayerInfo + 0x55C, camera pointer +0xE0), or removes it. */
void MultiPlayerIRLensFlare(void *source, uint8_t on, int32_t offset, int32_t id)
{
    typedef struct {
        void *source;
        int16_t offset;
        int16_t unknown_06;
        int32_t id : 16;
        uint32_t flag : 1;
        uint32_t unknown_bit17 : 1;
        uint32_t unknown_bit18 : 1;
        uint32_t occlude : 1;
    } SfLensFlareSource;
    extern uint8_t gPlayerInfo[];
    extern uint8_t gPlayerInfoP2[] __asm__("gPlayerInfo");
    extern uint8_t gMultiPlayerFlagFar[] __asm__("gMultiPlayerFlag");
    extern void EGSLensFlareAddLightSourceToCamera(void *camera, void *light);
    extern void EGSLensFlareRemoveLightSourceFromCamera(void *camera, void *light);
    SfLensFlareSource light;
    SfLensFlareSource *p;
    int32_t set = 1; /* flag bits are stored from a variable: retail clears each bit before setting it */

    if (on) {
        light.source = source;
        light.offset = offset;
        light.unknown_06 = 0;
        light.id = id;
        light.flag = set;
        light.unknown_bit17 = set;
        light.unknown_bit18 = set;
        light.occlude = 0;
        p = &light;
        EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfo + 0xE0), p);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareAddLightSourceToCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), p);
    } else {
        EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfo + 0xE0), source);
        if (gMultiPlayerFlagFar[0])
            EGSLensFlareRemoveLightSourceFromCamera(**(void ***)(gPlayerInfoP2 + 0x55C + 0xE0), source);
    }
}

/* PlayerGetJoystickFromGameCamera: SYPHON.MAP name (port of SF3's match; SF2 records are 1372 bytes with the camera at
 * +224 and the joystick at +220). Returns the joystick of the player whose game camera is 'camera', else 0. */
int PlayerGetJoystickFromGameCamera(void *camera)
{
    typedef struct { uint8_t pad0[220]; int32_t joystick; void *camera; uint8_t pad228[1144]; } PlayerInfo;
    extern PlayerInfo gPlayerInfo_v[] __asm__("gPlayerInfo");
    int i;

    for (i = 0; i < 2; i++) {
        if (gPlayerInfo_v[i].camera == camera)
            return gPlayerInfo_v[i].joystick;
    }
    return 0;
}

/* PlayerResetWeaponMode: SF3 guessed name, retail-only after PlayerGetJoystickFromGameCamera.
 * Outside multiplayer, takes player 0's object out of the paused mode. Referenced by address
 * (lui/addiu at 0x8006A38C). Ported from the SF3 decomp. */
void PlayerResetWeaponMode(void)
{
    typedef struct { SfAddress gobj; } SfPlayerInfoHead;
    extern SfPlayerInfoHead gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag;

    if (!gMultiPlayerFlag) {
        sf2_pause_object_mode(gPlayerInfo[0].gobj, 0);
    }
}
