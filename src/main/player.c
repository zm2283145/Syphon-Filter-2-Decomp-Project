#include "sf/recovered.h"

void PlayerCASInit(uint8_t *gobj, int mode)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *gCASActionData;
    extern uint8_t *gCASAnimDataList[];
    extern void CASInit(int, uint8_t *, uint8_t *, int);
    extern void CASReset(int);
    if (!*(uint8_t **)(gobj + 16))
        CASInit(*(short *)(gobj + 2), gCASActionData, gCASAnimDataList[0], 20);
    else
        CASReset(*(short *)(gobj + 2));
    (*(uint8_t **)(gobj + 16))[12] = 1;
    if (mode == 2)
        (*(uint8_t **)(gobj + 16))[13] = 3;
    else if (mode == 1 || mode == 4
             || (mode == 0 && gobj != gPlayerInfo[0].gobj && gobj != gPlayerInfo[1].gobj
                 && (*(int *)(*(uint8_t **)(gobj + 28) + 4) & 0x8000)))
        (*(uint8_t **)(gobj + 16))[13] = 2;
    else if (mode == 0)
        (*(uint8_t **)(gobj + 16))[13] = 1;
}

void NPCActionDoneCAS(short id, int action)
{
    char *npc = *(char **)(gGobjArray[id] + 0x1c);
    if (npc && (*(int *)npc & 0x80)) {
        char *info = *(char **)(npc + 8);
        if (*(int *)(info + 0x30) == action || action == 51)
            *(int *)(info + 0x30) = 0;
    }
}

int PlayerCleanupBeforeNastiness(char *gobj)
{
    extern void InterfaceWeaponSelect(int, int, int);
    InterfaceWeaponSelect(*(int *)(*(char **)(gobj + 0x20) + 0xd8), 0, 0);
    return 1;
}

void sf_func_8003A478(uint8_t *gobj) {
    extern uint32_t gLevelIsGabe[];
    extern int16_t gSysInfo[];
    extern uint8_t *gPlayerInfo[];
    extern uint8_t mpFlag[] __asm__("gMultiPlayerFlag");
    extern void CASRequestAction(int32_t, int32_t);
    extern char D_8011F0CC[8];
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
    if (mpFlag[0]) {
        char *name = *(char **)(*(uint8_t **)(gobj + 0x20) + 0x52C);
        if ((*(int32_t *)(name + 8) & 0x1000) && strcmp(name, D_8011F0CC)) {
            CASRequestAction(*(int16_t *)(gobj + 2), 0x5A);
            return;
        }
        if (mpFlag[0]) {
            return;
        }
    }
    if (!BFT(gLevelIsGabe, gSysInfo[0])) {
        CASRequestAction(*(int16_t *)(gPlayerInfo[0] + 2), 0x5A);
    }
}

/* PLAYERObjDispatch (SF2 0x8003A568, 4244 bytes + its 45-entry message jump table at 0x80109E88; SYPHON.MAP name,
 * prototype 0x8003A654, 4252 B): the player object's message handler (create, per-frame update, sniper/scope, use items,
 * shoot, death, fire damage, elevator ride, radio/cutscene modes, multiplayer bookkeeping). Fresh C with SF1's matched
 * PLAYERObjDispatch (UnfilteredSyphon player.c, used with the author's permission) as orientation; SF2 adds the multiplayer
 * paths and the camtroller modes. FORCED MATCH (4 constructs, marked FORCED below and listed in forced_match): one-field struct
 * views PoAnim (anim->frame) and PoPl (player +0x34) used beside the byte-offset access of the same objects, rand() % 5 spelled
 * out as r - r / 5 * 5, and the single-use temporary shortTicks; each only steers scheduling or register choice. Ordinary
 * typed access: the per-player stats bit is a 1-bit field written through an array
 * index that is a nested ?: (gcc folds the index into each arm, which is retail's 0 / 0x44 / 0x1FFFFFBC offsets); rand() % 5
 * is spelled out as r - r / 5 * 5 (as SF1); the anim frame and the player's +0x34 word are read through struct views. */

/* PLAYERObjDispatch: player object message handler */
typedef struct PoVec { int32_t x, y, z, pad; } PoVec; typedef struct PoPl { uint8_t pad00[0x34]; uint32_t f34; } PoPl; typedef struct PoAnim { uint8_t pad00[12]; uint8_t *frame; } PoAnim; typedef struct PoMsg { uint16_t id; uint16_t pad02; int32_t from; int32_t to; } PoMsg; typedef struct PoWpn { uint8_t pad00[12]; uint32_t w12; uint8_t pad10[20]; } PoWpn; typedef struct PoStat { uint32_t lo : 8; uint32_t on : 1; uint32_t hi : 23; uint8_t pad04[64]; } PoStat; typedef struct PoGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; uint8_t *anim; uint8_t *move; uint32_t *bits; uint8_t pad14[4]; int16_t *health; uint8_t pad1c[4]; uint8_t *player; } PoGobj; extern PoGobj **poGobjs __asm__("gGobjArray"); extern PoGobj *poP1 __asm__("gPlayerInfo"); extern PoGobj *poP2 __asm__("sf_gPlayer2Info"); extern uint8_t *poObjInfo __asm__("gameObjectsInfo"); extern PoWpn poWpn[] __asm__("gWeaponInfo"); extern PoStat D_8012A4C0[]; extern int32_t D_8011F0D4, D_8011F5F4, D_8011F5FC, D_8011F600; extern uint32_t poTick __asm__("gSystemTick"); extern int32_t poState __asm__("gSystemState"); extern uint8_t gMultiPlayerFlag; extern int16_t particleTaserState; extern uint8_t D_8011F68C; extern uint8_t gNotKilledByMovingObject; extern uint8_t *sf_level_serial_8012099c; extern int16_t D_80120AA2; extern uint8_t D_8011F6CC; extern uint8_t gPlayerRadioFlag; extern PoVec D_80109E28, D_80109E38; extern void func_80163D98(PoGobj *gobj, uint8_t **frame, uint8_t *move); extern void TargetInitGobj(PoGobj *gobj, void *a, int32_t b); extern void PlayerCASInit(PoGobj *gobj, int32_t hold); extern void CASRequestAction(int32_t id, int32_t action); extern void func_8003A478(PoGobj *gobj); extern void SysSoundUpdate(PoGobj *gobj); extern void func_8014BA1C(PoGobj *gobj, int32_t a); extern uint8_t *WeaponGetAnim(PoGobj *gobj); extern void ssModelOp(int32_t a, int32_t b); extern void poVibrate(int32_t a, int32_t b, int32_t c, int32_t d) __asm__("EGSDeviceControllerVibrate"); extern void AnimateGobj(PoGobj *gobj, int32_t a, int32_t b); extern void JoystickSetCamtrollerModeTarget(PoGobj *gobj, int32_t a, int32_t b, int32_t c); extern void SniperSetMode(PoGobj *gobj, int32_t mode); extern void UseItemAdd(int32_t id, int32_t from, int32_t msg); extern void UseItemRelease(int32_t id, int32_t from); extern void func_8003EC88(PoGobj *gobj, int32_t action); extern void LevelGameOver(int32_t a); extern uint8_t func_8014C49C(PoGobj *gobj); extern int rand(void); extern void NPCPutFireOnNPCMove(int32_t id); extern void NPCPutFireOnNPCShow(int32_t id); extern void poDamage(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind) __asm__("DamageGOBJ"); extern void InterfaceWeaponSelect(uint8_t *iface, int32_t a, int32_t b); extern void LevelGameOverMsg(void); extern void JoystickSetCamtrollerModeElevator(PoGobj *gobj, int32_t a, int32_t b); extern void PlayerCleanupBeforeNastiness(PoGobj *gobj); extern void JoystickSetCamtrollerModeRadio(PoGobj *gobj, int32_t a, int32_t b); extern void CameraSetTarget(uint8_t *cam, uint8_t *target); extern void SysSoundPlayQueuedXA(int32_t a, int32_t id); extern void JoystickCameraRequestGetBehind(PoGobj *gobj); extern void UseGetFirstObjIDMsgID(int32_t id, int32_t *a, int32_t *b); static inline int32_t PoBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline int32_t PoNoAim(PoGobj *g) { int32_t w; if (g == poP1 || g == poP2) w = *(int32_t *)(g->player + 0xcc); else w = *(uint16_t *)(poObjInfo + g->id * 76 + 36) & 0x3f; return w == 0 || (uint32_t)(w - 19) < 2 || (uint8_t)poWpn[w].w12 == 0 || (uint32_t)(w - 22) < 2; } void PLAYERObjDispatch(PoMsg *msg)
{
    /* FORCED: one_field_struct_view (PoAnim, PoPl), spelled_out_modulo (r - r / 5 * 5), single_use_temporary (shortTicks) */
#define PO_HOLD(w) ((poWpn[w].w12 >> 27) & 7)
#define PO_PIDX(g) ((g) == poP1 ? 0 : ((g) == poP2 ? 1 : -1))
    PoGobj *gobj = poGobjs[msg->to];
    uint8_t *frame = 0;
    uint8_t *move;
    uint8_t *sh;
    uint8_t *cam;
    int32_t port;

    frame = ((PoAnim *)gobj->anim)->frame; /* FORCED: one_field_struct_view - lets sched load the frame before the dead frame = 0 store */
    move = gobj->move;
    cam = 0;
    sh = 0;
    if (gobj->player) {
        cam = *(uint8_t **)(gobj->player + 0xe0);
        sh = gobj->player + 0x3c;
    }
    switch (msg->id) {
    case 2: {
        uint8_t *pl;

        func_80163D98(gobj, &frame, move);
        pl = gobj->player;
        D_8011F0D4 = 0;
        D_8011F5F4 = 0;
        D_8011F5FC = 0;
        D_8011F600 = 0;
        TargetInitGobj(gobj, 0, 1);
        gobj->player[0x548] = 0;
        PlayerCASInit(gobj, PO_HOLD(*(int32_t *)(pl + 0xcc)));
        CASRequestAction(gobj->id, 2);
        func_8003A478(gobj);
        SysPostMessage(9, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    }
    case 9:
        SysSoundUpdate(gobj);
        CASRequestAction(gobj->id, 3);
        if (gMultiPlayerFlag) {
            if (poTick - D_8011F5FC >= 901) {
                D_8011F5FC = poTick;
                func_8014BA1C(gobj, 10);
            }
            if (*(int32_t *)(*(uint8_t **)(gobj->player + 0xd8) + 0x64) == 1)
                D_8012A4C0[PO_PIDX(gobj)].on = 1;
        } else if (gobj->health[4] <= 0) {
            uint8_t *w = WeaponGetAnim(gobj);

            gobj->anim[8] &= ~8;
            if (w)
                w[8] &= ~8;
            ssModelOp(5, 0);
        }
        if (D_8011F0D4) {
            if (particleTaserState)
                sf2_pause_object_mode((SfAddress)gobj, 0);
            D_8011F0D4 = 1;
            poVibrate(1, 0, 80, 1);
        }
        AnimateGobj(gobj, 1, 0);
        if (PoBit(gobj->bits, 20) && PoBit(gobj->bits, 1))
            gobj->anim[11] |= 1;
        else
            gobj->anim[11] &= ~1;
        if (WeaponGetAnim(gobj)) {
            if ((gobj->bits[2] & 0x100) && (PO_HOLD(*(int32_t *)(sh + 0x90)) != 2 || *(int32_t *)(*(uint8_t **)(gobj->player + 0xe0) + 0x134) == 0))
                WeaponGetAnim(gobj)[8] |= 8;
            else
                WeaponGetAnim(gobj)[8] &= ~8;
        }
        SysPostMessage(9, 2, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 10:
        if (gobj->health[4] <= 0)
            break;
        if (PoBit(gobj->bits, 4) && !particleTaserState && poState == 0 && gobj->player[0x200]) {
            gobj->player[0x548] = 0;
            CASRequestAction(gobj->id, 13);
            if (!PoNoAim(gobj))
                CASRequestAction(gobj->id, 0x2b);
            JoystickSetCamtrollerModeTarget(gobj, 0, 0, 0);
            SniperSetMode(gobj, 1);
        } else if (!PoBit(gobj->bits, 4) && *(int32_t *)(gobj->player + 0xcc) != 31) {
            SniperSetMode(gobj, 0);
            CASRequestAction(gobj->id, 0x2d);
        }
        break;
    case 28:
        if (!gMultiPlayerFlag && PoBit(gobj->bits, 25) && !PoNoAim(gobj))
            CASRequestAction(gobj->id, 0x2b);
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 27:
    case 33:
    case 34:
    case 46:
        if (msg->from != poP1->id && !(gMultiPlayerFlag && msg->from == poP2->id))
            UseItemAdd(gobj->id, msg->from, msg->id);
        break;
    case 23:
        UseItemRelease(gobj->id, msg->from);
        break;
    case 6:
        func_8003EC88(gobj, 6);
        break;
    case 7:
        func_8003EC88(gobj, 7);
        break;
    case 30:
        if (!gMultiPlayerFlag)
            LevelGameOver(-1);
        else if (!func_8014C49C(gobj))
            SysPostMessage(30, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        break;
    case 12: {
        int32_t rumble, ticks, shortTicks, r;

        rumble = 0xe1;
        r = rand();
        ticks = r - r / 5 * 5; /* FORCED: spelled_out_modulo - 'rand() % 5' gives other registers */
        shortTicks = ticks + 5; /* FORCED: single_use_temporary - fixes the health-load schedule */
        if (gobj->health[6] < 50)
            rumble = 0x7f;
        port = (gobj != poP1) * 4;
        poVibrate(0, port, 1, (uint8_t)shortTicks);
        poVibrate(1, port, rumble, (uint8_t)(ticks + 10));
        if (msg->from != 0xFFFE && !gMultiPlayerFlag && msg->from == 666) {
            if (D_8011F68C == 2) {
                NPCPutFireOnNPCMove(gobj->id);
                if (PoBit(gobj->bits, 10)) {
                    SysPostMessage(12, 4, msg->from, gobj->id, 0, 0, 0, 0);
                    if (gobj->health[3])
                        poDamage(-1, -1, gobj->id, 30, 0x4d);
                    else
                        poDamage(-1, -1, gobj->id, 30, 0x11);
                } else {
                    D_8011F68C = 0;
                }
            } else {
                SysPostMessage(12, 4, msg->from, gobj->id, 0, 0, 0, 0);
                if (!D_8011F68C) {
                    NPCPutFireOnNPCShow(gobj->id);
                    D_8011F68C = 1;
                }
                if (gNotKilledByMovingObject) {
                    if (!PoBit(gobj->bits, 10))
                        poDamage(-1, -1, gobj->id, 60, 0x4d);
                    else
                        D_8011F68C = 2;
                }
                NPCPutFireOnNPCMove(gobj->id);
            }
        }
        if (gobj->health[4] <= 0) {
            (*(uint8_t **)(gobj->player + 0xdc))[0x15] = 1;
            InterfaceWeaponSelect(*(uint8_t **)(gobj->player + 0xd8), 0, 0);
            sf2_pause_object_mode((SfAddress)gobj, 0);
            LevelGameOverMsg();
        }
        break;
    }
    case 35:
        if (msg->from != -1 && poGobjs[msg->from]) {
            uint8_t *anim = poGobjs[msg->from]->anim;

            if (anim == sf_level_serial_8012099c)
                D_80120AA2 = 20;
            else
                anim[0x16] = 20;
        }
        if (*(int32_t *)(gobj->player + 0x204))
            CASRequestAction(gobj->id, 14);
        CASRequestAction(gobj->id, 6);
        JoystickSetCamtrollerModeElevator(gobj, 1, 0);
        poVibrate(0, 0, 1, 3);
        D_8011F0D4 = 1;
        D_8011F6CC = 1;
        break;
    case 36:
        if (msg->from != -1 && poGobjs[msg->from]) {
            uint8_t *anim = poGobjs[msg->from]->anim;

            if (anim == sf_level_serial_8012099c)
                D_80120AA2 = 0;
            else
                anim[0x16] = 0;
        }
        JoystickSetCamtrollerModeElevator(gobj, 0, 0);
        poVibrate(1, 0, 1, 3);
        D_8011F0D4 = 0;
        D_8011F6CC = 0;
        break;
    case 38: {
        uint8_t *pl = gobj->player;

        if (*(int32_t *)(pl + 0x204) || PoBit(gobj->bits, 12))
            break;
        if (((uint8_t *)gobj->bits)[12] == 4 || ((uint8_t *)gobj->bits)[12] == 10)
            break;
        if (*(int32_t *)(*(uint8_t **)(pl + 0xe0) + 0x134) == 17)
            break;
        if (*(int32_t *)(*(uint8_t **)(pl + 0xd8) + 0x64) != 1)
            break;
        if (particleTaserState)
            sf2_pause_object_mode((SfAddress)gobj, 0);
        CASRequestAction(gobj->id, 0x2e);
        break;
    }
    case 41:
        if (D_8011F68C)
            break;
        PlayerCleanupBeforeNastiness(gobj);
        if (*(int32_t *)(gobj->player + 0x204))
            CASRequestAction(gobj->id, 14);
        gobj->player[0x548] = 0;
        JoystickSetCamtrollerModeTarget(gobj, 0, 0, 0);
        JoystickSetCamtrollerModeRadio(gobj, 1, 0);
        if (*(int32_t *)(*(uint8_t **)(gobj->player + 0xdc) + 0x1d8) == 14) {
            PoVec a = D_80109E28;
            PoVec b = D_80109E38;

            *(PoVec *)(cam + 0xb0) = a;
            *(PoVec *)(cam + 0xc4) = b;
            cam[0xd4] = 1;
            CameraSetTarget(*(uint8_t **)(cam + 0xa4) + 0xa20, cam + 0xa8);
            *(int32_t *)(cam + 0xb0) = 0x120;
            cam[0xd4] = 1;
            CameraSetTarget(*(uint8_t **)(cam + 0xa4) + 0x798, cam + 0xa8);
            InterfaceSetMode(*(uint32_t *)(gobj->player + 0xd8), 10);
        }
        sf2_pause_object_mode((SfAddress)poP1, 0);
        SysSoundPlayQueuedXA(0x2a, gobj->id);
        *(uint32_t *)(gobj->player + 0x10) |= 4;
        gPlayerRadioFlag = 1;
        ((PoPl *)gobj->player)->f34 |= 1; /* FORCED: one_field_struct_view - lets sched hoist the load above the radio-flag store */
        break;
    case 42:
        PlayerCleanupBeforeNastiness(gobj);
        if (*(int32_t *)(*(uint8_t **)(gobj->player + 0xe0) + 0x134) != 17)
            InterfaceSetMode(*(uint32_t *)(gobj->player + 0xd8), 1);
        JoystickSetCamtrollerModeRadio(gobj, 0, 1);
        JoystickCameraRequestGetBehind(gobj);
        (*(uint8_t **)(gobj->player + 0xdc))[0x14] = 0;
        if (PoBit(gobj->bits, 31))
            CASRequestAction(gobj->id, 0x63);
        else
            CASRequestAction(gobj->id, 0x5d);
        gPlayerRadioFlag = 0;
        break;
    case 44:
        CASRequestAction(gobj->id, 0x7d);
        break;
    case 45:
        CASRequestAction(gobj->id, 0x7e);
        break;
    case 15: {
        int32_t a, b;

        UseGetFirstObjIDMsgID(gobj->id, &a, &b);
        if (a && *(int32_t *)(sh + 0x94))
            CASRequestAction(gobj->id, 0x84);
        break;
    }
    }
}

void sf_func_8003B5FC(int16_t id) {
    typedef struct { int32_t w[4]; } FootPos;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern int16_t gSysInfo;
    extern uint8_t *gLevData2;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F828;
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void EGSDisplayRegisterFootprint(uint8_t *, uint8_t *, FootPos *);
    uint8_t *gobj;
    FootPos pos;
    uint8_t deep;
    void *face;
    int32_t cls;
    int32_t pad;

    gobj = (uint8_t *)gGobjArray[id];
    pos = *(FootPos *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x88);
    deep = 0;
    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        face = CollisionGobjGetFaceBelow(gobj);
        if (face != 0) {
            cls = CollisionAnimFaceGetTextureClass(face);
            SysPlaySong(0, ((uint8_t *)&gSysInfo)[cls + 0x68] + 2, gobj, 0);
            if ((cls == 3 || cls == 0x13) && gSysInfo == 8) {
                deep = 1;
            } else if (D_8011F6B0 != -1 && (cls == 0x12 || D_8011F828 == 1)) {
                SysPostMessage(0x18, 4, 1, D_8011F6B0, 0, 0, 0, 0);
            }
        } else if (D_8011F6B0 != -1 && D_8011F828 == 1) {
            SysPostMessage(0x18, 4, 1, D_8011F6B0, 0, 0, 0, 0);
        }
        pad = (gobj != gPlayerInfo) * 4;
        if (*(*(uint8_t **)(gobj + 0x10) + 0xC) == 6) {
            EGSDeviceControllerVibrate(0, pad, 1, 3);
        }
        EGSDeviceControllerVibrate(1, pad, 200, 3);
    } else {
        SysPlaySong(0, ((uint8_t *)&gSysInfo)[gLevData2[0x13] + 0x68] + 2, gobj, 0);
    }
    if (deep || D_8011F828 == 2) {
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x1C), SpriteFootFxTextureGet(0), &pos);
        EGSDisplayRegisterFootprint(*(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 4), SpriteFootFxTextureGet(1), &pos);
    }
}

void sf_func_8003B85C(int16_t idx, int32_t unused1, int32_t unused2, uint8_t right) {
    typedef struct {
        int32_t w[4];
    } SfFootPos;
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern int16_t gSysInfo[];
    extern uint8_t AirbasexLeafActive;
    extern int16_t D_8011F6B0;
    extern uint8_t D_8011F828;
    extern uint8_t *gLevData2;
    extern uint8_t D_8012B094[];
    extern void *CollisionGobjGetFaceBelow(uint8_t *);
    extern int32_t CollisionAnimFaceGetTextureClass(void *);
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysSoundGetSongVolPan(int32_t, int32_t, uint8_t *, int16_t *, int16_t *);
    extern void SysSoundPlaySongVolPan(int32_t, int32_t, int32_t, int32_t);
    extern void EGSDisplayRegisterFootprint(int32_t, uint8_t *, SfFootPos *);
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
    uint8_t *g;
    void *face;
    int32_t cls;
    int32_t song;
    uint8_t fx;
    int16_t vol;
    int16_t pan;
    int32_t tex;

    g = (uint8_t *)gGobjArray[idx];
    fx = 0;
    if (!(*(int32_t *)(*(uint8_t **)(g + 0xC) + 0x154) & 2)) {
        return;
    }
    if (g == gPlayerInfo[0] || g == sf_gPlayer2Info[0]) {
        face = CollisionGobjGetFaceBelow(g);
        if (face) {
            uint8_t *bits;
            cls = CollisionAnimFaceGetTextureClass(face);
            bits = *(uint8_t **)(g + 0x10);
            if (!BFT(bits, 0x14)) {
                if (!AirbasexLeafActive) {
                    if (!BFT(bits, 0x24)) {
                        song = D_8012B094[cls] + (right != 0);
                    } else {
                        song = right ? 0x2B : 0x2A;
                    }
                } else {
                    song = right ? 0x1B : 0x1A;
                }
                SysPlaySong(0, song, g, 0);
                if ((cls == 3 || cls == 0x13) && gSysInfo[0] == 8) {
                    fx = 1;
                }
            }
            if (!fx && D_8011F6B0 != -1 && (cls == 0x12 || D_8011F828 == 1)) {
                SysPostMessage(0x18, 4, right, D_8011F6B0, 0, 0, 0, 0);
            }
        } else if (D_8011F6B0 != -1 && D_8011F828 == 1) {
            SysPostMessage(0x18, 4, right, D_8011F6B0, 0, 0, 0, 0);
        }
    } else {
        uint8_t *bits = *(uint8_t **)(g + 0x10);
        if (!BFT(bits, 0x14)) {
        int32_t s2 = D_8012B094[gLevData2[0x13]] + (right != 0);
        if (BFT(bits, 2)) {
            SysSoundGetSongVolPan(0, s2, g, &vol, &pan);
            vol >>= 1;
            SysSoundPlaySongVolPan(0, s2, vol, pan);
        } else {
            SysPlaySong(0, s2, g, 0);
        }
        }
    }
    if (fx || D_8011F828 == 2) {
        SfFootPos pos;
        tex = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(g + 8) + 0x18) + (right ? 0x1C : 4));
        { uint8_t *spr = SpriteFootFxTextureGet(right == 0);
        pos = *(SfFootPos *)(*(uint8_t **)(*(uint8_t **)(g + 0xC) + 0x158) + 0x88);
        EGSDisplayRegisterFootprint(tex, spr, &pos); }
    }
}
