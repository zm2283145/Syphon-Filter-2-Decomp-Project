#include "sf/recovered.h"

/* SavePrepareMemoryCardSave: SYPHON.MAP name by position (SF2 port of the SF3 main-b source; SF2 order: before SaveVerifyData).
 * Builds the memory-card image: version 3, the saved options (pad map, display flags, ambient light level, volumes,
 * stereo, difficulty, continue flag, screen offset, timer), the 43 start-of-level slots (SF2: 152-byte records), the player data and the
 * level data, then an xor and a sum checksum over the image; returns the image size. Mirror of SaveMemoryCardLoaded;
 * option field names are authored, gGameOptionFlags and gSaveContinueFlag are guessed names. */

int32_t SavePrepareMemoryCardSave(uint8_t *data)
{
    typedef struct SfSaveOptions {
        uint32_t flag0 : 1;
        uint32_t stereo : 1;
        uint32_t cont : 1;
        uint32_t flag3 : 1;
        uint32_t flag4 : 1;
        uint32_t pad5 : 3;
        uint32_t light : 6;
        uint32_t hard : 1;
        uint32_t pad15 : 1;
        uint8_t volume[3];
        uint8_t joy[8];
        uint8_t pad_0d;
        int16_t screen_x;
        int16_t screen_y;
        uint8_t pad_12[2];
        int32_t timer;
    } SfSaveOptions;

    typedef struct SfSaveImage {
        int32_t version;
        SfSaveOptions options;
        uint8_t sol[43][152];
        uint8_t player[152];
        uint8_t level[1];
    } SfSaveImage;

    typedef struct SfGameOptionFlags {
        uint32_t pad0 : 9;
        uint32_t flag9 : 1;
        uint32_t flag10 : 1;
        uint32_t flag11 : 1;
        uint32_t pad12 : 20;
    } SfGameOptionFlags;

    extern uint8_t mSolData[43][152];

    extern uint8_t mPlayerData[];

    extern uint8_t mLevelData[];

    extern int32_t gJoyMap[8];

    extern SfGameOptionFlags gGameOptionFlags;

    extern int32_t gAmbientLight;

    extern int16_t gScreenOffset[2];

    extern uint8_t gDifficultyHard;

    extern int32_t gSaveTimer;

    extern int32_t gSaveContinueFlag;

    extern int32_t SysSoundGetStereoFlag(void);
    uint32_t check_xor = 0;
    uint32_t check_sum = 0;
    SfSaveImage *save = (SfSaveImage *)data;
    int32_t i;
    uint32_t *word;
    uint32_t *end;

    save->version = 3;
    for (i = 0; i < 8; i++) {
        save->options.joy[i] = gJoyMap[i];
    }
    save->options.flag0 = gGameOptionFlags.flag9;
    save->options.flag3 = gGameOptionFlags.flag10;
    save->options.flag4 = gGameOptionFlags.flag11;
    for (i = 0; i < 43; i++) {
        EGSMiscMemcpy(save->sol[i], mSolData[i], 38);
    }
    EGSMiscMemcpy(save->player, mPlayerData, 38);
    EGSMiscMemcpy(save->level, mLevelData, 1589);
    save->options.light = gAmbientLight;
    save->options.volume[0] = SysSoundGetMasterVolume(0);
    save->options.volume[1] = SysSoundGetMasterVolume(1);
    save->options.volume[2] = SysSoundGetMasterVolume(2);
    save->options.stereo = SysSoundGetStereoFlag();
    save->options.hard = gDifficultyHard;
    save->options.cont = gSaveContinueFlag;
    save->options.screen_x = gScreenOffset[0];
    save->options.screen_y = gScreenOffset[1];
    save->options.timer = gSaveTimer;
    end = (uint32_t *)((uint8_t *)save + 13176);
    for (word = (uint32_t *)save; word < end; word++) {
        check_sum += *word;
        check_xor ^= *word;
    }
    *(uint32_t *)((uint8_t *)save + 13176) = check_xor;
    *(uint32_t *)((uint8_t *)save + 13180) = check_sum;
    return 13184;
}