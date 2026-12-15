#include "sf/recovered.h"

int32_t LoadHogFile(const char *directory, const char *stem,
                    SfAddress *hog, uint32_t parameter)
{
    extern const char loadHogFormat_80158AB0[];
    char path[32];
    sprintf(path, loadHogFormat_80158AB0, directory, stem);
    return EGSHogOpen(path, parameter, hog) == 0;
}

/* LevelLoadWorldBin: Loads the level world binary (from the already loaded level image or from disc by name), publishes its header counts and section pointers (model info, objects, activation lists, generators, hotbox flags, sector info) and relocates every section's internal offsets, initialising each terrain generator. */
void LevelLoadWorldBin(uint8_t inMemory)
{
    struct WorldHdr { int32_t f0; int32_t numSectors; int32_t objCount; int32_t modelCount; int32_t genCount; int32_t allocLen; int32_t f18; int32_t modelOff; int32_t goiOff; int32_t actOff; int32_t genOff; int32_t sectorOff; int32_t f30; };
    struct Loaded { uint8_t pad00[0xc]; int32_t fc; uint8_t pad10[0x20]; int32_t f30; };
    struct GMI { int32_t f0; int32_t f4; int32_t f8; int32_t fc; int32_t f10; };
    struct GOI { uint8_t pad00[0x2c]; int32_t f2c; uint8_t pad30[0x1c]; };
    struct Gen { int32_t f0; uint8_t f4; uint8_t pad05[3]; int32_t *f8; int32_t fc; };
    struct Act { int32_t count; int32_t *list; };
    struct SectorInfo { int32_t f0; int32_t f4; };
    extern struct Loaded *D_8011F598;
    extern struct WorldHdr *D_8011F5A4;
    extern int16_t gSysInfo;
    extern char *D_8010C874[];
    extern char D_80158AC0[];
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern int32_t gNumSectors;
    extern int32_t gLevelGameObjCount;
    extern int32_t D_8011F560;
    extern int32_t gNPCGeneratorCount;
    extern int32_t initAllocLength_8011F24C;
    extern int32_t D_8011F568;
    extern struct Act *objActivationList;
    extern struct Gen *generatorInfo;
    extern int32_t *gbfHotboxOn;
    extern struct SectorInfo *D_8011F58C;
    extern int32_t SysLoadData(char *name, struct WorldHdr **out, int32_t a);
    extern void NPCInitTerrainGenerator(int32_t index);
    char buf[32];
    int32_t base;
    int32_t i, j;
    struct WorldHdr *hdr;
    struct Gen *g;

    if (inMemory) {
        D_8011F5A4 = (struct WorldHdr *)(D_8011F598->f30 + D_8011F598->fc);
        base = (int32_t)D_8011F5A4;
    } else {
        sprintf(buf, D_80158AC0, D_8010C874[gSysInfo], D_8010C874[gSysInfo]);
        SysLoadData(buf, &D_8011F5A4, 0);
        base = (int32_t)D_8011F5A4;
    }
    hdr = D_8011F5A4;
    gNumSectors = hdr->numSectors;
    gLevelGameObjCount = hdr->objCount;
    D_8011F560 = hdr->modelCount;
    gNPCGeneratorCount = hdr->genCount;
    initAllocLength_8011F24C = hdr->allocLen;
    D_8011F568 = hdr->f18;
    gGMI = (struct GMI *)(base + hdr->modelOff);
    gGOI = (struct GOI *)(base + hdr->goiOff);
    objActivationList = (struct Act *)(base + hdr->actOff);
    if (gNPCGeneratorCount > 0)
        generatorInfo = (struct Gen *)(base + hdr->genOff);
    else
        generatorInfo = 0;
    gbfHotboxOn = &D_8011F5A4->f30;
    D_8011F58C = (struct SectorInfo *)(base + D_8011F5A4->sectorOff);
    for (i = 0; i < D_8011F560; i++) {
        gGMI[i].f4 = base + gGMI[i].f4;
        gGMI[i].fc = base + gGMI[i].fc;
    }
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (gGOI[i].f2c != 0)
            gGOI[i].f2c = base + gGOI[i].f2c;
    }
    for (i = 0; i < gNPCGeneratorCount; i++) {
        g = &generatorInfo[i];
        NPCInitTerrainGenerator(i);
        g->f8 = (int32_t *)(base + (int32_t)g->f8);
        g->fc = base + g->fc;
        { int32_t k; for (k = 0; k < g->f4; k++) g->f8[k] = base + g->f8[k]; }
    }
    for (i = 0; i < gNumSectors; i++) {
        objActivationList[i].list = (int32_t *)(base + (int32_t)objActivationList[i].list);
        D_8011F58C[i].f4 = base + D_8011F58C[i].f4;
        for (j = 0; j < objActivationList[i].count; j++)
            objActivationList[i].list[j] = (int32_t)&gGOI[objActivationList[i].list[j]];
    }
}

/* iLevelLoadDatFileInit: Level data-file reader init: clears the tick/objective counters, runs PickupInitData, ObjectInitData and NPCInitData, then resets the texture animations, briefings, the objective and subobjective tables (mLevelObjectives), the 26-byte table at 0x8012B094, the init/SOLM/EOLM and ambient-object sound tables and the common string state. */
void iLevelLoadDatFileInit(void)
{
    struct TexAnim { int32_t f0; int32_t count; uint8_t pad08[0x54]; };
    struct Briefing { uint8_t pad00[0xc]; int32_t fc; uint8_t pad10[8]; };
    struct LevelObjectives {
        int32_t count; int32_t f04; int32_t f08; int32_t f0c; int32_t f10; int32_t f14; int32_t f18; int32_t f1c; int32_t f20; int32_t subcount;
        int32_t a[10]; int16_t b[10]; int16_t c[10]; uint8_t d[10]; uint8_t e[10]; uint8_t f[10]; uint8_t pad96[0x2a];
        int16_t x[6]; int16_t y[6]; uint8_t z[6]; uint8_t padde[0x1a];
        int32_t type[2]; int32_t num[2]; int32_t found[2]; int16_t ids[2][4]; uint8_t g[2]; uint8_t h[2];
    };
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern uint32_t mNextTickAllowMsgMissionFailed;
    extern int32_t mNextTickAllowMsgIncompleteObjectives;
    extern int32_t mLastTickAddedObjectives;
    extern struct TexAnim gTextureAnimations[];
    extern struct Briefing D_801282CC[];
    extern struct Briefing *gBriefings;
    extern struct LevelObjectives mLevelObjectives;
    extern struct LevelObjectives *gObjectives;
    extern uint8_t D_8012B094[];
    extern int32_t mLevelInitSounds;
    extern int32_t gLevelSOLMSounds;
    extern int32_t gLevelEOLMSounds;
    extern LevelSoundSet D_8016A3D0;
    extern int32_t InitGlobal_80168AE4;
    extern int32_t D_8011F674;
    extern char *D_8011F688;
    extern void PickupInitData(void);
    extern void ObjectInitData(void);
    extern void NPCInitData(void);
    int32_t i, j;

    gExeTick = 0;
    mNextTickAllowMsgMissionFailed = 0;
    mNextTickAllowMsgIncompleteObjectives = 0;
    mLastTickAddedObjectives = 0;
    PickupInitData();
    ObjectInitData();
    NPCInitData();
    for (i = 0; i < 8; i++)
        gTextureAnimations[i].count = 0;
    gBriefings = D_801282CC;
    for (i = 0; i < 2; i++)
        D_801282CC[i].fc = 0;
    gObjectives = &mLevelObjectives;
    for (i = 0; i < 10; i++) {
        mLevelObjectives.a[i] = -1;
        mLevelObjectives.b[i] = -1;
        mLevelObjectives.c[i] = -1;
        mLevelObjectives.d[i] = 0;
        mLevelObjectives.e[i] = 0;
        mLevelObjectives.f[i] = 0;
    }
    for (i = 0; i < 2; i++) {
        mLevelObjectives.num[i] = 0;
        mLevelObjectives.found[i] = 0;
        for (j = 0; j < 4; j++)
            mLevelObjectives.ids[i][j] = -1;
        mLevelObjectives.type[i] = -1;
        mLevelObjectives.g[i] = 0;
        mLevelObjectives.h[i] = 0;
    }
    for (i = 0; i < 6; i++) {
        mLevelObjectives.x[i] = -1;
        mLevelObjectives.y[i] = -1;
        mLevelObjectives.z[i] = 0;
    }
    mLevelObjectives.count = 0;
    mLevelObjectives.subcount = 0;
    mLevelObjectives.f18 = 0;
    mLevelObjectives.f04 = 0;
    mLevelObjectives.f08 = 0;
    mLevelObjectives.f0c = 0;
    mLevelObjectives.f10 = 0;
    mLevelObjectives.f14 = -1;
    mLevelObjectives.f1c = 0;
    mLevelObjectives.f20 = 0;
    for (i = 0; i < 26; i++)
        D_8012B094[i] = 23;
    mLevelInitSounds = 0;
    gLevelSOLMSounds = 0;
    gLevelEOLMSounds = 0;
    D_8016A3D0.count = 0;
    for (i = 0; i < 8; i++) {
        D_8016A3D0.info.ids[i] = -1;
        D_8016A3D0.info.ids2[i] = -1;
        D_8016A3D0.info.a[i] = 0;
        D_8016A3D0.info.b[i] = 0;
    }
    InitGlobal_80168AE4 = 0;
    D_8011F674 = 0;
    *D_8011F688 = 0;
}

void iLoadCommonDatFileInit(void)
{
    extern uint32_t InitArray_8013867C;
    extern uint32_t InitArray_801385D0;
    extern uint32_t InitArray_80138304;
    extern int8_t InitBytes_8012B0BC[];
    uint32_t *words;
    int32_t j;
    int32_t i;
    uint32_t *row;
    int32_t zero = 0;
    i = 42;
    words = &InitArray_8013867C;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 31;
    words = &InitArray_801385D0;
    do { *words = zero; i--; words--; } while (i >= 0);
    i = 0;
    do {
        row = &InitArray_80138304 + i * 4;
        j = 3;
        words = row + 3;
        do { *words = zero; j--; words--; } while (j >= 0);
        i++;
    } while (i < 36);
    for (i = 0; i < 43; i++) {
        InitBytes_8012B0BC[i] = -1;
        InitBytes_8012B0BC[i + 43] = -1;
    }
}

/* Adapted from the SF3 project level_dat_overlay.c (MIT, Timur Gagiev, 2026).
 * Both complete bodies independently match the SF2 NTSC-U retail overlays. */
void iLevelDatGetShort(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 2;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

void iLevelDatGetLong(uint8_t *state, uint8_t *out)
{
    uint8_t *end = out + 4;
    do {
        *out = **(uint8_t **)(state + 4);
        ++*(uint8_t **)(state + 4);
        ++out;
    } while (out < end);
}

/* Claude overlay matcher round co14: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iLevFileTextures: Level-file texture-animation section reader: for each entry skips 0xFE padding, reads the two ids, two flag bytes and the frame count, then up to 16 frame pairs (zeroing the unused ones after reading them) and up to 16 per-frame flag bytes. */
void iLevFileTextures(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        int16_t id;
        int16_t id2;
        int32_t count;
        struct { int16_t a, b; } pair[16];
        uint8_t flag[16];
        uint8_t b88;
        uint8_t b89;
        uint8_t pad[2];
    } LevelTexture;
    extern LevelTexture gTextureAnimations[];
    extern void iLevelDatGetShort();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    LevFile *f = file;
    int32_t i, j, n, cnt;
    int16_t v;
    uint8_t b;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gTextureAnimations[i].id);
        iLevelDatGetShort(f, &gTextureAnimations[i].id2);
        iLevelDatGetByte(f, &gTextureAnimations[i].b88);
        iLevelDatGetByte(f, &gTextureAnimations[i].b89);
        iLevelDatGetShort(f, &v);
        cnt = v;
        gTextureAnimations[i].count = cnt;
        for (j = 0; j < cnt; j++) {
            iLevelDatGetShort(f, &gTextureAnimations[i].pair[j].a);
            iLevelDatGetShort(f, &gTextureAnimations[i].pair[j].b);
        }
        for (; j < 16; j++) {
            iLevelDatGetShort(f, &v);
            iLevelDatGetShort(f, &v);
            gTextureAnimations[i].pair[j].a = 0;
            gTextureAnimations[i].pair[j].b = 0;
        }
        for (j = 0; j < cnt; j++)
            iLevelDatGetByte(f, &gTextureAnimations[i].flag[j]);
        for (; j < 16; j++) {
            iLevelDatGetByte(f, &b);
            gTextureAnimations[i].flag[j] = 0;
        }
    }
}

/* iLevFileBriefing: Level-file briefing section reader: for each entry skips 0xFE padding, reads three briefing strings, the count of extra strings and that many extra strings. */
void iLevFileBriefing(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { char *text[3]; int32_t count; char *extra[2]; } LevelBriefing;
    extern LevelBriefing D_801282CC[];
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, j, n, m;
    uint8_t c;

    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        for (j = 0; j < 3; j++)
            iLevelDatGetString(f, &D_801282CC[i].text[j]);
        iLevelDatGetByte(f, &c);
        m = c;
        D_801282CC[i].count = m;
        for (j = 0; j < m; j++)
            iLevelDatGetString(f, &D_801282CC[i].extra[j]);
    }
}

/* iLevFileObjectives: Level-file objective section reader: stores the objective count, then per entry skips 0xFE padding, reads the objective index and active flag (adding active objectives), three byte fields, a byte value widened to a word, two shorts and the objective string. */
void iLevFileObjectives(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        int32_t count;
        int32_t f04, f08, f0c, f10, f14, f18, f1c, f20, f24;
        int32_t a28[10];
        int16_t b50[10];
        int16_t c64[10];
        uint8_t d78[10];
        uint8_t e82[10];
        uint8_t f8c[10];
        char *str[10];
    } LevelObjectives;
    extern LevelObjectives mLevelObjectives;
    extern void LevelObjectiveAdd();
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n, idx;
    uint8_t c;
    uint8_t flag;

    mLevelObjectives.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &flag);
        if (flag)
            LevelObjectiveAdd(idx, -1);
        iLevelDatGetByte(f, &mLevelObjectives.f8c[idx]);
        iLevelDatGetByte(f, &c);
        mLevelObjectives.a28[idx] = c;
        iLevelDatGetByte(f, &mLevelObjectives.e82[idx]);
        iLevelDatGetByte(f, &mLevelObjectives.d78[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.b50[idx]);
        iLevelDatGetShort(f, &mLevelObjectives.c64[idx]);
        iLevelDatGetString(f, &mLevelObjectives.str[idx]);
    }
}

/* iLevFileSubobjectives: Level-file subobjective section reader: stores the subobjective count, then per entry skips 0xFE padding, reads the objective index and two bytes, records the index, reads three strings (pointing the objective's text at the entry's buffer unless the first string is ".") and two more strings. */
void iLevFileSubobjectives(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        int32_t count;
        uint8_t pad04[0x20];
        int32_t subCount;
        uint8_t pad28[0x70];
        char *str[10];
        uint8_t padC0[0x38];
        int32_t subObjective[2];
        uint8_t pad100[0x20];
        uint8_t k120[2];
        uint8_t l122[2];
        char *text0[2];
        char *text1[2];
        char *text2[2];
        char *text3[2];
        char *text4[2];
        char buffer[2][256];
    } LevelObjectives;
    extern LevelObjectives mLevelObjectives;
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n, idx;
    uint8_t c;

    mLevelObjectives.subCount = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &mLevelObjectives.k120[i]);
        iLevelDatGetByte(f, &mLevelObjectives.l122[i]);
        mLevelObjectives.subObjective[i] = idx;
        iLevelDatGetString(f, &mLevelObjectives.text0[i]);
        iLevelDatGetString(f, &mLevelObjectives.text1[i]);
        iLevelDatGetString(f, &mLevelObjectives.text2[i]);
        if (mLevelObjectives.text0[i][0] != '.' || mLevelObjectives.text0[i][1] != 0)
            mLevelObjectives.str[idx] = mLevelObjectives.buffer[i];
        iLevelDatGetString(f, &mLevelObjectives.text3[i]);
        iLevelDatGetString(f, &mLevelObjectives.text4[i]);
    }
}

/* Claude overlay matcher round co7: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata.
 * Rewritten in round 6 in the plain reader style of co14 (LevFile struct, nested auto inline byte/string readers):
 * no volatile qualifiers and no register hints remain; every routine is still exact. */

/* iLevFileParameters: Level-file parameters section reader: per entry reads an objective index and flag (marking the objective bit in gObjectives), then two shorts, a byte and a string for that index. */
void iLevFileParameters(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; uint8_t pad[164]; int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[8]; } LevelParamSet;
    typedef struct { uint8_t pad[32]; uint32_t mask; } ObjectiveState;
    extern LevelParamSet D_80127CB8;
    extern ObjectiveState *gObjectives;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n, idx;
    uint8_t c;
    uint8_t flag;

    D_80127CB8.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetByte(f, &c);
        idx = c;
        iLevelDatGetByte(f, &flag);
        if (flag && gObjectives)
            gObjectives->mask |= 1 << idx;
        iLevelDatGetShort(f, &D_80127CB8.ids[idx]);
        iLevelDatGetShort(f, &D_80127CB8.ids2[idx]);
        iLevelDatGetByte(f, &D_80127CB8.a[idx]);
        iLevelDatGetString(f, &D_80127CB8.str[idx]);
    }
}

/* iLevFileUseStrings: Level-file use-strings section reader: per entry three shorts and two strings into gUseStringTable. */
void iLevFileUseStrings(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[25]; int16_t ids2[25]; int16_t ids3[25]; char *str1[25]; char *str2[25]; } LevelStringSet;
    extern LevelStringSet gUseStringTable;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n;

    gUseStringTable.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gUseStringTable.ids[i]);
        iLevelDatGetShort(f, &gUseStringTable.ids2[i]);
        iLevelDatGetShort(f, &gUseStringTable.ids3[i]);
        iLevelDatGetString(f, &gUseStringTable.str1[i]);
        iLevelDatGetString(f, &gUseStringTable.str2[i]);
    }
}

/* iLevFileLockStrings: Level-file lock-strings section reader: per entry two shorts and one string into gLockedStringTable. */
void iLevFileLockStrings(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringSet;
    extern LevelStringSet gLockedStringTable;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n;

    gLockedStringTable.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gLockedStringTable.ids[i]);
        iLevelDatGetShort(f, &gLockedStringTable.ids2[i]);
        iLevelDatGetString(f, &gLockedStringTable.str[i]);
    }
}

/* iLevFileObjectStrings: Level-file object-strings section reader: per entry two shorts and one string into gObjectStringTable. */
void iLevFileObjectStrings(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringSet;
    extern LevelStringSet gObjectStringTable;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n;

    gObjectStringTable.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gObjectStringTable.ids[i]);
        iLevelDatGetShort(f, &gObjectStringTable.ids2[i]);
        iLevelDatGetString(f, &gObjectStringTable.str[i]);
    }
}

/* iLevFileNpcStrings: Level-file NPC-strings section reader: per entry two shorts, a byte and a string into gSpecialNPCTable. */
void iLevFileNpcStrings(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[6]; } LevelStringSet;
    extern LevelStringSet gSpecialNPCTable;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n;

    gSpecialNPCTable.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gSpecialNPCTable.ids[i]);
        iLevelDatGetShort(f, &gSpecialNPCTable.ids2[i]);
        iLevelDatGetByte(f, &gSpecialNPCTable.a[i]);
        iLevelDatGetString(f, &gSpecialNPCTable.str[i]);
    }
}

/* iLevFileUseObjectSounds: Level-file use-object sounds section reader: per entry three sound-id shorts, a byte and a word-sized byte value into gObjectSoundTable. */
void iLevFileUseObjectSounds(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[8]; int16_t ids2[8]; int16_t ids3[8]; uint8_t a[8]; int32_t b[8]; } LevelSoundSet;
    extern LevelSoundSet gObjectSoundTable;
    extern void iLevelDatGetShort();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    LevFile *f = file;
    int32_t i, n;
    uint8_t c;

    gObjectSoundTable.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gObjectSoundTable.ids[i]);
        iLevelDatGetShort(f, &gObjectSoundTable.ids2[i]);
        iLevelDatGetShort(f, &gObjectSoundTable.ids3[i]);
        iLevelDatGetByte(f, &gObjectSoundTable.a[i]);
        iLevelDatGetByte(f, &c);
        gObjectSoundTable.b[i] = c;
    }
}

/* iLevFileAmbientObjectSounds: Level-file ambient-object sounds section reader: per entry two shorts and two bytes into the table at 0x8016A3D0. */
void iLevFileAmbientObjectSounds(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundSet;
    extern LevelSoundSet D_8016A3D0;
    extern void iLevelDatGetShort();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    LevFile *f = file;
    int32_t i, n;

    D_8016A3D0.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &D_8016A3D0.ids[i]);
        iLevelDatGetShort(f, &D_8016A3D0.ids2[i]);
        iLevelDatGetByte(f, &D_8016A3D0.a[i]);
        iLevelDatGetByte(f, &D_8016A3D0.b[i]);
    }
}

/* init_01D44: Reads a count of level-data entries, skipping 254 padding bytes, and stores each short value into a byte-indexed table. */
void init_01D44(uint8_t *s)
{
    typedef struct { uint16_t a; uint8_t b; } Ent;
    extern void iLevelDatGetShort(uint8_t *, Ent *);
    extern uint8_t D_8012B094[];
    int32_t i;
    int32_t n = *(int16_t *)s;
    Ent e;

    for (i = 0; i < n; i++) {
        while (**(uint8_t **)(s + 4) == 254)
            (*(uint8_t **)(s + 4))++;
        iLevelDatGetShort(s, &e);
        { uint8_t c = **(uint8_t * volatile *)(s + 4); (*(uint8_t **)(s + 4))++; e.b = c; }
        D_8012B094[e.b] = e.a;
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

/* iLevFileEOLMSounds: Level-file end-of-level music sounds reader: per entry (skipping 0xFE padding bytes) a short sound id and one byte into gLevelEOLMSounds. */
void iLevFileEOLMSounds(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct { int32_t count; int16_t ids[8]; uint8_t a[8]; } LevelSoundSet;
    extern LevelSoundSet gLevelEOLMSounds;
    extern void iLevelDatGetShort();
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, n;

    gLevelEOLMSounds.count = f->count;
    n = f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &gLevelEOLMSounds.ids[i]);
        iLevelDatGetByte(f, &gLevelEOLMSounds.a[i]);
    }
}

void iLevFileIRModel(uint8_t *file)
{
    extern SfAddress InitGlobal_80168AE4;
    extern int32_t InitCallee_800F9244(const char *text);
    if (*(int16_t *)file == 1) {
        uint8_t *cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        {
            SfAddress address = *(volatile SfAddress *)(file + 4);
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            InitGlobal_80168AE4 = address;
            length = InitCallee_800F9244(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
    }
}

void iLevFileMovies(uint8_t *file)
{
    typedef struct { char buffer[120]; int16_t id; char *name; } SfLevelMovie;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *text);
    SfLevelMovie movie;
    int32_t count = *(int16_t *)file;
    int32_t i = 0;
    uint8_t *cursor;

    movie.name = movie.buffer;
    if (i < count) {
    next:
        cursor = *(uint8_t **)(file + 4);
        if (*cursor == 0xFE) {
            do {
                SfAddress next = (SfAddress)(uintptr_t)(cursor + 1);
                uint8_t *previous = cursor;
                *(SfAddress *)(file + 4) = next;
                cursor = (uint8_t *)(uintptr_t)next;
                if (previous[1] != 0xFE) break;
            } while (1);
        }
        iLevelDatGetShort(file, &movie.id);
        {
            char *text = *(char * volatile *)(file + 4);
            int32_t length;
            movie.name = *(char * volatile *)(file + 4);
            i++;
            length = strlen(text) + 1;
            *(SfAddress *)(file + 4) += length;
        }
        if (i < count)
            goto next;
    }
}

/* iLevFileMovieData: Level-file movie-data section reader: per entry (after skipping 0xFE padding) a movie index byte and two value bytes into the two 43-byte tables at 0x8012B0BC. */
void iLevFileMovieData(struct LevFile { int16_t count; int16_t pad; uint8_t *cursor; } *file)
{
    extern uint8_t D_8012B0BC[];
    auto inline void getbyte(struct LevFile *f, uint8_t *out)
    {
        *out = *f->cursor; f->cursor++;
    }
    uint8_t b0, b1;
    int32_t i, n;

    n = file->count;
    for (i = 0; i < n; i++) {
        while (*file->cursor == 0xFE)
            file->cursor++;
        getbyte(file, &b0);
        getbyte(file, &b1);
        D_8012B0BC[b0] = b1;
        getbyte(file, &b1);
        D_8012B0BC[b0 + 0x2B] = b1;
    }
}

/* iCmnFileStringTable: Common-file string table reader: for the common file reads up to 43 strings into the table at 0x801385D4 and up to 75 into the one at 0x80138554 (by the id read before each string), skipping the rest; otherwise stores the count at 0x8011F674 and keeps only the first string (0x8011F688). */
void iCmnFileStringTable(struct LevFile { int16_t count; int16_t pad; char *cursor; uint8_t common; } *file)
{
    extern char *D_801385D4[];
    extern char *D_80138554[];
    extern int32_t D_8011F674;
    extern char *D_8011F688;
    extern void iLevelDatGetShort(struct LevFile *file, int16_t *out);
    extern int32_t strlen(const char *s);
    auto inline void getstr(struct LevFile *f, char **out)
    {
        *out = f->cursor;
        f->cursor += strlen(f->cursor) + 1;
    }
    int16_t id;
    char *dummy;
    int32_t n, i;

    if (file->common == 0) {
        n = file->count > 43 ? 43 : file->count;
        for (i = 0; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &D_801385D4[id]);
        }
        n = file->count > 75 ? 75 : file->count;
        for (; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &D_80138554[id]);
        }
        n = file->count;
        for (; i < n; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, &dummy);
        }
    } else {
        D_8011F674 = file->count;
        for (i = 0; i < D_8011F674; i++) {
            while (*file->cursor == 0xFE)
                file->cursor++;
            iLevelDatGetShort(file, &id);
            getstr(file, i == 0 ? &D_8011F688 : &dummy);
        }
    }
}

/* iCmnFileItemStringTable: Common-file item string table reader: for up to 36 entries reads the item id and its four strings into gUseMsgs[id][0..3]; remaining entries are read and skipped. */
void iCmnFileItemStringTable(struct LevFile { int16_t count; int16_t pad; char *cursor; } *file)
{
    extern char *gUseMsgs[][4];
    extern void iLevelDatGetShort(struct LevFile *file, int16_t *out);
    extern int32_t strlen(const char *s);
    auto inline void getstr(struct LevFile *f, char **out)
    {
        *out = f->cursor;
        f->cursor += strlen(f->cursor) + 1;
    }
    int16_t id;
    char *dummy;
    int32_t n, i, j;

    n = file->count > 36 ? 36 : file->count;
    for (i = 0; i < n; i++) {
        while (*file->cursor == 0xFE)
            file->cursor++;
        iLevelDatGetShort(file, &id);
        for (j = 0; j < 4; j++)
            getstr(file, &gUseMsgs[id][j]);
    }
    n = file->count;
    for (; i < n; i++) {
        while (*file->cursor == 0xFE)
            file->cursor++;
        iLevelDatGetShort(file, &id);
        for (j = 0; j < 4; j++)
            getstr(file, &dummy);
    }
}

#include <stdint.h>

/* SF3 retail BIN/INIT.OVL +0x26B0 (1932 bytes): iCmnFileWeaponTable. Name from the SF1 SYPHON.MAP init.text
 * order, which SF3 keeps (it follows iCmnFileItemStringTable). Reads the common weapon table from the common
 * data file. Fresh C from the SF3 disassembly. */
#include <stddef.h>
void iCmnFileWeaponTable(void *file)
{
    typedef struct { int16_t count; int16_t pad; uint8_t *cursor; } LevFile;
    typedef struct {
        char *name;
        int32_t x04;
        uint16_t count;
        uint16_t sprite;
        uint8_t b0c, b0d, b0e;
        unsigned int f0f_0 : 3;
        unsigned int f0f_3 : 3;
        unsigned int f10_0 : 3;
        unsigned int f10_3 : 3;
        unsigned int f10_6 : 1;
        unsigned int f10_7 : 1;
        unsigned int f10_8 : 6;
        uint8_t b12, b13;
        int16_t s14, s16;
        unsigned int f18_0 : 6;
        unsigned int f18_6 : 10;
        unsigned int f18_16 : 10;
        unsigned int f18_26 : 5;
        uint8_t b1c, b1d, b1e, b1f;
        int32_t x20;
    } WeaponInfo;
    extern WeaponInfo gWeaponInfo[];
    extern char *spriteInterfaceTable_80168954[];
    extern void iLevelDatGetShort();
    extern void iLevelDatGetLong();
    extern void WeaponSetPreviousNextIDs(int id, int prev, int next);
    extern int32_t strlen();
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out);
    auto inline void iLevelDatGetByte(LevFile *f, uint8_t *out) { *out = *f->cursor; f->cursor++; }
    auto inline void iLevelDatGetString(LevFile *f, char **out);
    auto inline void iLevelDatGetString(LevFile *f, char **out) { *out = f->cursor; f->cursor += strlen(f->cursor) + 1; }
    LevFile *f = file;
    int32_t i, j, n;
    uint16_t id;
    uint16_t sprite;
    uint8_t c;
    int32_t v;
    uint8_t d;
    uint8_t e;
    char *skip;
    uint16_t cnt;

    n = f->count > 34 ? 34 : f->count;
    for (i = 0; i < n; i++) {
        while (*f->cursor == 0xFE)
            f->cursor++;
        iLevelDatGetShort(f, &id);
        iLevelDatGetShort(f, &sprite);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b0e);
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_6 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_8 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b12);
        iLevelDatGetByte(f, &gWeaponInfo[id].b13);
        iLevelDatGetShort(f, &gWeaponInfo[id].s14);
        gWeaponInfo[id].s14 *= 32;
        iLevelDatGetShort(f, &gWeaponInfo[id].s16);
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_0 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_6 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_16 = v;
        iLevelDatGetLong(f, &v);
        gWeaponInfo[id].f18_26 = v;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_0 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f10_3 = c;
        iLevelDatGetByte(f, &c);
        gWeaponInfo[id].f0f_3 = c;
        iLevelDatGetByte(f, &gWeaponInfo[id].b1c);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1d);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1e);
        iLevelDatGetByte(f, &gWeaponInfo[id].b1f);
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        iLevelDatGetByte(f, &e);
        gWeaponInfo[id].x20 = c | ((e << 16) + (d << 8));
        iLevelDatGetByte(f, &c);
        iLevelDatGetByte(f, &d);
        WeaponSetPreviousNextIDs(i, c, d);
        iLevelDatGetString(f, &gWeaponInfo[id].name);
        gWeaponInfo[id].x04 = 0;
        iLevelDatGetByte(f, &c);
        cnt = c;
        if (sprite != 0xFFFF) {
            for (j = 0; j < cnt; j++)
                iLevelDatGetString(f, &spriteInterfaceTable_80168954[sprite + j]);
            gWeaponInfo[id].count = cnt;
            gWeaponInfo[id].sprite = sprite;
        } else {
            iLevelDatGetString(f, &skip);
        }
    }
}

void InitFunction_02EDC(void *object)
{
    extern uint8_t initData_8011F6B4;
    extern uint8_t initData_8011F6AC;
    extern void InitCallee_80159530(void *object, void *data);
    InitCallee_80159530(object, &initData_8011F6B4);
    InitCallee_80159530(object, &initData_8011F6AC);
}

/* iLevelLoadStringDatFile: Level string-file reader: points the string data and the read cursor at the word-aligned block after the level data header, then dispatches each section through the section-reader table at 0x8016881C. */
void iLevelLoadStringDatFile(void)
{
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern int32_t D_8012B114[];
    extern uint8_t *gLevData;
    extern int32_t *gLevData2;
    extern void (*D_8016881C[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;
    register uint32_t idx __asm__("$3"); /* register hint: word index in v1 as in retail; emits no code */
    uint8_t *q;

    q = gLevData + (*(int32_t *)(gLevData + 0x88) * 16 + 0x90);
    idx = ((uint32_t)q - (uint32_t)D_8012B114) / 4;
    gLevData2 = &D_8012B114[idx];
    file.f8 = 1;
    idx += 0x10;
    file.cursor = (uint8_t *)&D_8012B114[idx];
    iLevelDatGetShort(&file, &count);
    n = count;
    i = 0;
    if (i < n) {
        f = &file;
        tbl = D_8016881C;
    next:
        if (*file.cursor == 0xFE) {
            do {
                p = f->cursor++;
            } while (p[1] == 0xFE);
        }
        iLevelDatGetShort(&file, &type);
        iLevelDatGetShort(&file, &file.f0);
        tbl[type](&file);
        i++;
    if (i < n) goto next;
    }
}

int32_t InitFunction_0304C(void)
{
    extern int16_t menuId_8012B02C;
    switch (menuId_8012B02C) {
    case 0:
        return 0x1F0;
    case 7:
        return 0x1C8;
    case 9:
    case 40:
        return 0x1B8;
    default:
        return 0x188;
    }
}

void InitFunction_030A8(void)
{
    extern SfAddress initObject_8011F6E0;
    extern int16_t initResult_8011F6DC;
    extern void InitCallee_800177F4(int16_t a, int16_t b);
    extern int32_t InitFunction_0304C(void);
    extern void InitCallee_80017804(int16_t a);
    SfAddress object = initObject_8011F6E0;
    int32_t result;
    InitCallee_800177F4(*(int16_t *)(uintptr_t)(object + 0x4E),
                          *(int16_t *)(uintptr_t)(object + 0x50));
    result = InitFunction_0304C();
    initResult_8011F6DC = result;
    InitCallee_80017804((int16_t)result);
}

/* iLevelLoadDatFile: Level data file loader: builds the level .DAT name, initialises the level data state, optionally loads the file, reads the level string file, then loads the level's title overlay and sets the radar world radius. */
void iLevelLoadDatFile(uint8_t load)
{
    extern int16_t gSysInfo[];
    extern char *D_8010C874[];
    extern char *D_80168770[];
    extern char D_80158AD0[];
    extern char D_80158AE0[];
    extern uint8_t D_8012B114[];
    extern uint8_t *gLevData;
    extern uint8_t _SN_OVL_title_org[];
    char name[32];
    char ovl[16];

    sprintf(name, D_80158AD0, D_8010C874[gSysInfo[0]], D_8010C874[gSysInfo[0]]);
    func_801591A0();
    gLevData = D_8012B114;
    if (load)
        SysLoadData(name, &gLevData, 0x1000);
    func_8015B794();
    sprintf(ovl, D_80158AE0, D_80168770[gSysInfo[0]]);
    SysLoadOverlay(ovl, _SN_OVL_title_org, 1);
    InitFunction_030A8();
    InterfaceSetRadarWorldRadius(0x3C);
}

/* iLoadCommonDatFile: Common data file loader: loads the common .DAT file and dispatches each section (skipping 0xFE padding) through the section-reader table at 0x8016881C. */
void iLoadCommonDatFile(void)
{
    struct LevFile { int16_t f0; uint8_t *cursor; uint8_t f8; };
    extern char D_80158AE8[];
    extern void (*D_8016881C[])(struct LevFile *);
    struct LevFile file;
    register struct LevFile *f __asm__("$17"); /* register hint: file pointer in s1 as in retail; emits no code */
    void (**tbl)(struct LevFile *);
    int16_t count;
    int16_t type;
    int32_t i;
    int32_t n;
    uint8_t *p;

    file.f8 = 0;
    iLoadCommonDatFileInit();
    SysLoadData(D_80158AE8, &file.cursor, 0);
    iLevelDatGetShort(&file, &count);
    n = count;
    i = 0;
    if (i < n) {
        f = &file;
        tbl = D_8016881C;
    next:
        if (*file.cursor == 0xFE) {
            do {
                p = f->cursor++;
            } while (p[1] == 0xFE);
        }
        iLevelDatGetShort(&file, &type);
        iLevelDatGetShort(&file, &file.f0);
        tbl[type](&file);
        i++;
    if (i < n) goto next;
    }
}

void LevelCreateGOBJ(int32_t id, SfAddress hmd)
{
    typedef struct {
        int32_t model;
        uint8_t attributes[32];
        uint32_t runtime;
        uint8_t pad_28[16];
        uint8_t runtime_state[20];
    } Placement;
    typedef struct {
        uint16_t pad, flags;
        char *name;
        SfAddress model_data, pad_0c, model_aux;
    } Model;
    typedef struct {
        uint8_t pad[5], count, pad_06[6];
        uint8_t *models;
    } Group;
    typedef struct {
        uint32_t pad_00[9];
        SfAddress model_aux;
        uint32_t model_flags;
    } AnimModel;
    typedef struct {
        uint32_t pad_00[2];
        uint8_t flags, pad_09, display_flags, extra_flags;
        SfFrame *frame;
        AnimModel *model;
        uint16_t id;
    } LocalAnim;
    typedef struct {
        int16_t pad, placement;
        uint32_t pad_04;
        LocalAnim *anim;
        uint32_t pad_0c[3];
        uint8_t *runtime_state;
    } LocalObject;
    extern Placement *createPlacements;
    extern LocalObject **createObjects;
    extern Model *createModels;
    extern Group *createGroups;
    extern int32_t createPlacementCount, createGroupCount;
    extern SfAddress createCommonHog;
    extern char createHmdExtension[];
    extern uint32_t strlen(const char *);
    extern char *strcat(char *, const char *);
    extern void EGSHogGetBlockByName(SfAddress, const char *, SfAddress *);
    extern void EGSAnimHMDCreate(SfAddress, SfAddress, int32_t, int32_t, LocalAnim *volatile *, int32_t);
    extern void EGSAnimSimpleCreate(SfAddress, void *, uint32_t, LocalAnim *volatile *);
    extern void FixupEMDGameObject(SfAddress, LocalAnim *);
    extern void startPositionById(int32_t, uint32_t *) __asm__("LevelGetGameObjectStartPosition");
    extern void readMatrixById(int32_t, SfMatrixRotation32View *) __asm__("LevelGetGameObjectMatrix");
    extern void EGSFrameSetRotationMatrix(SfFrame *, SfFrame *, const SfMatrixRotation32View *);
    extern void EGSFrameUpdateHierarchy(SfFrame *);
    struct {
        SfMatrixRotation32View matrix;
        uint32_t position[4];
        SfAddress block;
        LocalAnim *volatile anim;
        uint32_t spillSpace[2];
    } scratch;
    register int32_t kind __asm__("$19");
    register LocalObject *object __asm__("$21");
    register Model *model __asm__("$16");
    register SfAddress data __asm__("$20");
    register SfAddress aux __asm__("$22");
    register SfAddress replacement __asm__("$23") = hmd;
    register SfFrame *frame __asm__("$17");
    register char *name __asm__("$4");
    uint16_t flags;
    int32_t extension;
    register int32_t modelOffset __asm__("$17");
    register int32_t first __asm__("$2");
    register int32_t placement __asm__("$4"), objectOffset __asm__("$5");
    register int32_t incomingId __asm__("$4") = id;
    int32_t rawId;
    register int32_t placementOffset __asm__("$18");
    register uint8_t *placementBase __asm__("$3");
    register uint8_t *objectBase __asm__("$2");

    rawId = incomingId;
    __asm__("addu %0,%2,$0" : "=r"(rawId)
            : "r"(replacement), "r"(incomingId));
    placement = (int16_t)incomingId;
    objectOffset = placement * 4;
    __asm__("" : "=r"(objectOffset), "=r"(placement) : "0"(objectOffset), "1"(placement));
    {
        register int32_t units __asm__("$2") = (objectOffset + placement) * 4 - placement;
        __asm__("" : "=r"(units) : "0"(units));
        placementOffset = units * 4;
    }
    __asm__("" : "=r"(placementOffset) : "0"(placementOffset));
    placementBase = (uint8_t *)createPlacements;
    objectBase = (uint8_t *)createObjects;
    __asm__ volatile("" : "=r"(placementBase), "=r"(objectBase)
            : "0"(placementBase), "1"(objectBase)
            : "$31", "$22", "$21", "$20", "$19", "$17", "$16");
    __asm__("addu %0,%1,%0" : "=r"(placementBase) : "r"(placementOffset), "0"(placementBase));
    objectOffset += (uintptr_t)objectBase;
    __asm__("" : "=r"(placementBase), "=r"(objectOffset) : "0"(placementBase), "1"(objectOffset));
    kind = ((const Placement *)placementBase)->model;
    {
        register Model *models __asm__("$3") = createModels;
        register int32_t units __asm__("$2");
        __asm__("" : "=r"(kind), "=r"(models) : "0"(kind), "1"(models));
        units = kind * 5;
        __asm__("" : "=r"(units) : "0"(units));
        modelOffset = units * 4;
        __asm__("addu %0,%1,%2" : "=r"(model) : "r"(modelOffset), "r"(models));
    }
    __asm__("" : "=r"(model) : "0"(model));
    name = model->name;
    __asm__ volatile ("lbu %0,%1" : "=r"(first) : "m"(*name));
    object = *(LocalObject **)(uintptr_t)(uint32_t)objectOffset;
    __asm__("" : "=r"(object) : "0"(object), "r"(first));
    if (first == 0) {
        register LocalAnim *empty __asm__("$0");
        __asm__("" : "=r"(empty));
        object->anim = empty;
        goto exit;
    }

    data = model->model_data;
    aux = model->model_aux;
    __asm__("" : "=r"(data), "=r"(aux) : "0"(data), "1"(aux));
    if (data == 0)
        goto no_model;
    extension = model->name[strlen(name) - 3];
    if (extension == 'H') {
        register int32_t count __asm__("$6");
        __asm__ volatile("" : : "r"(replacement));
        count = 0;
        if (replacement == 0) {
            register Model *models __asm__("$16") = createModels;
            register Model *row __asm__("$2");
            register SfAddress hog __asm__("$4");
            register SfAddress primary __asm__("$4"), block __asm__("$5");
            register LocalAnim *volatile *animation __asm__("$2");
            register int32_t zero2 __asm__("$6"), zero3 __asm__("$7");
            __asm__("addu %0,%1,%0" : "=r"(model) : "r"(modelOffset), "0"(models));
            model->name[strlen(model->name) - 4] = '\0';
            row = createModels;
            __asm__("addu %0,%1,%0" : "=r"(row) : "r"(modelOffset), "0"(row));
            strcat(row->name, createHmdExtension);
            row = createModels;
            hog = createCommonHog;
            __asm__("" : "=r"(row), "=r"(hog) : "0"(row), "1"(hog));
            __asm__("addu %0,%1,%0" : "=r"(row) : "r"(modelOffset), "0"(row));
            EGSHogGetBlockByName(hog, row->name, &scratch.block);
            primary = data;
            __asm__("" : "=r"(primary) : "0"(primary));
            __asm__("addu %0,$0,$0" : "=r"(zero2));
            animation = &scratch.anim;
            __asm__ volatile("sw %0,16($sp)\n\tsw $0,20($sp)"
                           : : "r"(animation), "r"(zero2) : "memory");
            block = scratch.block;
            __asm__("" : "=r"(block) : "0"(block));
            __asm__ volatile(
                ".set\tnoreorder\n\tjal EGSAnimHMDCreate\n\taddu %3,$0,$0\n\t.set\treorder"
                : "=r"(primary), "=r"(block), "=r"(zero2), "=r"(zero3)
                : "0"(primary), "1"(block), "2"(zero2)
                : "$2", "$3", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15",
                  "$24", "$25", "$31", "hi", "lo", "memory");
            scratch.anim->flags |= 0x20;
        } else {
            register int32_t i __asm__("$7");
            register int32_t limit __asm__("$3") = createPlacementCount;
            register int32_t instances __asm__("$3");
            register int32_t hasPlacements __asm__("$2");
            register int32_t groups __asm__("$2");
            __asm__("slt %0,$0,%1" : "=r"(hasPlacements) : "r"(limit));
            i = 0;
            if (hasPlacements != 0) {
                register const Placement *p __asm__("$3");
                register int32_t n __asm__("$4") = limit;
                __asm__("" : "=r"(i) : "0"(i));
                p = createPlacements;
                __asm__("" : "=r"(n), "=r"(p) : "0"(n), "1"(p));
                do {
                    if (p->model == kind)
                        count++;
                    i++;
                    p++;
                } while (i < n);
            }
            __asm__ volatile("" : : "r"(i));
            groups = createGroupCount;
            i = 0;
            if (groups > 0) {
                register int32_t n __asm__("$8");
                register const Group *group __asm__("$5");
                __asm__("" : "=r"(i) : "0"(i));
                n = groups;
                __asm__("" : "=r"(n) : "0"(n));
                group = createGroups;
                do {
                    register const uint8_t *entry __asm__("$3"), *end __asm__("$4");
                    register int32_t modelCount __asm__("$4") = group->count;
                    register const uint8_t *models __asm__("$2") = group->models;
                    __asm__("" : "=r"(modelCount), "=r"(models) : "0"(modelCount), "1"(models));
                    if (modelCount != 0) {
                        entry = models;
                        __asm__ volatile("addu %0,%0,%1" : "=r"(end) : "r"(models), "0"(modelCount), "r"(entry));
                        do {
                            if (*entry == kind)
                                count += 5;
                        } while ((int32_t)(uintptr_t)++entry < (int32_t)(uintptr_t)end);
                    }
                    i++;
                    group++;
                } while (i < n);
            }
            if (count < 2)
                goto min_instances;
            instances = 5;
            if (count >= 5)
                goto create_instances;
            instances = count;
            goto create_instances;
min_instances:
            instances = 1;
create_instances:
            EGSAnimHMDCreate(data, replacement, 0, 1, &scratch.anim, instances);
        }
    } else if (extension == 'E') {
        const Placement *p = (const Placement *)((const uint8_t *)createPlacements + placementOffset);
        EGSAnimSimpleCreate(data, (void *)p->attributes, 0x01100000, &scratch.anim);
        if (aux)
            FixupEMDGameObject(aux, scratch.anim);
        FixupEMDGameObject(data, scratch.anim);
    } else {
        Placement *p = (Placement *)((uint8_t *)createPlacements + placementOffset);
        p->runtime = 0;
        EGSAnimSimpleCreate(data, p->attributes, 0x04000000, &scratch.anim);
    }

    {
        LocalAnim *placed = scratch.anim;
        if (placed) {
            register int32_t posId __asm__("$16") = (int16_t)rawId;
            register uint32_t *position __asm__("$18");
            register int32_t startId __asm__("$4");
            register uint32_t *startPosition __asm__("$5");
            __asm__("" : "=r"(posId) : "0"(posId));
            startId = posId;
            __asm__("" : "=r"(startId) : "0"(startId));
            position = scratch.position;
            __asm__("" : "=r"(position) : "0"(position), "r"(startId));
            __asm__("move %0,%1" : "=r"(startPosition) : "r"(position), "r"(startId));
            frame = placed->frame;
            placed->id = rawId + 8192;
            startPositionById(startId, startPosition);
            EGSFrameSetPosition(frame, 0, position);
            readMatrixById(posId, &scratch.matrix);
            EGSFrameSetRotationMatrix(frame, 0, &scratch.matrix);
            EGSFrameUpdateHierarchy(frame);
            flags = createModels[kind].flags;
            if (flags & 1) {
                scratch.anim->display_flags |= 0x20;
                scratch.anim->model->model_flags |= 0x8000;
            } else if (flags & 2) {
                scratch.anim->extra_flags |= 1;
            }
            if (createModels[kind].flags & 4)
                scratch.anim->extra_flags |= 8;
        }
    }

    goto store_model;
no_model:
    __asm__ volatile ("sw $0,%0" : "=m"(scratch.anim));
store_model:
    __asm__ volatile ("" : : "m"(scratch.spillSpace[1]));
    object->anim = scratch.anim;
    if (object->anim && aux) {
        object->anim->model->model_aux = aux;
        object->anim->display_flags |= 8;
    }
    object->runtime_state = createPlacements[object->placement].runtime_state;
exit:
    return;
}

/* InitFunction_037B0: Level model lookup: registers the infrared model when one is named, then for every game-object model entry tries the primary and secondary model names in the permanent hog with three extensions in turn, falling back to a 0xBADBAD00-marked placeholder and a default extension; finally posts a 'create' message for every game object, first those of type 0x6C and then the rest. */
void InitFunction_037B0(void)
{
    struct ModelInfo { int32_t unk0; char *name; void *model; char *name2; void *model2; };
    extern char *InitGlobal_80168AE4;
    extern SfAddress sf_level_permanent_hog_word;
    extern int32_t D_8011F560;
    extern struct ModelInfo *gameObjectsModelInfo;
    extern int32_t gLevelGameObjCount;
    extern char D_80158B08[];
    extern char D_80158B10[];
    extern char D_80158B18[];
    extern char D_80158B20[];
    extern int32_t EGSHogGetBlockByName();
    extern char *strcat(char *a, const char *b);
    SfAddress model;
    int16_t i;
    struct Marker { uint32_t magic; } *mem;
    struct Marker *mem2;

    if (InitGlobal_80168AE4 && !EGSHogGetBlockByName(sf_level_permanent_hog_word, InitGlobal_80168AE4, &model))
        EGSDisplayRegisterInfraredModel(model);
    for (i = 0; i < D_8011F560; i++) {
        if (gameObjectsModelInfo[i].name[0]) {
            gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name, D_80158B08);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name, D_80158B10);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                    gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name, D_80158B18);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name, &gameObjectsModelInfo[i].model)) {
                        mem = (struct Marker *)EGSMemMalloc(0x28);
                        mem->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name[strlen(gameObjectsModelInfo[i].name) - 4] = 0;
                        if (strcmp(gameObjectsModelInfo[i].name, D_80158B20) == 0)
                            strcat(gameObjectsModelInfo[i].name, D_80158B08);
                        else
                            strcat(gameObjectsModelInfo[i].name, D_80158B10);
                        gameObjectsModelInfo[i].model = mem;
                    }
                }
            }
        }
        if (gameObjectsModelInfo[i].name2[0]) {
            gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
            strcat(gameObjectsModelInfo[i].name2, D_80158B08);
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                strcat(gameObjectsModelInfo[i].name2, D_80158B10);
                if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                    gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                    strcat(gameObjectsModelInfo[i].name2, D_80158B18);
                    if (EGSHogGetBlockByName(sf_level_permanent_hog_word, gameObjectsModelInfo[i].name2, &gameObjectsModelInfo[i].model2)) {
                        mem2 = (struct Marker *)EGSMemMalloc(0x28);
                        mem2->magic = 0xBADBAD00;
                        gameObjectsModelInfo[i].name2[strlen(gameObjectsModelInfo[i].name2) - 4] = 0;
                        strcat(gameObjectsModelInfo[i].name2, D_80158B10);
                        gameObjectsModelInfo[i].model2 = mem2;
                    }
                }
            }
        }
    }
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] == 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
    for (i = 0; i < gLevelGameObjCount; i++)
        if (gameObjectsInfo[i * 76 + 0x2A] != 0x6C)
            SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
}
