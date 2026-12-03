#include "sf/recovered.h"

/* ssModelOp: name from the SF2 prototype SYPHON.MAP (prototype 0x800AAC5C, retail 0x800AFF4C,
   940 bytes; op switch uses the 7-entry jump table at 0x8010B480, right after the NPC.HOG path
   format at 0x8010B470). Script model operation: op 1/2 stream an NPC model HOG into a
   free model slot (op 1 waits for the stream), op 3 unloads one and deactivates the game objects
   using it, op 4/6 copy a model pointer between the player and a game object, op 5 restores the
   player model, op 0 calls the overlay routine ModelStreamInit (MAP name).
   Global names from the SF2 MAP (gModelLoaded, gStreamingModelGobjID, gStreamingModelName,
   gStreamingModelSlot, gStreamingHog, gModelHogs, gModelStreamHeader, gLevelNames);
   gModelLoadedGobj and gModelHogExt are authored names for the MAP's gModelLoaded+4/+8 slots.
   Ported from SF3 main-b; SF2 op 3 drops matching display anims (EGSDisplayDeleteAnim) instead of
   deactivating NPCs. */

void ssModelOp(uint16_t op, int32_t id)
{
    extern SfMoGobj *gPlayerInfo;
    extern int32_t gLevelGameObjCount;
    extern SfMoObjInfo *gameObjectsInfo_far __asm__("gameObjectsInfo");
    extern SfMoModelInfo *gameObjectsModelInfo_far __asm__("gameObjectsModelInfo");
    extern int16_t gSysInfo[];
    extern char *gLevelNames[];
    extern uint8_t *gModelHogs[];
    extern int16_t gModelLoaded[2];
    extern SfMoGobj *gModelLoadedGobj;
    extern char gModelHogExt[8];
    extern SfHogSectorHeaderView *gModelStreamHeader;
    extern int16_t gStreamingModelGobjID;
    extern char *gStreamingModelName;
    extern int16_t gStreamingModelSlot;
    extern uint8_t *gStreamingHog;
    extern SfMoGobj *WeaponGetAnim(SfMoGobj *gobj);
    extern void ModelStreamInit(uint16_t id);
    extern void EGSDisplayDeleteAnim(uint8_t *camera, SfMoInfo *info);
    extern void NPCDeactivateImmediate(int32_t id);
    extern int strlen(const char *s);
    extern char *strcat(char *dst, const char *src);
    extern void ssModelOpCallback();
    SfMoGobj *player = gPlayerInfo;
    SfMoGobj *anim = WeaponGetAnim(player);
    SfMoGobj *gobj;
    SfMoInfo *info;
    uint8_t *hog;
    char *name;
    char path[56];
    int32_t i;
    int32_t slot;
    uint8_t found;

    switch (op) {
    case 0:
        ModelStreamInit(id);
        break;
    case 6:
        gModelLoadedGobj = ((SfMoGobj **)gGobjArray)[id];
        player->info_08->model_10 = gModelLoadedGobj->info_08->model_10;
        break;
    case 4:
        gobj = ((SfMoGobj **)gGobjArray)[id];
        gobj->info_08->model_10 = player->info_08->model_10;
        gModelLoadedGobj = gobj;
        player->info_08->flags_08 |= 8;
        if (anim) {
            ((uint8_t *)anim)[8] |= 8;
        }
        break;
    case 5:
        if (gModelLoadedGobj) {
            gModelLoadedGobj->flags_27 |= 2;
            NPCDeactivateImmediate(gModelLoadedGobj->id_02);
            gModelLoadedGobj = 0;
            player->info_08->flags_08 &= ~8;
            if (anim) {
                ((uint8_t *)anim)[8] &= ~8;
            }
        }
        break;
    case 3:
        found = 0;
        info = ((SfMoGobj **)gGobjArray)[id]->info_08;
        for (i = 0; i < 2; i++) {
            if (gModelLoaded[i] == id) {
                gModelLoaded[i] = -1;
                found = 1;
            }
        }
        if (found) {
            info->model_10->flags_28 |= 0x800000;
            for (i = 0; i < gLevelGameObjCount; i++) {
                SfMoGobj *obj = ((SfMoGobj **)gGobjArray)[i];
                if (obj) {
                    info = obj->info_08;
                    if (info && info->model_10 && (info->model_10->flags_28 & 0x800000))
                        EGSDisplayDeleteAnim(gCameraArray, info);
                }
            }
        }
        break;
    case 1:
    case 2:
        hog = 0;
        {
            int32_t model = gameObjectsInfo_far[id].model_00;

            name = gameObjectsModelInfo_far[model].name_04;
            sprintf(path, "\\%s\\NPC.HOG;1", gLevelNames[gSysInfo[0]], model);
        }
        OpenHogForStreaming(path, gModelStreamHeader);
        gStreamingModelGobjID = id;
        gStreamingModelName = name;
        name[strlen(name) - 4] = 0;
        strcat(name, gModelHogExt);
        for (slot = 0; slot < 2; slot++) {
            if (gModelLoaded[slot] == -1) {
                hog = gModelHogs[slot];
                gModelLoaded[slot] = id;
                gStreamingModelSlot = slot;
                break;
            }
            if (gModelLoaded[slot] == id) {
                return;
            }
        }
        if (hog) {
            gStreamingHog = hog;
            StreamHogBlock(name, (SfAddress)hog, 0x4000, 0xCD00CD00, (SfAddress)ssModelOpCallback);
            if (op == 1) {
                StreamSynchronous();
            }
        }
        break;
    }
}