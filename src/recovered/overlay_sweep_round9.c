#include "sf/recovered.h"

/* Bulk sweep round 9: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* LevelLoadCallback: January SYPHON.MAP name. Per-frame loading callback: guarded by a re-entry flag, it updates text, animates the interface, draws and advances the loading bar. */
void LevelLoadCallback(void) {
    extern int32_t D_8016893C;
    extern uint32_t D_8016888C;
    extern int32_t D_8011F668;
    extern uint8_t *gInterface;
    extern int16_t gSysInfo;
    extern int32_t D_80168890[];
    extern uint8_t D_80169BC0[];
    extern void TextUpdate(void);
    extern void InterfaceAnimate(int32_t);
    extern void func_800C26D4(void *);
    extern void func_8015CA60(int32_t);
    extern void func_8001413C(int32_t, int32_t);
    int32_t frames;
    if (D_8016893C == 0) {
        D_8016893C = 1;
        D_8016888C++;
        D_8011F668++;
        TextUpdate();
        if (*(int32_t *)(gInterface + 0x64) == 0xD) {
            SF_SCRATCHPAD_CALL(InterfaceAnimate(0));
        }
        func_800C26D4(D_80169BC0);
        frames = D_80168890[gSysInfo];
        if (D_8016888C <= (uint32_t)(frames + 1)) {
            frames = (int32_t)(D_8016888C * 100) / frames;
            if (frames < 0x65) {
                func_8015CA60(frames);
            }
        }
        SF_SCRATCHPAD_CALL(func_8001413C(1, 0x7FFFFFFF));
        D_8016893C = 0;
    }
}

/* iLevFileInitSounds: January SYPHON.MAP name. Reads the level file initial-sound list (count, ids and two byte fields per entry), skipping 0xFE padding. */
void iLevFileInitSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet mLevelInitSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &mLevelInitSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}

/* iLevFileSOLMSounds: January SYPHON.MAP name. Same reader as iLevFileInitSounds for the start-of-level music sound list. */
void iLevFileSOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelSOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelSOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; bp = info->b; idp = info->ids;
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                uint8_t *next = cursor + 1;
                uint8_t *previous = cursor;
                *(uint8_t **)(file + 4) = next;
                cursor = next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, idp);
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        cursor = (*(uint8_t **)(file + 4))++;
        idp++;
        i++;
        *bp = cursor[1];
        (*(uint8_t **)(file + 4))++;
        bp++;
    if (i < n) goto next;
    }
}

/* CollisionDetectorInitParams: Copies the detector parameters, transforms the offset into the frame, makes it gobj-relative and resets the movement and rotation infos. */
int32_t CollisionDetectorInitParams(void *detector_view, const void *params_view, void *gobj)
{
    typedef struct { int32_t word[4]; } SfCdiQuad;
    typedef struct { int32_t word[3]; } SfCdiV3;
    typedef struct {
        SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t pad_16; int16_t h_18[4]; int32_t w_20[4];
        uint8_t move_30[128]; uint8_t rot_b0[128];
        int32_t z_130[3]; int32_t pad_13c; int32_t z_140[3]; int32_t pad_14c; int32_t z_150[3]; int32_t pad_15c;
        int32_t w_160; int32_t w_164; int32_t pad_168; int32_t w_16c;
    } SfCdiDetector;
    typedef struct { SfAddress frame_00; SfCdiQuad offset_04; int16_t h_14; int16_t h_16[4]; int16_t pad_1e; int32_t w_20[4]; } SfCdiParams;
    SfCdiV3 offset;
    SfCdiQuad position;
    SfCdiQuad zero = { { 0, 0, 0, 0 } };
    SfCdiDetector *det = (SfCdiDetector *)detector_view;
    SfCdiParams *params = (SfCdiParams *)params_view;

    if (det == 0)
        return 0;
    det->frame_00 = params->frame_00;
    det->offset_04 = params->offset_04;
    det->h_14 = params->h_14;
    det->h_18[0] = params->h_16[0];
    det->h_18[1] = params->h_16[1];
    det->h_18[2] = params->h_16[2];
    det->h_18[3] = params->h_16[3];
    det->w_20[0] = params->w_20[0];
    det->w_20[1] = params->w_20[1];
    det->w_20[2] = params->w_20[2];
    det->w_20[3] = params->w_20[3];
    EGSFrameTransformPoint((void *)&det->offset_04, (void *)det->frame_00, 0, (void *)&offset);
    if (gobj != 0) {
        MovementGobjGetPosition(gobj, (int32_t *)position.word);
        offset.word[0] -= position.word[0];
        offset.word[1] -= position.word[1];
        offset.word[2] -= position.word[2];
    }
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->move_30, (uint32_t)(uintptr_t)&offset);
    MovementBasicInfoReset((uint32_t)(uintptr_t)det->rot_b0, (uint32_t)(uintptr_t)&zero);
    det->z_130[0] = 0; det->z_130[1] = 0; det->z_130[2] = 0;
    det->z_140[0] = 0; det->z_140[1] = 0; det->z_140[2] = 0;
    det->z_150[0] = 0; det->z_150[1] = 0; det->z_150[2] = 0;
    det->w_160 = 0;
    det->w_164 = 0;
    det->w_16c = 0;
    return 1;
}

/* AnimateLevel: Title level-select panel animation: builds or deletes the two frame lines and animates the border and grid. */
int32_t AnimateLevel(int32_t arg0, int32_t arg1) {
    extern uint8_t D_8014BC88[];
    extern uint8_t D_80157388[];
    extern uint8_t D_801578F8[];
    extern uint8_t D_80157E68[];
    extern uint8_t *gInterface[];
    extern int32_t mData;
    uint8_t *line = gInterface[0] + 0xCC8;
    uint8_t *iface = line - 0xCC8;
    if (arg1 < 0) {
        return arg0 & 0xFF;
    }
    if (arg1 == 0) {
        if (arg0 & 0xFF) {
            TitleCallee_800621C4(0xE, (int32_t) D_8014BC88, (int32_t) D_80157388, (int32_t) D_801578F8, mData + 0x19CB4);
            TitleCallee_800623B8((int32_t) D_80157E68, 0x10, 0x12, -0x5A, 0x66, -0x5F, 0x58, 5, 6);
            iface = gInterface[0];
            line = iface + 0xCC8;
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x61FF99, 0x61FF99);
            EGSDisplayAddPoly(gTextCamera, (int32_t) line);
            line = iface + 0xCE0;
            EGSDisplayBuildLineF((int32_t) line, 0xB4645A, 0x58FF99, 0x61FF99);
            EGSDisplayAddPoly(gTextCamera, (int32_t) line);
        } else {
            EGSDisplayDeletePoly(gTextCamera, (int32_t) line);
            line = iface + 0xCE0;
            EGSDisplayDeletePoly(gTextCamera, (int32_t) line);
        }
    } else {
        *(int32_t *)(iface + 0xCD8) = (((-0x67 - (-(arg1 * 0x74) / 12)) & 0xFFFF) | 0x610000);
    }
    InterfaceAnimateBorder(arg1, 0xE, (int32_t) D_80157388, (int32_t) D_801578F8);
    InterfaceAnimateGrid(arg1, 0x10, 0x12, (int32_t) D_80157E68);
    return 1;
}

/* iRunSelection: Steps each selection-rectangle edge towards its target and writes the four corner coordinates. */
void iRunSelection(int32_t index)
{
    typedef struct SfTitleSelRect {
        int16_t c[4];
    } SfTitleSelRect;
    typedef struct SfTitleSelCorners {
        uint8_t unknown_00[16];
        int32_t xy[4];
    } SfTitleSelCorners;
    typedef struct SfTitleSelection {
        SfTitleSelRect current[2];
        SfTitleSelRect target[2];
        SfTitleSelRect step[2];
    } SfTitleSelection;
    extern SfTitleSelection mTitleSelection;
    extern SfTitleSelCorners mTitleSelectionCorners[];
#define SF_ABS(v) ((v) < 0 ? -(v) : (v))
    SfTitleSelRect *current = &mTitleSelection.current[index];
    SfTitleSelRect *target = &mTitleSelection.target[index];
    SfTitleSelRect *step = &mTitleSelection.step[index];
    SfTitleSelCorners *corners;
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;

    if (SF_ABS(step->c[0]) > SF_ABS(current->c[0] - target->c[0])) {
        current->c[0] = target->c[0];
        step->c[0] = 0;
    } else {
        current->c[0] += step->c[0];
    }
    if (SF_ABS(step->c[1]) > SF_ABS(current->c[1] - target->c[1])) {
        current->c[1] = target->c[1];
        step->c[1] = 0;
    } else {
        current->c[1] += step->c[1];
    }
    if (SF_ABS(step->c[2]) > SF_ABS(current->c[2] - target->c[2])) {
        current->c[2] = target->c[2];
        step->c[2] = 0;
    } else {
        current->c[2] += step->c[2];
    }
    if (SF_ABS(step->c[3]) > SF_ABS(current->c[3] - target->c[3])) {
        current->c[3] = target->c[3];
        step->c[3] = 0;
    } else {
        current->c[3] += step->c[3];
    }
    x = current->c[0] >> 6;
    y = current->c[1] >> 6;
    w = current->c[2] >> 6;
    h = current->c[3] >> 6;
    corners = &mTitleSelectionCorners[index];
    corners->xy[0] = (x & 0xffff) | (y << 16);
    corners->xy[1] = ((x + w) & 0xffff) | (y << 16);
    corners->xy[2] = (x & 0xffff) | ((y + h) << 16);
    corners->xy[3] = ((x + w) & 0xffff) | ((y + h) << 16);
#undef SF_ABS
}

/* iModifyMpMain: January SYPHON.MAP name. Steps the multiplayer arena (wrapping at 20) or the second main option (wrapping at 100), then redraws. */
void iModifyMpMain(int32_t player, int32_t dir)
{


    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern void Title2InitializeMpMain_B144(int32_t player);
    extern void iChangeMpGeneric(int, int, int);
    uint8_t *arena;
    int32_t delta;

    delta = -1;
    arena = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (*arena + delta < 0) {
            *arena = delta + 20;
        } else {
            *arena += delta;
            if (*arena >= 20)
                *arena = 0;
        }
        break;
    case 1:
        if (gMpGameInfo[137] + delta < 0) {
            gMpGameInfo[137] = 99;
        } else {
            gMpGameInfo[137] += delta;
            if (gMpGameInfo[137] >= 100)
                gMpGameInfo[137] = 0;
        }
        break;
    case 2:
        break;
    }
    Title2InitializeMpMain_B144(player);
    iChangeMpGeneric(player, mCurItem[player], 0);
}

/* iModifyMpOptions: January SYPHON.MAP name. Changes the selected multiplayer option (flags, split direction, three volumes, stereo), then redraws. */
void iModifyMpOptions(int32_t player, int32_t dir)
{


    extern int32_t mCurItem[2];
    extern uint8_t gMpGameInfo[];
    extern uint8_t gSplitVertical;
    extern void SysSoundSetMasterVolume(int32_t channel, int32_t volume);
    extern void SysSoundSetStereoFlag(int32_t flag);
    extern void iInitializeMpOptions(int32_t player);
    extern void iChangeMpOptions(int32_t player, int32_t option);
    uint8_t *info;
    int32_t delta;

    delta = -1;
    info = &gMpGameInfo[136];
    if (dir == 1)
        delta = 1;
    switch (mCurItem[player]) {
    case 0:
        if (dir == 1)
            info[4] |= 1;
        else
            info[4] &= ~1;
        break;
    case 1:
        if (dir == 1)
            gSplitVertical = 1;
        else
            gSplitVertical = 0;
        break;
    case 2:
        if (info[5] + delta > 0 && info[5] + delta < 128)
            info[5] += delta;
        SysSoundSetMasterVolume(0, info[5]);
        break;
    case 3:
        if (info[6] + delta > 0 && info[6] + delta < 128)
            info[6] += delta;
        SysSoundSetMasterVolume(1, info[6]);
        break;
    case 4:
        if (info[7] + delta > 0 && info[7] + delta < 128)
            info[7] += delta;
        SysSoundSetMasterVolume(2, info[7]);
        break;
    case 5:
        SysSoundSetStereoFlag(dir == 1);
        break;
    }
    iInitializeMpOptions(player);
    iChangeMpOptions(player, mCurItem[player]);
}
