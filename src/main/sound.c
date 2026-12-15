#include "sf/recovered.h"

/* SysSoundStartSystem: SYPHON.MAP name by position (between DamageGasCloud's module and iSndRegisterXA) with the same
 * SF2 references (snd_StartSoundSystem, snd_MIDIFunctionsNeeded, snd_AMEFunctionsNeeded, snd_XAFunctionsNeeded,
 * mXAScenesCDLoc, mXADisc, mXAScenes, mXATrash); also calls snd_SetXAStreamMode (SF2 0x800F9F5C; SF3 project's guessed
 * name) and clears mStereoModeFlag (SF3 name). Port of SF3 main-b. */
void SysSoundStartSystem(void)
{
    extern int32_t mXAScenesCDLoc;
    extern int32_t mXADisc;
    extern int32_t mXAScenes;
    extern uint8_t *mXATrash;
    extern uint8_t mStereoModeFlag;
    extern void snd_StartSoundSystem(int32_t mode);
    extern void snd_MIDIFunctionsNeeded(void);
    extern void snd_AMEFunctionsNeeded(void);
    extern void snd_XAFunctionsNeeded(void);
    extern void snd_SetXAStreamMode(int32_t mode);
    snd_StartSoundSystem(0);
    snd_MIDIFunctionsNeeded();
    snd_AMEFunctionsNeeded();
    snd_XAFunctionsNeeded();
    snd_SetXAStreamMode(4);
    mXAScenesCDLoc = -1;
    mXADisc = -1;
    mXAScenes = 0;
    mXATrash = 0;
    mStereoModeFlag = 0;
}

/* iSndRegisterXA: SYPHON.MAP name by position (between SysSoundStartSystem and SysSoundSetStereoFlag) with the same SF2
 * references (gCurrentDisc, mXADisc, sprintf, gMultiPlayerFlag, mXAScenesCDLoc, EGSFileSearchCD, snd_CDPosToLong,
 * gXAScenes1/gXAScenes2, mXAScenes, mXATrash, gXATrash, snd_RegisterXABlockWithLoc). Registers the disc's SCENES<n>.XA
 * file and, once, TRASH.XA with the 989snd XA player. Port of SF3 main-b; SF2 .rdata at 0x8010AA24 holds the SCENES\n * format string and the TRASH.XA name (static const union copied into the name buffer). */
void iSndRegisterXA(void)
{
    extern int8_t gCurrentDisc;
    extern int32_t mXADisc;
    extern int32_t mXAScenesCDLoc;
    extern uint8_t *mXAScenes;
    extern uint8_t *mXATrash;
    extern uint8_t gXAScenes1[];
    extern uint8_t gXAScenes2[];
    extern uint8_t gXATrash[];
    char name[32];
    SfCdFileInfo file;
    int32_t disc = gCurrentDisc;

    if (mXADisc == disc && !gMultiPlayerFlag) {
        return;
    }
    mXADisc = disc;
    sprintf(name, "\\SCENES%d.XA;1", disc + 1);
    if (mXAScenesCDLoc == -1) {
        if (EGSFileSearchCD(&file, name)) {
            mXAScenesCDLoc = snd_CDPosToLong(file.location.byte);
        }
    }
    if (mXAScenesCDLoc != -1) {
        mXAScenes = gCurrentDisc ? gXAScenes2 : gXAScenes1;
        mXADisc = gCurrentDisc;
        snd_RegisterXABlockWithLoc(mXAScenes, mXAScenesCDLoc);
    }
    if (mXATrash == 0) {
        static const SfXaName trash = { "\\TRASH.XA;1" };

        *(SfXaName *)name = trash;
        if (EGSFileSearchCD(&file, name)) {
            mXATrash = gXATrash;
            snd_RegisterXABlockWithLoc(mXATrash, snd_CDPosToLong(file.location.byte));
        }
    }
}

void SysSoundSetStereoFlag(int32_t flag)
{
    extern uint8_t mStereoModeFlag;
    extern void snd_SetPlaybackMode(int32_t);
    mStereoModeFlag = flag == 0;
    snd_SetPlaybackMode(mStereoModeFlag);
}

int32_t SysSoundGetStereoFlag(void)
{
    extern uint8_t sf_sound_stereo_flag;
    return sf_sound_stereo_flag == 0;
}

void SysSoundSetMasterVolume(int32_t index, int32_t volume)
{
    extern int8_t mMstrVol[];
    extern void snd_SetMasterVolume(int32_t, int32_t);
    if (volume <= 0)
        volume = 1;
    else if (volume >= 0x80)
        volume = 0x7F;
    mMstrVol[index] = volume;
    snd_SetMasterVolume(index, volume);
}

extern int8_t sf_master_volume_bytes[];
int32_t SysSoundGetMasterVolume(uint32_t index)
{
    return sf_master_volume_bytes[index];
}

extern void sf_unprepare_xa_call_view(void);
void SysFlushXA(void)
{
    sf_unprepare_xa_call_view();
    UnpauseTerrainStream();
}

/* mSoundSystemInitFlag, mSndBankList, mSndMMD, mMMD, mLoopSongUpdateList, mLoopSongUpdateCounter and mXATrash are SF2
 * prototype SYPHON.MAP counterpart names. */
void SysStopSound(void)
{
    extern uint8_t mSoundSystemInitFlag;
    extern SfAddress mSndBankList[];
    extern SfAddress mSndMMD;
    extern SfAddress mMMD;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint8_t *mXATrash;
    void snd_RemoveBank(uint8_t *bank);
    void snd_UnregisterMIDI(uint8_t *block);
    int32_t i;

    if (mSoundSystemInitFlag) {
        for (i = 0; i < 4; i++) {
            snd_RemoveBank((uint8_t *)mSndBankList[i]);
        }
        if (mSndMMD) {
            snd_UnregisterMIDI((uint8_t *)mSndMMD);
        }
        if (mMMD) {
            snd_UnregisterMIDI((uint8_t *)mMMD);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].bank_00 = -1;
            mLoopSongUpdateList[i].sound_04 = -1;
            mLoopSongUpdateList[i].word_08 = 0;
            mLoopSongUpdateList[i].word_18 = 0;
        }
        mLoopSongUpdateCounter = 0;
        mXATrash = 0;
        mSoundSystemInitFlag = 0;
    }
}

/* iSndCalcVolPan (SYPHON.MAP name; SF2 prototype 0x800888E4, 804 bytes; ported from SF3 main-b, same 1100-byte retail body). Works out the
 * volume and pan of a positional sound: the source is the gobj's position (or its object position, or the given
 * point), the listener is the camera or the player; the volume falls off with distance (scale 3840, or the XA
 * callback's distance byte * 32 + 640 for bank 4) after a 640 (1280 for far sounds) dead zone, and the pan is the
 * source's angle relative to the camera heading in degrees. In multiplayer, or for player-attached sounds without a
 * point, bank 4 gets the master volume and centre pan, anything else -1/-1. mSndListenAtCamera (0x8011F650) and
 * mSndFarSoundsEnabled (0x8011F6D8) are guessed names; field names are authored. */
void iSndCalcVolPan(int32_t bank, int32_t sound, void *gobj_, int32_t *pos, int16_t *volOut, int16_t *panOut)
{
    typedef struct SfSvVec { int32_t x, y, z, pad; } SfSvVec;

    typedef struct SfSvGobj {
        uint8_t pad_00[2];
        int16_t id_02;
        uint8_t pad_04[4];
        uint8_t *model_08;
    } SfSvGobj;

    typedef struct SfSvCamera { uint8_t pad_00[64]; SfSvVec rot_40; } SfSvCamera;

    typedef struct SfSvObj { uint8_t pad_00[224]; SfSvCamera *camera_f8; } SfSvObj;

    typedef struct SfSvPlayer { uint8_t pad_00[32]; SfSvObj *obj_20; } SfSvPlayer;

    typedef struct SfSvCallback { int32_t state; int16_t a, b, id, pad; uint8_t c, distance_d; uint8_t pad2[2]; } SfSvCallback;

    extern uint8_t *gPlayerInfo;

    extern uint8_t *gPlayer2Info;

    extern uint8_t mSndListenAtCamera;

    extern uint8_t mSndFarSoundsEnabled;

    extern int32_t mScriptedCamInUse;

    extern uint32_t mSndBankList[];

    extern SfSvCallback mSndCallbackInfo[];

    extern int8_t mMstrVol[4];

    extern void ObjectIDGetPosition(int32_t id, SfSvVec *out);

    extern void EGSGeometryINT_GetDistancePointToPoint(SfSvVec *a, SfSvVec *b, int32_t *out);

    extern int32_t snd_GetSoundVol(uint32_t bank, int32_t sound, int32_t voice);

    extern int32_t ratan2(int32_t y, int32_t x);
    SfSvVec cam;
    SfSvVec listener;
    SfSvVec src;
    SfSvVec d;
    SfSvVec rot;
    int32_t dist[2];
    uint8_t *player = gPlayerInfo;
    uint8_t far = 0;
    int32_t v;
    int32_t div;
    int16_t vol;
    int16_t pan;
#define gobj ((SfSvGobj *)gobj_)

    if (!gMultiPlayerFlag && ((gobj && (uint8_t *)gobj != player && (uint8_t *)gobj != gPlayer2Info) || pos)) {
        if (gobj) {
            if (gobj->model_08 == 0) {
                ObjectIDGetPosition(gobj->id_02, &src);
            } else {
                uint8_t *m = *(uint8_t **)(gobj->model_08 + 12);

                src.x = *(int32_t *)(m + 20);
                src.y = *(int32_t *)(m + 24);
                src.z = *(int32_t *)(m + 28);
                src.y = -src.y;
            }
        } else {
            src.x = pos[0];
            src.y = pos[1];
            src.z = pos[2];
        }
        if (mSndListenAtCamera) {
            uint8_t *c = ***(uint8_t ****)(*(uint8_t **)(player + 32) + 224);

            listener.x = *(int32_t *)(c + 20);
            listener.y = *(int32_t *)(c + 24);
            listener.z = *(int32_t *)(c + 28);
            listener.y = -listener.y;
        } else {
            listener = **(SfSvVec **)(player + 12);
        }
        EGSGeometryINT_GetDistancePointToPoint(&listener, &src, &dist[0]);
        {
            uint8_t *c = ***(uint8_t ****)(*(uint8_t **)(player + 32) + 224);

            cam.x = *(int32_t *)(c + 20);
            cam.y = *(int32_t *)(c + 24);
            cam.z = *(int32_t *)(c + 28);
            cam.y = -cam.y;
        }
        if (bank == 4)
            v = 127;
        else
            v = snd_GetSoundVol(mSndBankList[bank], sound, -1);
        if (mSndFarSoundsEnabled && bank == 0 && sound == 42)
            far = 1;
        if ((bank == 1 && sound != 19) || far)
            dist[0] -= 1280;
        else
            dist[0] -= 640;
        if (dist[0] < 0)
            dist[0] = 0;
        div = 3840;
        if (bank == 4)
            div = mSndCallbackInfo[0].distance_d * 32 + 640;
        vol = v - (int16_t)v * dist[0] / div;
        if (far && mScriptedCamInUse && vol < 42)
            vol = 42;
        else if (vol <= 0)
            vol = 0;
        d.x = src.x - cam.x;
        d.z = src.z - cam.z;
        /* stored through a plain int pointer: retail schedules the camera loads above this store */
        *(int32_t *)((uint8_t *)dist + 4) = ratan2(d.x, d.z);
        rot = ((SfSvPlayer *)player)->obj_20->camera_f8->rot_40;
        dist[1] = (-rot.y + dist[1]) & 0xFFF;
        if (dist[1] > 2048)
            dist[1] -= 4096;
        pan = dist[1] * 360 / 4096;
        if (pan < 0)
            pan += 360;
    } else if (bank == 4) {
        vol = mMstrVol[2];
        pan = 0;
    } else {
        vol = -1;
        pan = -1;
    }
    *volOut = vol;
    *panOut = pan;
}

/* Bulk sweep round 28: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SysPlaySong: Plays a sound of the given type: type 3 plays directly; otherwise throttles repeats per type/song range, computes volume and pan, and registers looping sounds with their source and position for later updates. */
int16_t SysPlaySong(int32_t type, int32_t song, int32_t source, int32_t *position)
{
    typedef struct { int8_t type; int8_t min; int8_t max; int8_t pad; uint32_t last; uint32_t interval; } SfSongThrottle;
    typedef struct { int32_t type; int32_t song; int32_t source; int32_t pos[4]; } SfLoopSong;
    typedef struct { int32_t v[4]; } SfPos16;
    extern uint16_t gSysInfo[];
    extern int32_t mSndBankList[];
    extern SfSongThrottle D_80134E2C[];
    extern SfLoopSong mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern int32_t snd_PlaySoundVolPan(int32_t bank, int32_t id, int16_t vol, int16_t pan);
    extern int32_t snd_IsSoundALooper(int32_t bank, int32_t song);
    extern void iSndCalcVolPan(int32_t type, int32_t song, int32_t source, int32_t *position, int16_t *vol, int16_t *pan);
    int16_t handle;
    uint32_t now;
    SfSongThrottle *e;
    int16_t vol;
    int16_t pan;
    int32_t i;

    if (type == 3) {
        if ((uint16_t)(gSysInfo[0] - 21) >= 2)
            snd_PlaySoundVolPan(mSndBankList[3], song, -2, -2);
        return -1;
    }
    i = 0;
    now = gSystemTick[0];
    for (; i < 5; i++) {
        e = &D_80134E2C[i];
        if (e->type == type && song >= e->min && song <= e->max) {
            if (now - e->last <= e->interval)
                return -1;
            D_80134E2C[i].last = now;
            break;
        }
    }
    iSndCalcVolPan(type, song, source, position, &vol, &pan);
    if (vol == 0 && !snd_IsSoundALooper(mSndBankList[type], song))
        return -1;
    handle = snd_PlaySoundVolPan(mSndBankList[type], song, vol, pan);
    if ((int16_t)handle == -1)
        handle = song;
    if ((source != 0 || position != 0) && snd_IsSoundALooper(mSndBankList[type], (int16_t)handle)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].type == -1) {
                mLoopSongUpdateList[i].type = type;
                mLoopSongUpdateList[i].song = (int16_t)handle;
                mLoopSongUpdateList[i].source = source;
                if (position != 0) {
                    *(SfPos16 *)mLoopSongUpdateList[i].pos = *(SfPos16 *)position;
                    mLoopSongUpdateList[i].pos[3] = 1;
                }
                mLoopSongUpdateCounter++;
                break;
            }
        }
    }
    return handle;
}

void SysStopSong(int32_t bank, int32_t song)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t word_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfAddress mSndBankList[];
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern void snd_StopSound(SfAddress bank, int32_t song);
    extern int32_t snd_IsSoundALooper(SfAddress bank, int32_t song);
    int32_t i;
    snd_StopSound(mSndBankList[bank], song);
    if (snd_IsSoundALooper(mSndBankList[bank], song)) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank == bank && mLoopSongUpdateList[i].song == song) {
                mLoopSongUpdateList[i].bank = -1;
                mLoopSongUpdateList[i].song = -1;
                mLoopSongUpdateList[i].word_08 = 0;
                mLoopSongUpdateList[i].word_18 = 0;
                mLoopSongUpdateCounter--;
                return;
            }
        }
    }
}

void SysStopAllSongs(void)
{
    typedef struct { int32_t a; int32_t b; int32_t c; int32_t pad[3]; int32_t d; } SfLoopSong;
    extern uint8_t mSoundSystemInitFlag, mExciteShootFlag;
    extern int32_t mSndBankList[];
    extern int32_t mLoopSongUpdateCounter;
    extern SfLoopSong mLoopSongUpdateList[];
    extern void snd_StopAllSoundsInBank(int32_t);
    extern void sf_sound_periodic_reset(void);
    int32_t i;

    if (mSoundSystemInitFlag != 0) {
        for (i = 0; i < 6; i++) {
            if (i != 4 && mSndBankList[i] != 0)
                snd_StopAllSoundsInBank(mSndBankList[i]);
        }
        for (i = 0; i < 8; i++) {
            mLoopSongUpdateList[i].a = -1;
            mLoopSongUpdateList[i].b = -1;
            mLoopSongUpdateList[i].c = 0;
            mLoopSongUpdateList[i].d = 0;
        }
        mLoopSongUpdateCounter = 0;
        mExciteShootFlag = 0;
        sf_sound_periodic_reset();
        snd_SetGlobalExcite(0);
    }
}

/* Apply volume now, but leave pan to the sweep (30 ticks per half turn). */
void SysSetSongVolPan(int32_t bank, int32_t sound, int32_t source, int32_t position,
                      int32_t vol_override, int32_t pan_override)
{
    enum { SHORTEST_ARC = 0, HALF_TURN_TICKS = 30, SCALE_BY_ARC = 4, KEEP_PAN = -2 };
    extern int32_t mSndBankList[];
    extern void iSndCalcVolPan(int32_t, int32_t, int32_t, int32_t, int16_t *, int16_t *);
    extern void snd_StartPanSweep(uint8_t *, int16_t, int16_t, int16_t, int16_t, int16_t);
    extern void snd_SetSoundVolPan(int32_t, int32_t, int32_t, int32_t);
    int16_t vol, pan;
    iSndCalcVolPan(bank, sound, source, position, &vol, &pan);
    if (vol_override != -1)
        vol = vol_override;
    if (pan_override != -1)
        pan = pan_override;
    snd_StartPanSweep((uint8_t *)(uintptr_t)mSndBankList[bank], (int16_t)sound, pan,
                      SHORTEST_ARC, HALF_TURN_TICKS, SCALE_BY_ARC);
    snd_SetSoundVolPan(mSndBankList[bank], sound, vol, KEEP_PAN);
}

void SysSoundGetSongVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e)
{
    extern void iSndCalcVolPan(uint32_t a, uint32_t b, uint32_t c, uint32_t kind, uint32_t d, uint32_t e);
    iSndCalcVolPan(a, b, c, 0, d, e);
}

void SysSoundPlaySongVolPan(int32_t bank, uint32_t sound, uint32_t volume, uint32_t pan)
{
    extern SfAddress mSndBankList[];
    extern void snd_PlaySoundVolPan(SfAddress bank, uint32_t sound, int32_t volume, int32_t pan);
    snd_PlaySoundVolPan(mSndBankList[bank], sound, (int16_t)volume, (int16_t)pan);
}

void SysPauseSound(uint32_t pause)
{
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void snd_PauseAllSound(void);
    extern void snd_UnpauseAllSound(void);
    if (mPeriodicDelay != -1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    }
    if ((uint8_t)pause) {
        snd_PauseAllSound();
    } else {
        snd_UnpauseAllSound();
    }
}

int32_t SysSoundIsXAPlaying(void)
{
    return (uint8_t)snd_PlayingXA();
}

int32_t SysXAGetQuipID(void)
{
    extern int16_t sf_main_half_80134d24;
    return sf_main_half_80134d24;
}

void iSndXAFrameCB(uint32_t frame)
{
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (uint16_t)frame | 0x240000, 0, 0, 0);
}

void SysXASetFrameCB(uint32_t argument)
{
    extern const uint8_t sf_xa_frame_callback_code[];
    snd_SetXACallbackFunction((uint32_t)(uintptr_t)sf_xa_frame_callback_code, argument, 0);
}

/* Bulk sweep round 14: MAIN routines. Each is compiled with gcc-2.7.2-psx and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* iSndXACB: XA sound callback: tracks XA play position, stops and flushes finished or stalled streams and posts the end message, otherwise updates volume and pan from the source object; handles the resume (-6) state and queued XA playback, re-queueing itself through EGSDisplayQueueInterrupt. */
void iSndXACB(void) {
    extern uint32_t D_8011F914;
    extern uint32_t D_8011F91C;
    extern uint8_t mSndCallbackInfo[];
    extern int16_t sf_main_half_80134d24[];
    extern uint8_t D_80134D3C[];
    extern void iSndXACB();
    extern void snd_StopXA(void);
    extern void snd_ContinueXA(void);
    extern void snd_SetXAVolPan(int32_t vol, int32_t pan);
    extern void iSndCalcVolPan(int32_t a, int32_t b, uint8_t *gobj, int32_t d, int16_t *vol, int16_t *pan);
    extern void iScriptEvent(int32_t ev);
    extern void SysPlayXA(int32_t id, uint8_t *gobj, int32_t a, int32_t b, int32_t c);
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray+0");
    extern uint8_t gTerrainStreamPauseFar[] __asm__("gTerrainStreamPause+0");
    uint8_t *s = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;
    uint32_t pos;
    uint8_t *gobj;

    if (*(int32_t *)s == -1 && sf_main_half_80134d24[0] != -1) {
        pos = snd_GetXAPos();
        if (pos != D_8011F91C) {
            D_8011F914 = 0;
            D_8011F91C = pos;
        } else {
            D_8011F914++;
        }
        if (snd_PlayingXA() == 0 || D_8011F914 >= 0x3D) {
            if (snd_PlayingXA() != 0 && D_8011F914 >= 0x3D) {
                snd_StopXA();
            }
            if (*(int16_t *)(s + 4) != -1 && *(int16_t *)(s + 6) != -1) {
                SysPostMessage(*(int16_t *)(s + 4) & 0xFF, 4, 0xFFFF, *(int16_t *)(s + 6), 0, 0, 0, 0);
            }
            /* retail passes the event id; SysFlushXA ignores it (old K&R call) */
            ((void (*)(int32_t))SysFlushXA)(*(int16_t *)(s + 8));
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(s + 8) | 0x50000, 0, 0, 0);
            *(int16_t *)(s + 4) = -1;
            *(int16_t *)(s + 6) = -1;
            *(int16_t *)(s + 8) = -1;
            s[0xC] = 0xFF;
            s[0xD] = 0x50;
        } else {
            if (*(int16_t *)(s + 6) != -1 && *(int16_t *)(s + 8) != -1) {
                iSndCalcVolPan(4, -1, (uint8_t *)(*gGobjArrayFar)[*(int16_t *)(s + 6)], 0, &vol, &pan);
                snd_SetXAVolPan(vol, pan);
                if (vol < 0x14) {
                    iScriptEvent(*(int16_t *)(s + 8));
                }
            }
            *(int32_t *)s = -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
        }
    }
    if (*(int32_t *)s == -6) {
        gTerrainStreamPauseFar[0] = 1;
        snd_ContinueXA();
        *(int32_t *)s = -1;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
    if (*(int32_t *)D_80134D3C == -2) {
        gobj = 0;
        if (*(int16_t *)(D_80134D3C + 6) != -1) {
            gobj = (uint8_t *)(*gGobjArrayFar)[*(int16_t *)(D_80134D3C + 6)];
        }
        SysPlayXA(*(int16_t *)(D_80134D3C + 8), gobj, 1, 0, 0x50);
    }
}

/* Bulk-sweep round 2: m2c drafts refined from ranked near misses into exact C. */

/* No SYPHON.MAP entry (the SysPlayXA..SysStopXA gap grew in retail). Posts a
 * stop message for any queued XA track, then resets the XA state words. */
void sf_xa_reset_state_8008DB48(void)
{
    extern int16_t D_80134D30;
    extern int16_t D_80134D32;
    extern int16_t D_80134D34;
    extern uint8_t D_80134D38;
    extern int8_t D_80134D39;
    if (D_80134D34 != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (D_80134D34 & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    D_80134D34 = -1;
    D_80134D30 = -1;
    D_80134D32 = -1;
    D_80134D38 = 0xFF;
    sf_xa_queue_word = -1;
    D_80134D39 = 0x50;
}

/* SysPlayXA: Starts an XA stream (cut-scene or multiplayer trash talk) when the stream is free or at higher priority, otherwise queues it, and sets up subtitles and the XA callback. */
void SysPlayXA(int32_t id, uint8_t *gobj, int32_t priority, int32_t unused, int32_t volume) {
    typedef struct {
        int32_t state;
        int16_t a;
        int16_t b;
        int16_t id;
        int16_t pad;
        uint8_t c;
        uint8_t d;
        uint8_t pad2[2];
    } SfSndCB;
    extern SfSndCB mSndCallbackInfo[];
    extern uint8_t gMultiPlayerFlag_far[] __asm__("gMultiPlayerFlag");
    extern uint8_t *gPlayerInfo[];
    extern int32_t gSystemState_far[] __asm__("gSystemState");
    extern int32_t mXAScenes;
    extern int32_t mXATrash;
    extern uint32_t D_8011F91C;
    extern uint32_t D_8011F914;
    extern int32_t StreamLock();
    extern int32_t snd_PlayingXA();
    extern void SysStopXA();
    extern void iSndCalcVolPan();
    extern void CdReadyCallback();
    extern int32_t snd_PlayXAStream();
    extern uint32_t snd_GetXAPos();
    extern void SubtitleXAStart();
    extern void iSndXACB();
    extern void SysPostMessage();
    SfSndCB *cb = mSndCallbackInfo;
    int16_t vol;
    int16_t pan;
    int32_t file;

    if (!gMultiPlayerFlag_far[0] && *(int16_t *)(*(uint8_t **)(gPlayerInfo[0] + 24) + 8) <= 0)
        return;
    if (gobj != 0 && gobj[38] == 2 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0
        && *(int32_t *)(*(uint8_t **)(gobj + 28) + 4) >= 0)
        return;
    if ((uint8_t)StreamLock() || (snd_PlayingXA() && cb->c != 1 && priority == 1)) {
        if (snd_PlayingXA())
            SysStopXA();
        cb->d = volume;
        iSndCalcVolPan(4, -1, gobj, 0, &vol, &pan);
        if (gMultiPlayerFlag_far[0])
            file = mXATrash;
        else
            file = mXAScenes;
        CdReadyCallback(0);
        if (snd_PlayXAStream(file, id, vol, pan, 2, 1, 0, 100) != 0)
            return;
        cb->state = -1;
        cb->id = id;
        cb->a = -1;
        cb->c = priority;
        cb->d = volume;
        D_8011F91C = snd_GetXAPos();
        D_8011F914 = 0;
        if (vol >= 21)
            SubtitleXAStart(id);
        if (gobj != 0)
            cb->b = *(int16_t *)(gobj + 2);
        else
            cb->b = -1;
        if (mSndCallbackInfo[1].state == -4) {
            int16_t a;
            int16_t b;

            mSndCallbackInfo[1].state = -1;
            a = mSndCallbackInfo[1].a;
            b = mSndCallbackInfo[1].b;
            mSndCallbackInfo[1].id = -1;
            mSndCallbackInfo[1].a = -1;
            mSndCallbackInfo[1].b = -1;
            mSndCallbackInfo[1].c = 0xFF;
            mSndCallbackInfo[1].d = 0x50;
            cb->a = a;
            cb->b = b;
        }
        if (mSndCallbackInfo[2].state == -2) {
            mSndCallbackInfo[2].state = -1;
            mSndCallbackInfo[2].id = -1;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].b = -1;
            mSndCallbackInfo[2].c = 0xFF;
            mSndCallbackInfo[2].d = 0x50;
        }
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
    } else {
        if (priority == 0)
            return;
        if (gSystemState_far[0] != 7) {
            mSndCallbackInfo[2].state = -2;
            mSndCallbackInfo[2].id = id;
            mSndCallbackInfo[2].a = -1;
            mSndCallbackInfo[2].c = priority;
            mSndCallbackInfo[2].d = volume;
            mSndCallbackInfo[2].b = gobj != 0 ? *(int16_t *)(gobj + 2) : -1;
            EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 5, 0xE0C00000);
        } else {
            SysStopXA();
            SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (id & 0xFFFF) | 0x50000, 0, 0, 0);
        }
    }
}

/* SysStopXA (SYPHON.MAP 0x8008C4B8, same 240-byte size): stops the playing XA stream - posts the end-of-stream
 * messages for its gobj and for its owner/target pair - then resets the first XA callback record. Field names
 * authored. */
void SysStopXA(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void snd_StopXA(void);
    extern void SysFlushXAId(int32_t id) __asm__("SysFlushXA");
    SfSndCBInfo *cb = mSndCallbackInfo;

    if (mSndCallbackInfo[0].id != -1) {
        SysPostMessage(1, 2, 0xFFFF, 0xFFFF, (mSndCallbackInfo[0].id & 0xFFFF) | 0x50000, 0, 0, 0);
    }
    if (mSndCallbackInfo[0].a != -1 && mSndCallbackInfo[0].b != -1) {
        SysPostMessage(mSndCallbackInfo[0].a, 4, 0xFFFF, mSndCallbackInfo[0].b, 0, 0, 0, 0);
    }
    snd_StopXA();
    SysFlushXAId(cb->id);
    cb->state = -1;
    cb->id = -1;
    cb->a = -1;
    cb->b = -1;
    cb->c = 0xFF;
    cb->d = 0x50;
}

void SysStopGobjXA(int32_t gobj)
{
    extern uint8_t mSndCallbackInfo[];
    extern void SysStopXA(void);
    if ((uint8_t)SysSoundIsXAPlaying() && *(int16_t *)(mSndCallbackInfo + 6) == gobj) {
        SysStopXA();
    }
}

void SysPauseXA(uint32_t value)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern void iSndXACB();
    extern void SysStopXA();
    extern void snd_PauseXA(int32_t);
    SfSndCBInfo *cb = &mSndCallbackInfo[0];
    uint8_t mode = value;
    if (mode == 2) {
        if (cb->state == -5)
            SysStopXA();
    } else if (mode != 0) {
        if ((uint8_t)SysSoundIsXAPlaying()) {
            cb->state = -5;
            snd_PauseXA(1);
        }
    } else if (cb->state == -5) {
        cb->state = -6;
        EGSDisplayQueueInterrupt((SfAddress)iSndXACB, 1, 0xE0C00000);
    }
}

void SysSoundClearCBINFO(void)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    SfSndCBInfo *p;
    int32_t i;
    for (i = 0; i < 3; i++) {
        p = &mSndCallbackInfo[i];
        p->state = -1;
        p->id = -1;
        p->a = -1;
        p->b = -1;
        p->c = 0xFF;
        p->d = 0x50;
    }
}

void SysSoundQueueXA(int16_t id)
{
    extern uint8_t mSndCallbackInfo[];
    extern void iSndQueueXACB();
    *(int32_t *)(mSndCallbackInfo + 0x10) = -3;
    *(int16_t *)(mSndCallbackInfo + 0x14) = -1;
    *(int16_t *)(mSndCallbackInfo + 0x16) = -1;
    mSndCallbackInfo[0x1C] = 0xFF;
    *(int16_t *)(mSndCallbackInfo + 0x18) = id;
    mSndCallbackInfo[0x1D] = 0x50;
    EGSDisplayQueueInterrupt((SfAddress)iSndQueueXACB, 100, 0);
}

void SysSoundClearQueuedInterrupt(void)
{
    extern uint8_t iSndQueueXACB[];
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)iSndQueueXACB, 0, 0);
}

int32_t SysSoundPlayQueuedXA(int32_t gobj_id, int32_t index)
{
    typedef struct { int32_t state; int16_t a; int16_t b; int16_t id; int16_t pad; uint8_t c; uint8_t d; uint8_t pad2[2]; } SfSndCBInfo;
    extern SfSndCBInfo mSndCallbackInfo[];
    extern SfAddress *gGobjArray_far;
    extern void SysPlayXA(int32_t, SfAddress, int32_t, int32_t, int32_t);
    if (mSndCallbackInfo[1].state != -3) {
        if (gobj_id != -1)
            SysPostMessage(gobj_id, 4, 0xFFFF, index, 0, 0, 0, 0);
        mSndCallbackInfo[1].a = -1;
        mSndCallbackInfo[1].b = -1;
        mSndCallbackInfo[1].c = 0xFF;
        mSndCallbackInfo[1].d = 0x50;
        return 0;
    }
    mSndCallbackInfo[1].state = -4;
    mSndCallbackInfo[1].a = gobj_id;
    mSndCallbackInfo[1].c = 1;
    mSndCallbackInfo[1].d = 0x50;
    mSndCallbackInfo[1].b = index;
    SysPlayXA(mSndCallbackInfo[1].id, gGobjArray_far[index], 1, 0, 0x50);
    return 1;
}

extern int32_t sf_xa_queue_word;
int32_t SysSoundIsXAQueued(void)
{
    return sf_xa_queue_word == -3;
}

extern void sf_auto_reverb_call_view(int32_t first, int32_t second, uint32_t third);
void SysSoundSetReverbDepth(uint32_t depth, uint32_t value)
{
    sf_auto_reverb_call_view((int16_t)depth, (int16_t)(value * 60u), 3);
}

/* SysPlayWpnSnd: SYPHON.MAP name; ported from SF3 main-b (weapon sound with a random +-1 note detune). gcc-2.7.2-cdk. */
void SysPlayWpnSnd(int32_t bank, int32_t sound, uint32_t volume, int32_t offset)
{
    extern SfAddress mSndBankList[];
    extern int32_t snd_GetSoundNote(SfAddress bank, int32_t sound, int32_t index);
    extern void SysPlaySong(int32_t bank, int32_t sound, uint32_t volume, uint32_t d);
    void snd_SetSoundNoteFine(uint8_t *bank, int32_t sound, int32_t note, int32_t fine);
    int rand(void);
    int32_t note, delta;
    int32_t s = sound + offset;
    note = snd_GetSoundNote(mSndBankList[bank], s, -1);
    delta = rand() % 3 - 1;
    snd_SetSoundNoteFine((uint8_t *)(uintptr_t)mSndBankList[bank], s, note + delta, -2);
    SysPlaySong(bank, s, volume, 0);
    snd_SetSoundNoteFine((uint8_t *)(uintptr_t)mSndBankList[bank], s, -1, -2);
}

void SysSetMusicExciteLevel(uint8_t value)
{
    snd_SetGlobalExcite(value);
}

void SysUpdateMusicExciteLevel(int32_t target)
{
    int32_t current = snd_GetGlobalExcite();
    if (target < current)
        current = (int32_t)((uint32_t)current - 5u);
    if (current < target)
        current = target;
    snd_SetGlobalExcite((uint8_t)current);
}

/* SoundProcessThreat: SYPHON.MAP name by position (SF2 order SysUpdateMusicExciteLevel, SoundProcessThreat, iSndExciteShootCB; same callees npcGetActive, EGSGeometry_GetFuzzyDistancePoint2Point, SysUpdateMusicExciteLevel and table mExciteLevelModTable). Computes the music excite level from the active NPCs: the highest threat class picks a base from mExciteLevelModTable[5..9], each of up to five near NPCs (nearest first) adds weight[i] * max(0, ((3200 - distance) >> 5) / div) / div, plus mExciteConstant and the shoot bonus; clamped to 1..100. the gate flag is gMultiPlayerFlag (SF3 guessed the name mExciteFrozen); the threat variable is reused for the base level as in retail register allocation. */
void SoundProcessThreat(uint8_t *gobj)
{

    extern uint8_t **sGobjArray __asm__("gGobjArray");
    extern int8_t mExciteLevelModTable[];
    extern int32_t mExciteConstant;
    extern uint8_t mExciteShootFlag;
    extern int32_t npcGetActive(int32_t start, int32_t type);
    int32_t pos[4];
    int32_t npcpos[4];
    int32_t dists[4];
    int32_t dist = -1;
    int32_t count = 0;
    int32_t nearest = 21312;
    int32_t threat_max = 0;
    int32_t idx;
    int32_t threat;
    int32_t level;
    int32_t sum;
    int32_t i;
    uint8_t *npc;
    int32_t *frame;

    if (gMultiPlayerFlag) {
        SysUpdateMusicExciteLevel(mExciteConstant);
    } else {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        pos[1] = frame[6];
        pos[2] = frame[7];
        pos[1] = -pos[1];
        idx = npcGetActive(0, 11);
        while (idx >= 0) {
            uint8_t *g = sGobjArray[idx];

            frame = *(int32_t **)(*(uint8_t **)(g + 8) + 12);
            npcpos[0] = frame[5];
            npcpos[1] = frame[6];
            npcpos[2] = frame[7];
            npcpos[1] = -npcpos[1];
            threat = *(uint32_t *)(*(uint8_t **)(g + 20) + 232) & 0xFFFF3FFF;
            npc = *(uint8_t **)(g + 28);
            if (npc) {
                if ((*(uint32_t *)npc & 1) || (*(uint32_t *)(npc + 4) & 0x402)) {
                    threat = 2744;
                }
            } else if (threat) {
                threat = 2744;
            }
            if (threat_max < threat) {
                threat_max = threat;
            }
            if (threat > 0 && *(int16_t *)(*(uint8_t **)(g + 24) + 8) > 0) {
                EGSGeometry_GetFuzzyDistancePoint2Point(pos, npcpos, &dist);
                if (dist < nearest) {
                    dists[count] = dists[0];
                    nearest = dist;
                    dists[0] = nearest;
                } else {
                    dists[count] = dist;
                }
                if (count < 5) {
                    count++;
                }
            }
            idx = npcGetActive(-1, 11);
        }
        threat = 0;
        if (threat_max == 0) {
            threat = mExciteLevelModTable[5];
        } else if (threat_max == 1) {
            threat = mExciteLevelModTable[6];
        } else if (threat_max >= 1351 && threat_max < 2744) {
            threat = mExciteLevelModTable[7];
        } else if (threat_max >= 2744 && threat_max < 4096) {
            threat = mExciteLevelModTable[8];
        } else if (threat_max == 4096) {
            threat = mExciteLevelModTable[9];
        }
        sum = 0;
        for (i = 0; i < count; i++) {
            int32_t v = ((3200 - dists[i]) >> 5) / mExciteLevelModTable[4];
            int32_t m = -(v > 0);
            sum += mExciteLevelModTable[i] * (v & m) / mExciteLevelModTable[4];
        }
        level = threat + sum + mExciteConstant;
        if (mExciteShootFlag) {
            level += mExciteLevelModTable[10];
        }
        if (level > 100) {
            level = 100;
        } else if (level <= 0) {
            level = 1;
        }
        SysUpdateMusicExciteLevel(level);
    }
}

void iSndExciteShootCB(void)
{
    sf_shooting_excite_byte = 0;
}

extern uint8_t sf_shooting_excite_byte;
extern uint8_t sf_shooting_excite_clear_entry[];
void SysSoundSetShootingExciteLevel(void)
{
    sf_shooting_excite_byte = 1;
    EGSDisplayQueueInterrupt((SfAddress)(uintptr_t)sf_shooting_excite_clear_entry, 10, 0);
}

extern uint32_t sf3_sound_excite_constant_word;
void SysSoundSetExciteConstant(uint32_t value)
{
    sf3_sound_excite_constant_word = value;
}

/* iSoundPlayPeriodicSongCB: SYPHON.MAP name and globals; alternately plays and stops the periodic song with a random
   delay (6-17 ticks after play, 1-5 or 6-17 after stop). gcc-2.7.2-psx, --absolute-externs=gSystemTick. */
void iSoundPlayPeriodicSongCB(void)
{
    extern uint8_t mPeriodicSongFlag;
    extern int32_t mPeriodicSndBankIndex;
    extern int32_t mPeriodicSongIndex;
    extern int32_t mPeriodicGobj;
    extern int32_t mPeriodicPos;
    extern int32_t mPeriodicDelay;
    extern int32_t mPeriodicTick;
    extern int32_t tick_now __asm__("gSystemTick");
    extern void SysStopSong(int32_t bank, int32_t song);
    extern void SysPlaySong(int32_t bank, int32_t sound, int32_t gobj, int32_t pos);
    extern int rand(void);
    int32_t delay, r;

    r = rand() % 12;
    delay = r + 6;
    if (mPeriodicSongFlag == 1) {
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
        if (rand() % 10 >= 6)
            delay = rand() % 5 + 1;
    } else {
        SysPlaySong(mPeriodicSndBankIndex, mPeriodicSongIndex, mPeriodicGobj, mPeriodicPos);
    }
    mPeriodicDelay = delay;
    mPeriodicTick = tick_now;
    mPeriodicSongFlag ^= 1;
}

void SysSoundUpdate(void)
{
    typedef struct SfLoopSongView {
        int32_t bank;
        int32_t song;
        int32_t word_08;
        int32_t position_0c[3];
        int32_t word_18;
    } SfLoopSongView;
    extern SfLoopSongView mLoopSongUpdateList[];
    extern int32_t mLoopSongUpdateCounter;
    extern uint32_t mPeriodicDelay;
    extern uint32_t mPeriodicTick;
    extern void SoundProcessThreat(void);
    extern void SysSetSongVolPan(int32_t bank, int32_t song, int32_t gobj, int32_t *position, int32_t volume, int32_t pan);
    extern void iSoundPlayPeriodicSongCB(void);
    int32_t i;
    int32_t *position;
    SoundProcessThreat();
    if (mLoopSongUpdateCounter != 0) {
        for (i = 0; i < 8; i++) {
            if (mLoopSongUpdateList[i].bank != -1) {
                position = 0;
                if (mLoopSongUpdateList[i].word_18) {
                    position = mLoopSongUpdateList[i].position_0c;
                }
                SysSetSongVolPan(mLoopSongUpdateList[i].bank, mLoopSongUpdateList[i].song, mLoopSongUpdateList[i].word_08, position, -1, -1);
            }
        }
    }
    if (mPeriodicDelay != (uint32_t)-1 && mPeriodicDelay < gSystemTick[0] - mPeriodicTick) {
        iSoundPlayPeriodicSongCB();
    }
}

/* Authored name: no SYPHON.MAP counterpart (retail-only periodic-song reset). */
void sf_sound_periodic_reset(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    mPeriodicSndBankIndex = 0;
    mPeriodicSongIndex = 0;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = -1;
    mPeriodicTick = 0;
    mPeriodicGobj = 0;
    mPeriodicPos = 0;
}

void SysSoundPlayPeriodicSong(int32_t bank, int32_t song, int32_t gobj, int32_t pos)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern int32_t mPeriodicPos, mPeriodicGobj, mPeriodicTick;
    extern uint8_t mPeriodicSongFlag;
    extern int32_t gSystemTick_far[];
    mPeriodicSndBankIndex = bank;
    mPeriodicSongIndex = song;
    mPeriodicSongFlag = 0;
    mPeriodicDelay = 6;
    mPeriodicGobj = gobj;
    mPeriodicPos = pos;
    mPeriodicTick = gSystemTick_far[0];
}

void SysSoundStopPeriodicSong(void)
{
    extern int32_t mPeriodicDelay, mPeriodicSndBankIndex, mPeriodicSongIndex;
    extern uint8_t mPeriodicSongFlag;
    extern void SysStopSong(int32_t, int32_t);
    extern void sf_sound_periodic_reset(void);
    mPeriodicDelay = -1;
    if (mPeriodicSongFlag == 1)
        SysStopSong(mPeriodicSndBankIndex, mPeriodicSongIndex);
    sf_sound_periodic_reset();
}

void SoundStartAmbientsAfterSOLM(void)
{
    extern int32_t gLevelSOLMSounds[];
    extern void SysPlaySong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    extern void SysSoundPlayPeriodicSong(uint32_t bank, int32_t song, uint32_t c, uint32_t d);
    int32_t count = gLevelSOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        if (((uint8_t *)gLevelSOLMSounds)[0x1C + i] == 0) {
            SysPlaySong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(((uint8_t *)gLevelSOLMSounds)[0x14 + i], ((int16_t *)&gLevelSOLMSounds[1])[i], 0, 0);
        }
    }
}

void SoundStopAmbientsBeforeEOLM(void)
{
    extern int32_t gLevelEOLMSounds[];
    extern void SysStopSong(uint32_t bank, int32_t song);
    int32_t count = gLevelEOLMSounds[0];
    int32_t i;
    for (i = 0; i < count; i++) {
        SysStopSong(((uint8_t *)gLevelEOLMSounds)[0x14 + i], ((int16_t *)&gLevelEOLMSounds[1])[i]);
    }
}
