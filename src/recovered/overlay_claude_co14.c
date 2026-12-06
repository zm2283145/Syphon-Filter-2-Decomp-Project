#include "sf/recovered.h"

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
