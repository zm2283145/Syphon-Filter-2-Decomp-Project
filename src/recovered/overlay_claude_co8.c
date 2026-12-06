#include "sf/recovered.h"

/* Claude overlay matcher round co8: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* GENObjInit: Generic object init: creates the object GOBJ, sets the clip height and object flags, then applies the per-type setup (0x23, 0x42, 0x43, 0x0A, 0x7A, 0x2A, 4) before making the minimum 16x16x16 box. */
void GENObjInit(uint8_t *object, uint32_t mode)
{
    extern void InitCallee_8015BB50(int16_t type, uint32_t zero);
    extern void InitBxv(uint8_t *box);
    extern void ObjectMakeMinimumBox(uint8_t *object, uint32_t x, uint32_t y, uint32_t z);
    object[0x26] = 0;
    InitCallee_8015BB50(*(int16_t *)(object + 2), 0);
    *(uint16_t *)(*(uint8_t **)(object + 0x18) + 8) = 0x7fff;
    object[0] = (object[0] & 0xbf) | 3;
    if (mode == 0x23) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
    } else if (mode == 0x42) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 0x20;
        object[0] &= 0xfe;
    } else if (mode == 0x43) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
        object[0x24] |= 8;
    } else if (mode == 0x0a) {
        *(uint32_t *)(*(uint8_t **)(object + 8) + 0x18) = 0;
        (*(uint8_t **)(object + 8))[9] = 0x17;
        *(uint32_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x28) |= 0x100000;
        goto common_flags;
    } else if (mode == 0x7a) {
        (*(uint8_t **)(object + 8))[8] |= 8;
    } else if (mode == 0x2a) {
        object[0x24] |= 0x80;
        object[0] &= 0xfc;
        InitBxv(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10));
        *(uint16_t *)(*(uint8_t **)(*(uint8_t **)(object + 8) + 0x10) + 0x3a) = 0x180;
    } else if (mode == 4) {
        (*(uint8_t **)(object + 8))[9] = 0x40;
common_flags:
        object[0x24] |= 0x80;
        object[0] &= 0xfd;
    }
    ObjectMakeMinimumBox(object, 16, 16, 16);
}

/* iProgressSetValue: Loading-bar update: when the interface is in mode 8, rewrites the five progress line primitives so the bar ends at value - 126. */
void iProgressSetValue(int32_t value)
{
    typedef struct {
        int32_t xy0;
        int32_t xy1;
        uint8_t unknown_08[16];
    } InitProgressLine;
    extern uint8_t *gInterface;
    extern InitProgressLine D_80169728[];
    int32_t i;
    uint16_t x;

    if (*(int32_t *)(gInterface + 100) == 8) {
        x = value - 126;
        for (i = 0; i < 5; i++) {
            D_80169728[i].xy0 = ((uint16_t)(i + 79) << 16) | 0xFF82;
            D_80169728[i].xy1 = x | ((uint16_t)(i + 79) << 16);
        }
    }
}

/* iPlayerCollisionInit: Player collision setup: allocates the 0x45E8-byte collision block, runs the edge and pre-init helpers, creates the four player collision detectors (body, head and the two limb detectors) from one parameter block, links three of them into the push list and sets the push detector state. Returns 1. */
int32_t iPlayerCollisionInit(struct Gobj *gobj)
{
    struct DetParams { int32_t f0, f4, f8, fc, f10; int16_t s14, s16, s18, s1a, s1c, s1e; int32_t f20, f24, f28, f2c; };
    struct ColBlock { int32_t det[4]; int32_t f10; };
    struct Ext160 { uint8_t f0; char pad[0x127]; int32_t f128; int32_t f12c; int32_t f130; };
    struct Ext158 { int32_t f0; int32_t f4; };
    struct Coll { char pad[0x102]; uint8_t f102; char pad2[0x158 - 0x103]; struct Ext158 *f158; char pad3[4]; struct Ext160 *f160; };
    struct Hier { int32_t f0; int32_t f4; char pad[0x14]; int32_t f1c; char pad2[0x18]; int32_t f38; };
    struct Anim { char pad[0xc]; int32_t fc; char pad2[8]; struct Hier *f18; };
    struct Info { char pad[0x108]; struct ColBlock *f108; };
    struct Gobj { char pad[8]; struct Anim *anim; struct Coll *coll; char pad2[0x10]; struct Info *info; };
    struct Init { uint8_t f0; };
    struct DetParams p;
    struct Init x;
    struct ColBlock *cb;
    int32_t list;

    x.f0 = 3;
    cb = (struct ColBlock *)EGSMemMalloc(0x45E8);
    gobj->info->f108 = cb;
    EdgeGobjInit(gobj);
    func_8016648C(gobj);
    func_8016327C(gobj, &x);
    gobj->coll->f102 = 1;
    p.f0 = gobj->anim->fc;
    p.f4 = 0;
    p.f8 = -0x39;
    p.fc = 0;
    p.s14 = 0x30;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[0], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f38;
    p.f4 = 0;
    p.f8 = -4;
    p.fc = 0;
    p.s14 = 0x14;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[3], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f1c;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[1], &p, gobj, &cb->f10);
    p.f0 = gobj->anim->f18->f4;
    p.f4 = 0;
    p.f8 = 3;
    p.fc = -5;
    p.s14 = 0x10;
    p.s16 = -0x7FFF;
    p.s18 = 0x7FFF;
    p.s1a = 0xB50;
    p.s1c = 0x7FFF;
    p.f20 = 0;
    p.f24 = 0;
    p.f28 = 0x1000;
    p.f2c = 0x1000;
    CollisionDetectorCreate(&cb->det[2], &p, gobj, &cb->f10);
    gobj->coll->f160->f130 = 0;
    gobj->coll->f160->f128 = cb->det[0];
    gobj->coll->f160->f12c = cb->det[0];
    list = 0;
    CollisionDetectorAddToList(cb->det[1], 0, &list);
    CollisionDetectorAddToList(cb->det[2], 1, &list);
    CollisionDetectorAddToList(cb->det[3], 2, &list);
    InitFunction_0AE08(gobj, list);
    CollisionGobjSetPushDetector(gobj, -1);
    gobj->coll->f160->f0 = 3;
    gobj->coll->f158->f4 = 0x599;
    return 1;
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

/* AllocateGOBJ: GOBJ allocation: allocates the GOBJ pool and gGobjArray for every level game object, initialises each GOBJ and links it to its gameObjectsInfo entry, or clears the entry for invisible-class objects. */
void AllocateGOBJ(void)
{
    struct GOI { int32_t def; char pad04[0x20]; uint8_t f24; uint8_t f25; uint8_t pad26[4]; uint8_t f2a; uint8_t pad2b[9]; void *f34; char f38[0x14]; };
    struct GMI { uint16_t f0; char pad[18]; };
    struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; int32_t f8; int32_t fc; int32_t f10; int32_t f14; void *f18; int32_t f1c; int32_t f20; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct GMI *gGMI __asm__("gameObjectsModelInfo");
    extern int32_t gLevelGameObjCount;
    extern uint8_t LevelGameObjectIsInvisibleClass(int16_t id);
    int32_t n;
    int32_t i;
    struct Gobj *g;
    struct GOI *info;

    n = gLevelGameObjCount;
    g = (struct Gobj *)EGSMemMalloc(n * 40);
    gGobjArray = (SfAddress *)EGSMemMalloc(n * 4);
    for (i = 0; i < gLevelGameObjCount; i++) {
        gGobjArray[i] = 0;
        info = &gGOI[i];
        g->f18 = info->f38;
        g->f10 = 0;
        g->f14 = 0;
        g->f8 = 0;
        g->fc = 0;
        g->f20 = 0;
        info->f2a = gGMI[info->def].f0;
        if (!LevelGameObjectIsInvisibleClass(i)) {
            g->f2 = i;
            g->f0 = 0;
            g->f1 = 0;
            g->f27 = 0;
            g->f4 = 0;
            g->f24 = 6;
            g->f25 = 0;
            g->f26 = 0;
            g->f1c = 0;
            gGOI[i].f34 = g;
            gGobjArray[i] = (SfAddress)g;
            g++;
        } else {
            struct GOI *o = &gGOI[(int16_t)i];
            o->f25 = 0;
            o->f24 = 0;
            o->f34 = 0;
        }
    }
}
