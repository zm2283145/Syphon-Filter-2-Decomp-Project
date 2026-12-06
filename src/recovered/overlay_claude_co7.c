#include "sf/recovered.h"

/* Claude overlay matcher round co7: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* iLevFileParameters: Level-file parameters section reader: per entry reads an objective index and flag (marking the objective bit in gObjectives), then two shorts, a byte and a string for that index. */
void iLevFileParameters(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[8]; } LevelParamInfo;
    typedef struct { int32_t count; uint8_t pad[164]; LevelParamInfo info; } LevelParamSet;
    typedef struct { uint8_t pad[32]; uint32_t mask; } ObjectiveState;
    extern LevelParamSet D_80127CB8;
    extern ObjectiveState *gObjectives;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelParamSet *set = &D_80127CB8;
    LevelParamInfo *info;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20"); /* register hint: keeps the entry count in s4 as in retail; emits no code */
    int32_t idx;
    uint8_t *cursor;
    uint8_t e[2];

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str;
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
        {
            uint8_t c0, c1;
            c0 = **(uint8_t * volatile *)(file + 4);
            cursor = (*(uint8_t * volatile *)(file + 4))++;
            idx = c0;
            e[0] = c0;
            c1 = cursor[1];
            (*(uint8_t **)(file + 4))++;
            e[1] = c1;
            if (c1 != 0 && gObjectives != 0)
                gObjectives->mask |= 1 << idx;
        }
        {
            int32_t off = idx << 1;
            int16_t *p1 = info->ids;
            int16_t *p2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p1));
            p2 = info->ids2;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
        }
        { uint8_t *pa = info->a; *(uint8_t *)(idx + (int32_t)pa) = **(uint8_t **)(file + 4); }
        sp[idx] = ++*(char **)(file + 4);
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseStrings: Level-file use-strings section reader: per entry three shorts and two strings into gUseStringTable. */
void iLevFileUseStrings(uint8_t *file) {
    typedef struct { int16_t ids[25]; int16_t ids2[25]; int16_t ids3[25]; char *str1[25]; char *str2[25]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gUseStringTable;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gUseStringTable;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str2; idp = info->ids;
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
        {
            int32_t off = i << 1;
            int16_t *p2 = info->ids2;
            int16_t *p3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
            p3 = info->ids3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p3));
        }
        idp++;
        { int32_t off4 = i << 2; char **ps = info->str1; *(char **)(off4 + (int32_t)ps) = *(char **)(file + 4); }
        i++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileLockStrings: Level-file lock-strings section reader: per entry two shorts and one string into gLockedStringTable. */
void iLevFileLockStrings(uint8_t *file) {
    typedef struct { int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gLockedStringTable;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gLockedStringTable;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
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
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        i++;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileObjectStrings: Level-file object-strings section reader: per entry two shorts and one string into gObjectStringTable. */
void iLevFileObjectStrings(uint8_t *file) {
    typedef struct { int16_t ids[4]; int16_t ids2[4]; char *str[4]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gObjectStringTable;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gObjectStringTable;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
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
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        i++;
        *sp = *(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileNpcStrings: Level-file NPC-strings section reader: per entry two shorts, a byte and a string into gSpecialNPCTable. */
void iLevFileNpcStrings(uint8_t *file) {
    typedef struct { int16_t ids[6]; int16_t ids2[6]; uint8_t a[8]; char *str[6]; } LevelStringInfo;
    typedef struct { int32_t count; LevelStringInfo info; } LevelStringSet;
    extern LevelStringSet gSpecialNPCTable;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    extern int32_t strlen(const char *s);
    LevelStringSet *set = &gSpecialNPCTable;
    LevelStringInfo *info;
    int16_t *idp;
    char **sp;
    int32_t i;
    register int32_t n __asm__("$20"); /* register hint: keeps the entry count in s4 as in retail; emits no code */
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; sp = info->str; idp = info->ids;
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
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
        idp++;
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        *sp = ++*(char **)(file + 4);
        sp++;
        *(char **)(file + 4) += strlen(*(char **)(file + 4)) + 1;
    if (i < n) goto next;
    }
}

/* iLevFileUseObjectSounds: Level-file use-object sounds section reader: per entry three sound-id shorts, a byte and a word-sized byte value into gObjectSoundTable. */
void iLevFileUseObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; int16_t ids3[8]; uint8_t a[8]; int32_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gObjectSoundTable;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gObjectSoundTable;
    LevelSoundInfo *info;
    int16_t *idp;
    int32_t *bp;
    int32_t i;
    int32_t n;
    uint8_t *cursor;
    uint8_t keep[2];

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
        {
            int32_t off = i << 1;
            int16_t *p2 = info->ids2;
            int16_t *p3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2));
            p3 = info->ids3;
            iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p3));
        }
        idp++;
        { uint8_t *pa = info->a; *(uint8_t *)(i + (int32_t)pa) = **(uint8_t **)(file + 4); }
        i++;
        { uint8_t c;
        cursor = (*(uint8_t * volatile *)(file + 4))++;
        c = cursor[1];
        (*(uint8_t **)(file + 4))++;
        *bp = c; keep[0] = c; }
        bp++;
    if (i < n) goto next;
    }
}

/* iLevFileAmbientObjectSounds: Level-file ambient-object sounds section reader: per entry two shorts and two bytes into the table at 0x8016A3D0. */
void iLevFileAmbientObjectSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet D_8016A3D0;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &D_8016A3D0;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *bp;
    int32_t i;
    register int32_t n __asm__("$20"); /* register hint: keeps the entry count in s4 as in retail; emits no code */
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
        { int32_t off = i << 1; int16_t *p2 = info->ids2; iLevelDatGetShort(file, (int16_t *)(off + (int32_t)p2)); }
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
void iLevFileEOLMSounds(uint8_t *file) {
    typedef struct { int16_t ids[8]; uint8_t a[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    extern LevelSoundSet gLevelEOLMSounds;
    extern void iLevelDatGetShort(uint8_t *file, int16_t *out);
    LevelSoundSet *set = &gLevelEOLMSounds;
    LevelSoundInfo *info;
    int16_t *idp;
    uint8_t *ap;
    int32_t i, n;
    uint8_t *cursor;

    set->count = *(int16_t *)file;
    n = *(int16_t *)file;
    i = 0;
    if (i < n) {
        info = &set->info; ap = info->a; idp = info->ids;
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
        idp++;
        i++;
        *ap = **(uint8_t **)(file + 4);
        (*(uint8_t **)(file + 4))++;
        ap++;
    if (i < n) goto next;
    }
}
