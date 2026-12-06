#include "sf/recovered.h"

/* Claude MAIN matcher round 6: MAIN routines. Each is compiled with its manifest compiler and checked against its retail
 * address and SHA-256; the manifest records any assembler flags. */

/* SysLoadData: loads a data file: when a load hog is open and no size is given it first tries SysLoadFromLoadHog; otherwise up to six tries copy the name, open it as given, from the common-path format or the current level directory, allocate a buffer of the file size when none is supplied (a negative size is a minimum), read the file and close it. Returns the size read, or 0 after six failures. Ported from the SF1 decomp (SysLoadData, counterpart_matches.c) with SF2's load-hog shortcut and file API */
int32_t SysLoadData(const char *name, void **buf, int32_t size)
{
    extern const char D_80109058[16];
    extern const char D_80109068[12];
    extern char *gLevelNames[];
    extern uint16_t gSysInfo[];
    extern SfAddress gLoadHogFile;
    extern int32_t SysLoadFromLoadHog(const char *name, void **buf, int32_t flag);
#define SF_SLD_SPRINTF1(out, format, a) sprintf(out, format, a)
#define SF_SLD_SPRINTF2(out, format, a, b) sprintf(out, format, a, b)
    char path[56];
    SfAddress file;
    uint32_t len;
    uint32_t nread;
    int32_t err;
    int32_t tries;

    tries = 0;
    if (gLoadHogFile != 0 && size == 0) {
        int32_t loaded = SysLoadFromLoadHog(name, buf, 1);

        if (loaded != 0) {
            return loaded;
        }
    }
retry:
    if (tries++ >= 6) {
        return 0;
    }
    strcpy(path, name);
    if (EGSFileOpen(path, &file) != 0) {
        SF_SLD_SPRINTF1(path, D_80109058, name);
        if (EGSFileOpen(path, &file) != 0) {
            SF_SLD_SPRINTF2(path, D_80109068, gLevelNames[(int16_t)gSysInfo[0]], name);
            if (EGSFileOpen(path, &file) != 0) {
                SysIsPaused();
                goto retry;
            }
        }
    }
    if (size < 0) {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        if (len < (uint32_t)(size < 0 ? -size : size)) {
            len = size < 0 ? -size : size;
        }
        *buf = (void *)EGSMemMalloc(len);
    } else if (size != 0) {
        len = size;
    } else {
        EGSFileGetBufferSize((const uint8_t *)(uintptr_t)file, &len);
        *buf = (void *)EGSMemMalloc(len);
    }
    if (*buf == 0) {
        EGSFileClose(&file);
        goto retry;
    }
    err = EGSFileRead((SfFileSlot *)(uintptr_t)file, *buf, len, &nread);
    EGSFileClose(&file);
    if (err != 0) {
        *buf = 0;
        goto retry;
    }
    return len;
#undef SF_SLD_SPRINTF1
#undef SF_SLD_SPRINTF2
}

/* iTextStringRect: measures the screen rectangle covered by a text string (all lines, recursing into the next line, or the first only) into the shared static box and returns its address. Ported from the SF1 decomp (SfTextStringRectOf) with SF2's 16-byte character records (x/y at +8/+10, byte width at +14) and gp-small box */
int16_t *iTextStringRect(uint8_t *s, int32_t all)
{
    typedef struct SfTextRectBox { int16_t x; int16_t y; int16_t w; int16_t h; } SfTextRectBox;
    typedef struct SfTextRectChar { uint8_t pad_0[8]; int16_t x; int16_t y; uint8_t pad_c[2]; uint8_t w; uint8_t pad_f; } SfTextRectChar;
    typedef struct SfTextRectString {
        SfTextRectChar *chars;
        uint8_t pad_4[8];
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        uint8_t *next;
    } SfTextRectString;
    extern SfTextRectBox SfTextStringRectBox __asm__("D_8011F9B0");
    SfTextRectString *str = (SfTextRectString *)s;
    SfTextRectChar *ch;
    int32_t i;
    int32_t lineHeight;

    if (str == 0) {
        return 0;
    }
    lineHeight = 8;
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
    ch = str->chars;
    SfTextStringRectBox.x = ch->x;
    SfTextStringRectBox.y = ch->y;
    SfTextStringRectBox.w = ch->w;
    SfTextStringRectBox.h = lineHeight;
    if (all && str->next != 0) {
        iTextStringRect(str->next, 1);
    }
    for (i = 0; i < str->length; i++, ch++) {
        if (SfTextStringRectBox.x > ch->x) {
            SfTextStringRectBox.w += SfTextStringRectBox.x - ch->x;
            SfTextStringRectBox.x = ch->x;
        }
        if (SfTextStringRectBox.y > ch->y) {
            SfTextStringRectBox.h += SfTextStringRectBox.y - ch->y;
            SfTextStringRectBox.y = ch->y;
        }
        if (SfTextStringRectBox.w + SfTextStringRectBox.x < ch->w + ch->x) {
            SfTextStringRectBox.w = ch->x + ch->w - SfTextStringRectBox.x;
        }
        if (SfTextStringRectBox.h + SfTextStringRectBox.y < ch->y + lineHeight) {
            SfTextStringRectBox.h = ch->y + lineHeight - SfTextStringRectBox.y;
        }
    }
    return &SfTextStringRectBox.x;
}
