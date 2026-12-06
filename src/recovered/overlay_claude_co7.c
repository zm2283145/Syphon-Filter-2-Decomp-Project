#include "sf/recovered.h"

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

