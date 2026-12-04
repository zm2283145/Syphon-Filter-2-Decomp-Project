#include "sf/recovered.h"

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