#include "sf/recovered.h"

/* INIT.OVL routines recovered by agent ovl-a.  Function and global names are
 * the prototype SYPHON.MAP names. */

void SpriteCreateFootFx(SfAddress arg)
{
    extern SfAddress gFootFxTextureFnames;
    extern uint8_t gFootFxTextureList[];
    extern void SpriteInitTextureRam(SfAddress arg, SfAddress fnames, uint8_t *list);
    SpriteInitTextureRam(arg, gFootFxTextureFnames, gFootFxTextureList);
    SpriteInitTextureRam(arg, (&gFootFxTextureFnames)[1], gFootFxTextureList + 44);
}

void InterfaceHealthMeterTexture(uint8_t *texture)
{
    typedef struct {
        uint8_t unknown_000[20];
        int16_t clut[256];
        int16_t rect[4];
    } SfInterfaceMeterView;
    extern SfInterfaceMeterView gInterface;
    extern void memcpy(void *dest, SfAddress source, int32_t size);
    int16_t *clut;
    int32_t i;
    gInterface.rect[0] = *(int16_t *)(texture + 28);
    gInterface.rect[1] = *(int16_t *)(texture + 30);
    gInterface.rect[2] = *(int16_t *)(texture + 32);
    gInterface.rect[3] = *(int16_t *)(texture + 34);
    memcpy(gInterface.clut, *(SfAddress *)(texture + 36), gInterface.rect[2] * 2);
    clut = gInterface.clut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF) {
            *clut |= 0x8000;
        }
    }
}


void iLevelSoundStartAmbients(void)
{
    typedef struct {
        int32_t count;
        int16_t song[8];
        uint8_t channel[8];
        uint8_t periodic[8];
    } SfLevelInitSounds;
    extern SfLevelInitSounds mLevelInitSounds;
    extern void SysPlaySong(int32_t channel, int32_t song, int32_t a, int32_t b);
    extern void SysSoundPlayPeriodicSong(int32_t channel, int32_t song, int32_t a, int32_t b);
    int32_t count = mLevelInitSounds.count;
    int32_t i;
    for (i = 0; i < count; i++) {
        if (mLevelInitSounds.periodic[i] == 0) {
            SysPlaySong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        } else {
            SysSoundPlayPeriodicSong(mLevelInitSounds.channel[i], mLevelInitSounds.song[i], 0, 0);
        }
    }
}