#include "sf/recovered.h"

/* More INIT.OVL routines recovered by agent ovl-a (SYPHON.MAP names). */

void SpriteCreateMap(uint8_t *tim, int32_t index)
{
    typedef struct {
        uint32_t mode;
        uint16_t tpage;
        uint8_t u, v;
        uint16_t w, h;
        uint16_t clutX, clutY;
    } SfSpriteMap;
    extern SfSpriteMap gMapList[];
    SfSpriteMap *map = &gMapList[index];
    int32_t mode = *(uint32_t *)(tim + 12) & 3;
    uint32_t y = *(uint16_t *)(tim + 18);
    uint32_t x = *(uint16_t *)(tim + 16);
    int32_t tpage;
    int32_t shift;
    map->mode = mode << 24;
    tpage = (mode << 7) | ((y >> 4) & 0x10) | ((x & 0x3FF) >> 6) | ((y & 0x200) << 2);
    map->tpage = tpage & 0x1F;
    shift = 2 - mode;
    map->u = (*(int16_t *)(tim + 16) - ((tpage & 0xF) << 6)) << shift;
    map->v = *(uint16_t *)(tim + 18);
    map->w = *(uint16_t *)(tim + 20) << shift;
    map->h = *(uint16_t *)(tim + 22);
    map->clutX = *(uint16_t *)(tim + 28);
    map->clutY = *(uint16_t *)(tim + 30);
}

void iLevelTextureAnimationInit(void)
{
    typedef struct {
        uint8_t unknown_00[4];
        int32_t count;
        uint8_t frames[64];
        uint8_t unknown_48[16];
        uint8_t field_58;
        uint8_t field_59;
        uint8_t unknown_5a[2];
    } SfLevelTextureAnimation;
    extern SfLevelTextureAnimation gTextureAnimations[8];
    extern uint8_t *EGSDisplayInitTextureAnimation(SfLevelTextureAnimation *animation, uint8_t *frames,
                                                   int32_t count, uint8_t *extra, int32_t flags);
    int32_t i;
    for (i = 0; i < 8; i++) {
        uint8_t *animation;
        if (gTextureAnimations[i].count <= 0) {
            break;
        }
        animation = EGSDisplayInitTextureAnimation(&gTextureAnimations[i], gTextureAnimations[i].frames,
                                                   gTextureAnimations[i].count,
                                                   gTextureAnimations[i].unknown_48, 0);
        animation[6] = gTextureAnimations[i].field_59;
        animation[5] = gTextureAnimations[i].field_58;
    }
}

void iFinishElevatorSwitchInit(uint8_t *object)
{
    extern SfAddress *gGobjArray;
    extern uint8_t *gameObjectsModelInfo;
    extern void GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(SfAddress target, SfAddress source);
    int32_t link = *(int32_t *)(gameObjectsInfo + *(int16_t *)(object + 2) * 76 + 48);
    if (link != -1) {
        uint8_t *gobj = (uint8_t *)(uintptr_t)gGobjArray[link];
        if (gobj[38] == 12) {
            int32_t model = *(int32_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76);
            if (*(uint8_t *)(uintptr_t)*(SfAddress *)(gameObjectsModelInfo + model * 20 + 4) != 0) {
                GAMESYS_CREATE_FRAME_WITH_HIERARCHY_AND_COPY_MATRIX(*(SfAddress *)(object + 8) + 12,
                    *(SfAddress *)(uintptr_t)(*(SfAddress *)(gobj + 8) + 12));
            }
        }
    }
}

void SetupMultiplayer(void)
{
    typedef struct {
        SfAddress gobj;
        uint8_t unknown_004[212];
        SfAddress interface;
        uint8_t unknown_0dc[4];
        SfAddress camera;
        uint8_t unknown_0e4[1144];
    } SfPlayerInfo1372;
    extern SfPlayerInfo1372 gPlayerInfo[2];
    extern void EGSDisplaySplitScreen(SfAddress first, SfAddress second);
    extern void InterfaceSetClientRegion(SfAddress interface, SfAddress region);
    SfPlayerInfo1372 *first = &gPlayerInfo[0];
    SfPlayerInfo1372 *second = &gPlayerInfo[1];
    if (second->gobj != 0) {
        gMultiPlayerFlag = 1;
    } else {
        gMultiPlayerFlag = 0;
    }
    if (gMultiPlayerFlag) {
        EGSDisplaySplitScreen(*(SfAddress *)(uintptr_t)(gPlayerInfo[0].gobj + 8),
                              *(SfAddress *)(uintptr_t)(gPlayerInfo[1].gobj + 8));
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
        InterfaceSetClientRegion(second->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)second->camera + 12));
    } else {
        InterfaceSetClientRegion(first->interface,
            *(SfAddress *)(uintptr_t)(*(SfAddress *)(uintptr_t)first->camera + 12));
    }
}