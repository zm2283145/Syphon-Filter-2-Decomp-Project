#include "sf/recovered.h"

/* Claude overlay matcher round co10: shared-overlay routines. Each is compiled with gcc-2.7.2-psx and checked against its
 * retail file offset and SHA-256; the manifest records any assembler flags and .rdata. */

/* ParticleInit: Particle system init: 40 particle groups (pool and update list), the second-camera particle buffer in multiplayer, resets the group pool, the 120 particles and all particle state words, creates the two point-source lights with their frames, posts the particle-ready message, fills the 32-entry cosine table and runs ParticleUpdateGlass. */
void ParticleInit(void)
{
    struct PGroup { int32_t f0; uint8_t pad04[0x1c]; int16_t f20; uint8_t pad22[6]; int16_t f28; uint8_t pad2a[2]; uint8_t f2c; uint8_t f2d; uint8_t f2e; uint8_t f2f; uint8_t f30; uint8_t pad31[11]; };
    struct PPart { uint32_t f0; uint8_t pad04[2]; int16_t f6; uint8_t pad08[0x6c]; };
    struct PLight { uint8_t pad00[0x2c]; SfAddress frame; uint8_t pad30[4]; };
    extern int16_t numGroups;
    extern struct PGroup *particleGroupPool;
    extern uint8_t *groupUpdateList;
    extern SfAddress camera2Particle;
    extern int16_t groupUpdateListIndex;
    extern int16_t D_8011F800;
    extern struct PPart D_8012FCBC[];
    extern struct PLight D_80133350[];
    extern int16_t D_8011F7C0;
    extern int16_t numActiveGroups;
    extern int16_t numActiveParticles;
    extern int16_t D_8011F7D0;
    extern uint32_t sf_particle_find_floor_override_8011f7c8;
    extern int16_t D_8011F83C;
    extern int8_t D_8011F7E4;
    extern int32_t fireLightGroup;
    extern int32_t prevFireLightGroup;
    extern int16_t particleTaserState;
    extern int32_t tracerGroup;
    extern int32_t shellGroup;
    extern int32_t D_8011F804;
    extern int8_t particleHotboxFlag;
    extern int8_t D_8011F82C;
    extern int8_t D_8011F828;
    extern int32_t D_80133304;
    extern int32_t D_80133300;
    extern int32_t particleWind;
    extern int8_t externalWindFlag;
    extern int32_t D_8011F7D4;
    extern int8_t D_8011F7E0;
    extern int16_t cosTable[];
    extern int32_t EGSFrameCreate(SfAddress *frame);
    extern void ParticleUpdateGlass(struct PGroup *pool);
    int32_t i;

    numGroups = 40;
    particleGroupPool = (struct PGroup *)EGSMemMalloc(numGroups * sizeof(struct PGroup));
    groupUpdateList = (uint8_t *)EGSMemMalloc(numGroups + 1);
    if (gMultiPlayerFlag != 0)
        camera2Particle = EGSMemMalloc(0x2D00);
    for (i = 0; i < numGroups; i++) {
        struct PGroup *g = &particleGroupPool[i];
        g->f2c = 0xFF;
        g->f2f = 0;
        g->f2d = 0;
        g->f2e = 0;
        g->f30 = i;
        g->f0 = 0;
        g->f28 = -1;
        g->f20 = 0;
        groupUpdateList[i] = 0xFF;
    }
    groupUpdateList[numGroups] = 0xFF;
    groupUpdateListIndex = 0;
    D_8011F800 = 0;
    for (i = 0; i < 120; i++) {
        D_8012FCBC[i].f6 = -0x8000;
        D_8012FCBC[i].f0 &= 0xF9FFFFFF;
    }
    D_8011F7C0 = 0;
    numActiveGroups = 0;
    numActiveParticles = 0;
    D_8011F7D0 = 0;
    sf_particle_find_floor_override_8011f7c8 = 0x80000001;
    D_8011F83C = 0;
    D_8011F7E4 = 0;
    fireLightGroup = 0;
    prevFireLightGroup = 0;
    particleTaserState = 0;
    tracerGroup = 0;
    shellGroup = 0;
    D_8011F804 = 0;
    particleHotboxFlag = 0;
    D_8011F82C = 0;
    D_8011F828 = 0;
    D_80133304 = 0;
    D_80133300 = 0;
    particleWind = 0;
    externalWindFlag = 0;
    D_8011F7D4 = 0;
    D_8011F7E0 = 0;
    for (i = 0; i < 2; i++) {
        EGSDisplayPointSourceInit((uint8_t *)&D_80133350[i]);
        EGSFrameCreate(&D_80133350[i].frame);
        EGSDisplayPointSourceFrame((uint32_t *)&D_80133350[i], D_80133350[i].frame);
        EGSDisplayPointSourceParams((uint8_t *)&D_80133350[i], 100, 0x20FFFFFF);
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    for (i = 0; i < 32; i++)
        cosTable[i] = rcos(i << 7);
    ParticleUpdateGlass(particleGroupPool);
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

/* InitFunction_089DC: Finish-init helper after iFinishWeaponCrateInit: follows the object's linked-object chain through gameObjectsInfo while each linked GOBJ exists and has type 10, giving each one the object's id at +0x48. Register hint (documented in source): more in $6. */
void InitFunction_089DC(struct Obj { int16_t f0; int16_t f2; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    register uint8_t more __asm__("$6") = 1; /* register hint: retail keeps the continue flag in a2 (gameObjectsInfo in a3); emits no code */
    int32_t id = obj->f2;

    do {
        id = gGOI[id].f30;
        if (id != -1 && gGobjArray[id] != 0 && ((uint8_t *)gGobjArray[id])[0x26] == 10)
            gGOI[id].f48 = obj->f2;
        else
            more = 0;
    } while (more);
}

/* InitFunction_0EDC0: Camera lens setup after CameraInit: copies the default 16-byte vector at 0x80158BEC twice and calls 0x80167510 with the projection distance rcos(0x19D) * 192 / rsin(0x19D), the table at 0x8011F04C, 0 and 2400. */
void InitFunction_0EDC0(void)
{
    typedef struct { int32_t v[4]; } Q;
    extern Q D_80158BEC;
    extern int32_t D_8011F04C;
    extern int32_t rsin(int32_t a);
    extern void func_80167510(Q *a, Q *b, int32_t c, int32_t *d, int32_t e, int32_t f);
    Q a, b;
    int32_t s;

    a = D_80158BEC;
    b = D_80158BEC;
    s = rcos(0x19D);
    func_80167510(&a, &b, s * 192 / rsin(0x19D), &D_8011F04C, 0, 0x960);
}

/* iFinishAssociatedFireInit: Fire association finish: walks the chain of linked fire objects (type 5) from the object, giving each its predecessor's id at +0x48, and when the chain ends at a real object calls 0x8015EA58 with the chain length and the last fire object. */
void iFinishAssociatedFireInit(struct Gobj { int16_t f0; int16_t f2; uint8_t pad04[0x22]; uint8_t f26; uint8_t f27; } *obj)
{
    struct GOI { uint8_t pad00[0x30]; int32_t f30; uint8_t pad34[0x14]; int16_t f48; uint8_t pad4a[2]; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern struct Gobj **gGobjs __asm__("gGobjArray");
    extern void func_8015EA58(int32_t count, struct Gobj *last);
    int32_t id;
    int32_t count;
    struct Gobj *prev;
    struct Gobj *g;

    id = gGOI[obj->f2].f30;
    if (id != -1 && !(obj->f27 & 2)) {
        prev = obj;
        count = 1;
        g = gGobjs[id];
        while (id != -1) {
            if (g->f26 != 5)
                break;
            gGOI[id].f48 = prev->f2;
            id = gGOI[g->f2].f30;
            prev = g;
            g = gGobjs[id];
            count++;
        }
        if (id != -1)
            func_8015EA58(count, prev);
    }
}

/* SOUNDObjInit: SOUND object init: clears +0x27, marks the object (+0x24 bit 2 set, bit 1 clear), looks its sound key up in the ambient-object sound table (0x8016A3D0) and copies the sound id and two bytes (or defaults for type 20), posts message 16/5 for type 127, and clears the mark when the key is not found. */
void SOUNDObjInit(struct Gobj { uint8_t pad00[0x24]; uint8_t f24; uint8_t f25; uint8_t f26; uint8_t f27; uint16_t f28; } *obj, int32_t id, int32_t type)
{
    typedef struct { int16_t ids[8]; int16_t ids2[8]; uint8_t a[8]; uint8_t b[8]; } LevelSoundInfo;
    typedef struct { int32_t count; LevelSoundInfo info; } LevelSoundSet;
    struct GOI { uint8_t pad00[0x4a]; int16_t f4a; };
    extern struct GOI *gGOI __asm__("gameObjectsInfo");
    extern LevelSoundSet D_8016A3D0;
    int32_t key;
    uint8_t found;
    int32_t i, n;

    key = gGOI[id].f4a;
    found = 0;
    obj->f27 = 0;
    obj->f24 = (obj->f24 & ~2) | 4;
    n = D_8016A3D0.count;
    for (i = 0; i < n; i++) {
        if (D_8016A3D0.info.ids[i] == key) {
            found = 1;
            if (type != 20) {
                obj->f28 = D_8016A3D0.info.ids2[i];
                obj->f26 = D_8016A3D0.info.a[i];
                obj->f25 = D_8016A3D0.info.b[i];
            } else {
                obj->f28 = 0x29;
                obj->f26 = 0;
                obj->f25 = 0;
            }
            if (type == 127)
                SysPostMessage(16, 5, id, id, 0, 0, 0, 0);
            break;
        }
    }
    if (!found)
        obj->f24 &= ~4;
}

/* iObjectAssociatedFireObjectModelCheck: Associated-fire model check: clears the object's fire index bits, finds the object's model key among the first (up to 7) keys of the fire table at 0x80168AA8 and adds the object to that key's list, else appends a new key and list (when fewer than 7) and bumps the count. */
void iObjectAssociatedFireObjectModelCheck(struct Gobj { uint8_t f0; uint8_t f1; int16_t f2; int32_t f4; struct Model { uint8_t pad00[0x10]; int32_t key; } *f8; } *obj)
{
    struct FireTab { int16_t count; int16_t pad; int32_t keys[7]; SfAddress lists[8]; };
    extern struct FireTab D_80168AA8;
    int32_t n, i, c, lim;
    uint8_t add;

    obj->f1 &= 0x80;
    obj->f4 &= ~0xFF;
    obj->f4 &= 0xFFFF0FFF;
    lim = 7;
    c = D_80168AA8.count;
    add = 1;
    if (c > lim)
        c = lim;
    n = c;
    for (i = 0; i < n; i++) {
        if (D_80168AA8.keys[i] == obj->f8->key) {
            add = 0;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            EGSListAdd(&D_80168AA8.lists[i], (uint32_t)obj);
            break;
        }
    }
    if (add) {
        if (D_80168AA8.count < 7) {
            i = D_80168AA8.count;
            obj->f4 = (obj->f4 & ~0xFF) | (uint8_t)i;
            D_80168AA8.keys[i] = obj->f8->key;
            D_80168AA8.lists[i] = 0;
            EGSListAdd(&D_80168AA8.lists[i], (uint32_t)obj);
        }
        D_80168AA8.count++;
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

/* FindMasterAnim: Finds (or creates) the master animation record for a model: initialises the masters on first use, searches masterAnimTMDs, else allocates a 120-byte record (flags, HMD registration or the 0xBADBAD00 marker flag), then clears the record's +0x20/+0x24/+0x2C and stores it in the caller's object. */
void *FindMasterAnim(int32_t *model, struct AnimObj { uint8_t pad00[0x10]; void *master; } *obj, int32_t flags)
{
    struct Master { uint8_t pad00[0x20]; int32_t f20; int32_t f24; int32_t f28; int32_t f2c; uint8_t pad30[0x44]; int32_t f74; };
    extern int16_t initObjectIndex_8011ED0E;
    extern int16_t maxMasterAnims;
    extern int32_t **masterAnimTMDs;
    extern struct Master **masterAnims;
    extern void InitMasters(void);
    extern void EGSDisplayRegisterHMD(int32_t *model);
    int32_t idx;
    int32_t i;
    struct Master *m;

    idx = -1;
    if (initObjectIndex_8011ED0E == -1)
        InitMasters();
    if (model != (int32_t *)-1) {
        for (i = 0; i < maxMasterAnims; i++) {
            if (masterAnimTMDs[i] == 0)
                break;
            if (masterAnimTMDs[i] == model) {
                idx = i;
                break;
            }
        }
    }
    if (idx == -1) {
        idx = initObjectIndex_8011ED0E;
        m = (struct Master *)EGSMemMalloc(0x78);
        masterAnims[initObjectIndex_8011ED0E] = m;
        masterAnimTMDs[initObjectIndex_8011ED0E++] = model;
        m->f28 = flags;
        m->f74 = -1;
        if (flags & 0x400000) {
            if (*model == 0xBADBAD00)
                m->f28 |= 0x800000;
            else
                EGSDisplayRegisterHMD(model);
        }
    }
    m = masterAnims[idx];
    m->f20 = 0;
    m->f24 = 0;
    m->f2c = 0;
    if (obj != 0)
        obj->master = m;
    return m;
}

/* WeaponInit: Weapon model init: for the 34 weapon model entries loads the model from the permanent hog, creates its master animation and attaches the 'X'-prefixed companion model, loads the vest model and its companion, creates the 30 weapon animation pool entries, and resets mWeaponUsed, gTaserGobjID and the weapon-ready flag. */
void WeaponInit(void)
{
    struct Master { uint8_t pad00[0x24]; uint32_t f24; };
    struct Anim { uint8_t pad00[9]; uint8_t f9; uint8_t pad0a[0xe]; int32_t f18; };
    struct WeaponModel { char *name; struct Master *master; uint8_t pad08[0x1c]; };
    extern struct WeaponModel D_8012F624[];
    extern uint8_t D_80158BA4[];
    extern uint8_t D_80158BE0[];
    extern struct Master *mVestMasterAnim;
    extern int32_t mWeaponUsed[];
    extern struct Anim *mWeaponAnimPool[];
    extern int16_t gTaserGobjID;
    extern uint8_t D_8011F724;
    extern int32_t EGSHogGetBlockByName(SfAddress hog, char *name, uint32_t *out);
    extern struct Master *EGSAnimCreateMasterAnim(uint32_t model, int32_t flags);
    extern void EGSAnimSimpleCreate(uint32_t model, int32_t a, int32_t flags, struct Anim **out);
    char buf[16];
    uint32_t model;
    int32_t i;

    model = 0;
    for (i = 0; i < 34; i++) {
        if (D_8012F624[i].name != 0 && D_8012F624[i].name[0] != 0
            && EGSHogGetBlockByName(sf_level_permanent_hog_word, D_8012F624[i].name, &model) == 0) {
            D_8012F624[i].master = EGSAnimCreateMasterAnim(model, 0x4010000);
            strcpy(buf, D_8012F624[i].name);
            buf[0] = 'X';
            if (EGSHogGetBlockByName(sf_level_permanent_hog_word, buf, &model) == 0)
                D_8012F624[i].master->f24 = model;
        } else {
            D_8012F624[i].master = 0;
        }
    }
    LevelGetModel((uint32_t)D_80158BA4, &model);
    mVestMasterAnim = EGSAnimCreateMasterAnim(model, 0x4010000);
    LevelGetModel((uint32_t)D_80158BE0, &model);
    mVestMasterAnim->f24 = model;
    for (i = 0; i < 30; i++) {
        if (model != 0) {
            EGSAnimSimpleCreate(model, 0, 0x4010000, &mWeaponAnimPool[i]);
            mWeaponAnimPool[i]->f18 = 0;
            mWeaponAnimPool[i]->f9 = 0x11;
        }
        mWeaponUsed[i] = -1;
    }
    gTaserGobjID = -1;
    D_8011F724 = 1;
}
