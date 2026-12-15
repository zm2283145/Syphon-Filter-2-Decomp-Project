#include "sf/recovered.h"

void PostEventCAS(short id, int event)
{
    SysPostMessage(1, 2, 0xffff, 0xffff, ((id | (event << 9)) & 0xffff) | 0x1d0000, 0, 0, 0);
}

/* ObjectInitData: SYPHON.MAP name. Level-start reset of the object module tables: targetable list, flashlight
 * special-light data, the ten looping object sound blocks (fans use mode 2 on levels 18/20, vehicles on levels
 * 4/11) and the string/sound/hanging-string object tables. */
void ObjectInitData(void)
{
    typedef struct { int count; int id[3]; } TargetableList;
    typedef struct { int count; int16_t a[8]; int16_t b[8]; int16_t c[8]; uint8_t on[8]; int mode[8]; } SoundTable;
    typedef struct { int count; int16_t a[4]; int16_t b[4]; int c[4]; } StringTable;
    typedef struct { int count; int a[4]; int b[4]; } HStringInfo;
    extern uint8_t gNotKilledByMovingObject;
    extern TargetableList mObjectTargetableList;
    extern uint32_t mFlashlightData[];
    extern uint32_t mFallingCatwalkSndData[];
    extern uint32_t mFallingDebrisSndData[];
    extern uint32_t mFanSndData[];
    extern uint32_t mGenSndData[];
    extern uint32_t mSmallFireSndData[];
    extern uint32_t mMedFireSndData[];
    extern uint32_t mSirenSndData[];
    extern uint32_t mTgtSpecialSndData[];
    extern uint32_t mVehicleSndData[];
    extern uint32_t mWaterSndData[];
    extern SoundTable gObjectSoundTable;
    extern StringTable gObjectStringTable;
    extern HStringInfo mHStringObjectInfo;
    extern int16_t gSysInfo;
    extern void iObjectFlashlightShow(void);
    extern void iObjectFlashlightHide(void);
    int i;

    gNotKilledByMovingObject = 1;
    mObjectTargetableList.count = 0;
    for (i = 0; i < 3; i++) {
        mObjectTargetableList.id[i] = -1;
    }
    ObjectSpecialLightDataInit(mFlashlightData, (uint32_t)iObjectFlashlightShow, (uint32_t)iObjectFlashlightHide, 0);
    ObjectSoundBlockInit(mFallingCatwalkSndData);
    ObjectSoundBlockInit(mFallingDebrisSndData);
    if (gSysInfo == 18 || gSysInfo == 20) {
        mFanSndData[0] = 2;
    }
    ObjectSoundBlockInit(mFanSndData);
    ObjectSoundBlockInit(mGenSndData);
    ObjectSoundBlockInit(mSmallFireSndData);
    ObjectSoundBlockInit(mMedFireSndData);
    ObjectSoundBlockInit(mTgtSpecialSndData);
    ObjectSoundBlockInit(mSirenSndData);
    if (gSysInfo == 4 || gSysInfo == 11) {
        mVehicleSndData[0] = 2;
    }
    ObjectSoundBlockInit(mVehicleSndData);
    ObjectSoundBlockInit(mWaterSndData);
    gObjectSoundTable.count = 0;
    for (i = 0; i < 8; i++) {
        gObjectSoundTable.a[i] = -1;
        gObjectSoundTable.b[i] = -1;
        gObjectSoundTable.c[i] = 0;
        gObjectSoundTable.on[i] = 0;
        gObjectSoundTable.mode[i] = 4;
    }
    gObjectStringTable.count = 0;
    for (i = 0; i < 4; i++) {
        gObjectStringTable.a[i] = 0;
        gObjectStringTable.b[i] = 0;
        gObjectStringTable.c[i] = 0;
    }
    mHStringObjectInfo.count = 0;
    for (i = 0; i < 4; i++) {
        mHStringObjectInfo.a[i] = -1;
        mHStringObjectInfo.b[i] = -1;
    }
}

void objIDGetInitPosition(int16_t id, int32_t *position)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    int32_t *start = (int32_t *)((uint32_t)offset + (uint32_t)base + 0x18);
    position[0] = start[0];
    position[1] = start[1];
    position[2] = start[2];
}

void ObjectIDGetPosition(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitPosition(short, int *);
    int *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(int **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[5];
        out[1] = f[6];
        out[2] = f[7];
        out[1] = -out[1];
    } else {
        objIDGetInitPosition(id, out);
    }
}

void objIDGetInitOrientation(int16_t id, int32_t *orientation)
{
    int32_t offset = id * 76;
    uint8_t *base = gameObjectsInfo;
    uint8_t *info = (uint8_t *)((uint32_t)offset + (uint32_t)base);
    orientation[0] = *(int16_t *)(info + 0x08);
    orientation[1] = *(int16_t *)(info + 0x0e);
    orientation[2] = *(int16_t *)(info + 0x14);
}

void ObjectIDGetOrientation(short id, int *out)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern uint8_t *gameObjectsModelInfo;
    extern void objIDGetInitOrientation(short, int *);
    short *f;
    if (id == *(short *)(gPlayerInfo[0].gobj + 2)
        || (gMultiPlayerFlag && id == *(short *)(gPlayerInfo[1].gobj + 2))
        || **(uint8_t **)(gameObjectsModelInfo + *(int *)(gameObjectsInfo + id * 76) * 20 + 4)) {
        f = *(short **)(*(uint8_t **)((uint8_t *)gGobjArray[id] + 8) + 12);
        out[0] = f[2];
        out[1] = f[5];
        out[2] = f[8];
        out[1] = -out[1];
    } else {
        objIDGetInitOrientation(id, out);
    }
}

void ObjectGetTransformedBoundingBox(uint8_t *object, int32_t *box)
{
    typedef struct { int32_t x, y, z, pad; } SfBoxVector;
    extern void EGSCollideGetTransformedBox(void *collide, int32_t mode, SfBoxVector *out);
    extern void EGSGeometry_GetBoundingBox(SfBoxVector *points, int32_t count, int32_t *box);
    SfBoxVector corner[8];
    SfBoxVector axes[4];

    EGSCollideGetTransformedBox(*(void **)(object + 8), 0, axes);
    corner[0] = axes[0];
    corner[1].x = axes[0].x + axes[1].x;
    corner[1].y = axes[0].y + axes[1].y;
    corner[1].z = axes[0].z + axes[1].z;
    corner[2].x = axes[0].x + axes[3].x;
    corner[2].y = axes[0].y + axes[3].y;
    corner[2].z = axes[0].z + axes[3].z;
    corner[3].x = axes[1].x + corner[2].x;
    corner[3].y = axes[1].y + corner[2].y;
    corner[3].z = axes[1].z + corner[2].z;
    corner[4].x = corner[0].x + axes[2].x;
    corner[4].y = corner[0].y + axes[2].y;
    corner[4].z = corner[0].z + axes[2].z;
    corner[5].x = corner[1].x + axes[2].x;
    corner[5].y = corner[1].y + axes[2].y;
    corner[5].z = corner[1].z + axes[2].z;
    corner[6].x = corner[2].x + axes[2].x;
    corner[6].y = corner[2].y + axes[2].y;
    corner[6].z = corner[2].z + axes[2].z;
    corner[7].x = corner[3].x + axes[2].x;
    corner[7].y = corner[3].y + axes[2].y;
    corner[7].z = corner[3].z + axes[2].z;
    EGSGeometry_GetBoundingBox(corner, 8, box);
}

void ObjectRadarAdd(int id)
{
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gPlayerInfo[];
    extern void InterfaceRadarAddGobj(void *interface, int id);
    extern void InterfaceRadarRemoveGobj(void *interface, int id);
    if (!gMultiPlayerFlag) {
        InterfaceRadarAddGobj(*(void **)(gPlayerInfo + 216), id);
    }
}

void ObjectRadarRemove(int id)
{
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t gPlayerInfo[];
    extern void InterfaceRadarAddGobj(void *interface, int id);
    extern void InterfaceRadarRemoveGobj(void *interface, int id);
    if (!gMultiPlayerFlag) {
        InterfaceRadarRemoveGobj(*(void **)(gPlayerInfo + 216), id);
    }
}

void ObjectSetBlinkingRadar(int id)
{
    extern void ObjectRadarAdd(int);
    unsigned char *object = (unsigned char *)gGobjArray[id];
    int flags = object[0x27];
    int type = object[0x26];
    object[0x27] = flags | 0x20;
    if (type != 2 && type != 17)
        object[0x27] = flags | 0x30;
    if (**(int **)(object + 8))
        ObjectRadarAdd(id);
}

void ObjectClearBlinkingRadar(int id)
{
    extern void ObjectRadarRemove(int);
    unsigned char *object = (unsigned char *)gGobjArray[id];
    int flags = object[0x27];
    int type = object[0x26];
    object[0x27] = flags & ~0x20;
    if (type != 2 && type != 17)
        object[0x27] = flags & ~0x30;
    if (**(int **)(object + 8))
        ObjectRadarRemove(id);
}

void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t i;
    uint32_t fill;
    block[0] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[1 + i] = fill;
    block[13] = (uint32_t)-1;
    block[14] = a1;
    block[15] = a2;
    block[16] = a3;
}

void ObjectSpecialLightStart(int *light, short *data)
{
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    if (light[0] != 12) {
        light[light[0] + 1] = data[1];
        light[0]++;
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
    }
}

/* ObjectSpecialLightStop: SYPHON.MAP name (SF2 0x800431D0, 380 bytes in both games). Removes object 'data' (id at +2)
 * from the special-light list (count +0, up to 12 ids from +4, current id +52, hide callback +60, may-hide check +64).
 * The current light is then hidden (when the removed one was not the current light, only if there is one and the
 * may-hide check allows it) and the light timer is restarted with no current light. */
void ObjectSpecialLightStop(void *light_, short *data)
{
    typedef struct {
        int count;
        int ids[12];
        int current;
        int pad[1];
        void (*hide)(uint32_t gobj);
        unsigned char (*mayHide)(short *data, int current);
    } SfSpecialLight;
#define light ((SfSpecialLight *)light_)
    extern void iObjectSpecialLightCallback();
    extern void SysExeTickQueueTimer(void *, int, SfSpecialLight *);
    extern uint32_t *gGobjArray;
    unsigned char wasCurrent = 0;
    unsigned char found = 0;
    int n;
    int i;
    int j;
    int k;

    n = light->count;
    for (i = 0; i < n; i++) {
        if (light->ids[i] == data[1]) {
            found = 1;
            wasCurrent = light->ids[i] == light->current;
            break;
        }
    }
    if (!found)
        return;
    if (--light->count < 0)
        light->count = 0;
    n = light->count;
    for (j = i, k = i + 1; j < n; j++, k++)
        light->ids[j] = light->ids[k];
    light->ids[n] = -1;
    if (!wasCurrent) {
        if (light->current == -1)
            return;
        if (light->mayHide == 0)
            return;
        if (!light->mayHide(data, light->current))
            return;
    }
    light->hide(gGobjArray[light->current]);
    light->current = -1;
    SysExeTickQueueTimer(iObjectSpecialLightCallback, 1, light);
#undef light
}

/* iObjectSpecialLightCallback: SYPHON.MAP name (ported from the SF3 main-a match) (512 bytes in both games). Periodic timer callback of
 * a "special light" group: finds the closest (fuzzy XZ distance from the player's position) live object of the
 * group whose flag 0x40 is set, and when it differs from the current one asks the optional filter callback (+64),
 * calls the hide callback (+60) for the old object and the show callback (+56) for the new one. Re-queues itself
 * every 11 ticks. Field names are guesses. */
void iObjectSpecialLightCallback(void *group_)
{
    typedef struct {
        int32_t count;
        int32_t ids[12];
        int32_t current;
        void (*show)(uint8_t *gobj);
        void (*hide)(uint8_t *gobj);
        uint8_t (*filter)(uint8_t *gobj, int32_t current);
    } SpecialLightGroup;

    typedef struct { int32_t v[4]; } SpecialLightVec;
    SpecialLightGroup *group = group_;
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int32_t id, int32_t *pos);
    extern int EGSGeometry_GetFuzzyXZDistancePoint2Point(int *left, int *right, int *distance);
    extern void SysExeTickQueueTimer(void *callback, uint32_t ticks, void *data);
    int32_t best = -1;
    int32_t bestDist;
    int32_t i;
    int32_t n;
    uint8_t *gobj;
    int32_t pos[4];
    SpecialLightVec cam;
    int32_t dist;
    int32_t cur;

    if (group->count) {
        cam = *(SpecialLightVec *)*(uint8_t **)(gPlayerInfo + 12);
        bestDist = 0x7FFFFFFF;
        n = group->count;
        for (i = 0; i < n; i++) {
            gobj = gGobjArray_l[group->ids[i]];
            ObjectIDGetPosition((int16_t)group->ids[i], pos);
            EGSGeometry_GetFuzzyXZDistancePoint2Point(cam.v, pos, &dist);
            if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) > 0 && (gobj[0] & 0x40) && dist < bestDist) {
                best = group->ids[i];
                bestDist = dist;
            }
        }
        if (best != -1 && (cur = group->current) != best) {
            if (group->filter == 0 || !group->filter(gGobjArray_l[best], cur)) {
                if (group->current != -1)
                    group->hide(gGobjArray_l[group->current]);
                group->current = best;
                group->show(gGobjArray_l[best]);
            }
        }
        SysExeTickQueueTimer(iObjectSpecialLightCallback, 11, group);
    }
}

/* iObjectFlashlightShow: SYPHON.MAP name. Sets the flashlight object's on bit (posting message 9/4 for type-64
 * objects, clearing the bit otherwise), adds its movement, resets its light offset (+224 of the movement info) to
 * (0, 0xE38E3, 0) and switches its light (gameObjectsInfo[id] +36) on. */
void iObjectFlashlightShow(uint8_t *obj)
{
    struct vec4 { int32_t x, y, z, w; };
    extern void MovementAddGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOn(void *light);
    struct vec4 v;

    if ((gameObjectsInfo + *(int16_t *)(obj + 2) * 76)[42] == 64) {
        obj[0] |= 1;
        SysPostMessage(9, 4, *(int16_t *)(obj + 2), *(int16_t *)(obj + 2), 0, 0, 0, 0);
    } else {
        obj[0] &= ~1;
    }
    MovementAddGobj(obj);
    v.z = 0;
    v.x = 0;
    v.y = 0xE38E3;
    *(struct vec4 *)(*(uint8_t **)(obj + 12) + 224) = v;
    EGSDisplayFlashlightOn(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}

/* iObjectFlashlightHide: SYPHON.MAP name. Clears the flashlight object's on bit, removes its movement and switches its
 * light (gameObjectsInfo[id] +36) off. */
void iObjectFlashlightHide(uint8_t *obj)
{
    extern void MovementRemoveGobj(uint8_t *obj);
    extern void EGSDisplayFlashlightOff(void *light);

    obj[0] &= ~1;
    MovementRemoveGobj(obj);
    EGSDisplayFlashlightOff(*(void **)(gameObjectsInfo + *(int16_t *)(obj + 2) * 76 + 36));
}

/* ObjectRotatingFlashlightSectorsShow: SYPHON.MAP name (ported from the SF3 main-a match) (iObjectFlashlightHide,
 * ObjectRotatingFlashlightSectorsShow, iObjectFlashlightSectorsShow in both games; 164 bytes in both). Lights every
 * sector of room 'room' (gLevData + room * 16 + 144, up to 14 entries, 255 ends, 254 skipped) for 'camera' and returns
 * the current sector of player 1's camera (+416). The first argument is unused. */
int32_t ObjectRotatingFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int32_t room)
{
    extern uint8_t *gLevData;
    extern struct { uint8_t pad[224]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;
    int end;

    i = 0;
    end = 255;
loop:
    {
        int sector = *list;
        if (sector == end || i == 14)
            goto done;
        if (sector != 254)
            EGSDisplayFlashlightSector(camera, sector, 1);
        list++;
        i++;
        goto loop;
    }
done:
    return *(int16_t *)(*gPlayerInfo.camera + 416);
}

int iObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *camera, int room, unsigned char once)
{
    struct act { int count; uint8_t **objs; };
    extern uint8_t *gLevData;
    extern struct act *objActivationList;
    extern struct { uint8_t pad[224]; uint8_t **camera; } gPlayerInfo;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    uint8_t *list = gLevData + room * 16 + 144;
    int i;

    for (i = 0; ; list++, i++) {
        int sector = *list;
        if (sector == 255 || i == 14) {
            break;
        }
        if (sector != 254) {
            struct act *a = &objActivationList[sector];
            int j;
            for (j = 0; j < a->count; j++) {
                if (*(short *)(*(uint8_t **)(a->objs[j] + 52) + 2) == *(short *)(obj + 2)) {
                    EGSDisplayFlashlightSector(camera, sector, 1);
                    if (!once) {
                        return sector;
                    }
                    break;
                }
            }
        }
    }
    return *(short *)(*gPlayerInfo.camera + 416);
}

void ObjectFlashlightSectorsShow(uint8_t *obj, uint8_t *display)
{
    struct activation { int count; uint8_t **list; };
    extern uint8_t *gLevData;
    extern struct activation *objActivationList;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    int count = *(int *)(gLevData + 136);
    int i;
    int j;
    for (i = 0; i < count; i++) {
        struct activation *act = &objActivationList[i];
        for (j = 0; j < act->count; j++) {
            if (*(short *)(*(uint8_t **)(act->list[j] + 52) + 2) == *(short *)(obj + 2)) {
                EGSDisplayFlashlightSector(display, i, 1);
                break;
            }
        }
    }
}

void ObjectFlashlightSectorsHide(uint8_t *obj)
{
    extern int gNumSectors;
    extern void EGSDisplayFlashlightSector(uint8_t *, int, int);
    inline uint32_t iBitArrayTest(int32_t index, uint32_t *bits)
    {
        int32_t word;
        uint32_t mask;
        uint32_t tag = (uint32_t)bits & 3;
        if (tag) {
            index += tag << 3;
            bits = (uint32_t *)((uint32_t)bits & ~3u);
        }
        word = index >> 5;
        mask = 1 << (index & 0x1f);
        return (bits[word] & mask) != 0;
    }
    uint32_t *sectors = (uint32_t *)(obj + 64);
    int i;
    for (i = 0; i < gNumSectors; i++) {
        if (iBitArrayTest(i, sectors))
            EGSDisplayFlashlightSector(obj, i, 0);
    }
}

int ObjectGetSong(int category, int subtype, int type, int *flag, int *song)
{
    extern struct { int count; short category[8]; short subtype[8]; short song[8]; unsigned char flag[8]; int type[8]; } gObjectSoundTable;
    int count = gObjectSoundTable.count;
    int i;
    for (i = 0; i < count; i++) {
        if (gObjectSoundTable.type[i] == type && gObjectSoundTable.category[i] == category
            && (gObjectSoundTable.subtype[i] == subtype || gObjectSoundTable.subtype[i] == -1)) {
            if (gObjectSoundTable.song[i] != -1) {
                *song = gObjectSoundTable.song[i];
                *flag = gObjectSoundTable.flag[i];
                return 1;
            }
            *song = gObjectSoundTable.song[i];
            return 0;
        }
    }
    return 0;
}

/* ObjectPlaySong: SYPHON.MAP name (adapted from SF3 main-a's match). Looks up bank/song with ObjectGetSong; bank 0 song 13
 * plays the periodic song, song -1 plays nothing, and bank 0 song 42 plays without its source object when gSysInfo[0]
 * is 7. Returns the voice from SysPlaySong (or the song id). */
int16_t ObjectPlaySong(int32_t a, int32_t b, int32_t c, int32_t bank, int32_t song, int32_t source, int32_t flags)
{
    extern int16_t gSysInfo[];
    extern void ObjectGetSong(int32_t a, int32_t b, int32_t c, int32_t *bank, int32_t *song);
    extern int32_t SysPlaySong(int32_t bank, int32_t song, int32_t source, int32_t flags);
    extern void SysSoundPlayPeriodicSong(int32_t a, int32_t b, int32_t source, int32_t flags);
    int32_t src;

    ObjectGetSong(a, b, c, &bank, &song);
    if (bank != 0 || song != 13) {
        if (song == -1) {
            return -1;
        }
        src = source;
        if (bank == 0 && song == 42 && gSysInfo[0] == 7) {
            src = 0;
        }
        return SysPlaySong(bank, song, src, flags);
    }
    SysSoundPlayPeriodicSong(0, 13, source, flags);
    return song;
}

void ObjectStopSong(int a, int b, int c, int owner, int song)
{
    extern void ObjectGetSong(int, int, int, int *, int *);
    extern void SysStopSong(int, int);
    extern void SysSoundStopPeriodicSong(int, int);
    ObjectGetSong(a, b, c, &owner, &song);
    if (owner != 0 || song != 13) {
        if (song != -1)
            SysStopSong(owner, song);
    } else {
        SysSoundStopPeriodicSong(0, 13);
    }
}

void ObjectStartAmbientSoundCheck(int a, int b, int c, int d, int e)
{
    extern void ObjectPlaySong(int, int, int, int, int, int, int);
    ObjectPlaySong(a, b, c, -1, -1, d, e);
}

void ObjectStopAmbientSoundCheck(int a, int b, int c)
{
    extern void ObjectStopSong(int, int, int, int, int);
    ObjectStopSong(a, b, c, -1, -1);
}

void ObjectSoundBlockInit(uint32_t *block)
{
    int32_t i;
    uint32_t fill;
    block[1] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[2 + i] = fill;
}

/* ObjectSoundBlockStart: SYPHON.MAP name. Stores the block's two song parameters, advances its cyclic index and starts
 * the indexed song for the owning object's type/subtype. */
void ObjectSoundBlockStart(int *block, int a, int b, short *object)
{
    extern void ObjectPlaySong(int, int, int, int, int, short *, int);
    uint8_t *info;
    block[14] = a;
    block[15] = b;
    if (block[1] < block[0] - 1)
        block[1]++;
    else
        block[1] = 0;
    info = (uint8_t *)(object[1] * 76 + (int)gameObjectsInfo);
    ObjectPlaySong(info[0x2a], *(short *)(info + 0x4a), 1, a, b + block[1], object, 0);
}

int ObjectSndGenStart(int a, int b, uint8_t *obj)
{
    extern uint8_t *gameObjectsInfo;
    extern short ObjectPlaySong(int song, int volume, int loop, int a, int b, uint8_t *obj, int c);
    int handle = obj[1] & 0x7F;

    if (handle == 0) {
        int song = (short)ObjectPlaySong((gameObjectsInfo + *(short *)(obj + 2) * 76)[42], *(short *)((gameObjectsInfo + *(short *)(obj + 2) * 76) + 74), 1, a, b, obj[38] != 17 ? obj : 0, 0);
        if (song != -1) {
            obj[1] = (obj[1] & 0x80) | (song & 0x7F);
        }
        handle = song;
    }
    return handle;
}

void ObjectSndGenStop(int object, unsigned char *sound)
{
    extern void SysStopSong(int, int);
    int song = sound[1] & 0x7f;
    if (song) {
        SysStopSong(object, song);
        sound[1] &= 0x80;
    }
}

void ObjectSoundBlockLoopStart(int *block, int a, int b, short *object)
{
    extern void iObjectSoundBlockLoopCallback();
    extern void SysExeTickQueueTimer(void *, int, int *);
    int count;
    int i;
    block[14] = a;
    block[15] = b;
    if (block[1] == 12)
        return;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == object[1])
            return;
    }
    block[count + 2] = object[1];
    block[1]++;
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 1, block);
}

void ObjectSoundBlockLoopStop(int *block, unsigned char *sound)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count;
    int i;
    int j;

    block[1]--;
    if (block[1] < 0)
        block[1] = 0;
    count = block[1];
    for (i = 0; i < count; i++) {
        if (block[i + 2] == ((short *)sound)[1])
            break;
    }
    j = i + 1;
    if (i < count) {
        for (; i < count; i++, j++)
            block[i + 2] = block[j + 2];
    }
    block[count + 2] = -1;
    if (sound[1] & 0x7f)
        ObjectSndGenStop(block[14], sound);
}

void iObjectSoundBlockLoopStopAll(int *block)
{
    extern void ObjectSndGenStop(int, unsigned char *);
    int count = block[1];
    int i;
    for (i = 0; i < count; i++) {
        unsigned char *gobj = (unsigned char *)gGobjArray[block[i + 2]];
        if (gobj[1] & 0x7f) {
            ObjectSndGenStop(block[14], gobj);
            block[i + 2] = -1;
        }
    }
    block[1] = 0;
}

/* SYPHON.MAP iObjectSoundBlockLoopCallback. Starts the looping sound on the
 * live members of a sound block (all of them, or only the one nearest the
 * player) and re-queues itself every five ticks. */
void iObjectSoundBlockLoopCallback(uint8_t *block)
{
#define ALIVE(g) (*(int16_t *)(*(uint8_t **)((g) + 0x18) + 8) > 0 || (g)[0x26] == 7 || (g)[0x26] == 0x11 || (gameObjectsInfo + *(int16_t *)((g) + 2) * 0x4C)[0x2A] == 0x1F)
    extern uint8_t *gPlayerInfo;
    extern void ObjectIDGetPosition(int16_t id, int32_t *pos);
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(int32_t *a, int32_t *b, int32_t *dist);
    extern void ObjectSndGenStart(int32_t snd, int32_t arg, uint8_t *gobj);
    extern void ObjectSndGenStop(int32_t snd, uint8_t *gobj);
    extern void SysExeTickQueueTimer(void (*cb)(uint8_t *), int32_t ticks, uint8_t *arg);
    struct { int32_t v[4]; } pos;
    struct { int32_t v[4]; } player;
    int32_t dist;
    int32_t bestId;
    int32_t best;
    int32_t active;
    int32_t count;
    int32_t i;
    uint8_t *gobj;

    bestId = -1;
    if (*(int32_t *)(block + 4) == 0) return;
    best = 0x7FFFFFFF;
    player = *(typeof(player) *)*(uint8_t **)(gPlayerInfo + 0xC);
    active = 0;
    count = *(int32_t *)(block + 4);
    for (i = 0; i < count; i++) {
        gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
        ObjectIDGetPosition(((int32_t *)(block + 8))[i], pos.v);
        EGSGeometry_GetFuzzyXZDistancePoint2Point(player.v, pos.v, &dist);
        if ((gobj[0] & 0x40) && ALIVE(gobj)) {
            if (*(int32_t *)block >= 2) {
                if (active == *(int32_t *)block) continue;
                if (!(gobj[1] & 0x7F)) {
                    ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
                }
            } else if (dist < best) {
                bestId = ((int32_t *)(block + 8))[i];
                best = dist;
            }
            if (gobj[1] & 0x7F) {
                active++;
            }
        }
        if ((gobj[1] & 0x7F) && !(gobj[0] & 0x40) && ALIVE(gobj)) {
            ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
        }
    }
    if (*(int32_t *)block == 1 && bestId != -1) {
        if (active > 0) {
            for (i = 0; i < count; i++) {
                gobj = (uint8_t *)gGobjArray[((int32_t *)(block + 8))[i]];
                if (*(int16_t *)(gobj + 2) != bestId && (gobj[1] & 0x7F)) {
                    ObjectSndGenStop(*(int32_t *)(block + 0x38), gobj);
                }
            }
        }
        gobj = (uint8_t *)gGobjArray[bestId];
        if (!(gobj[1] & 0x7F)) {
            ObjectSndGenStart(*(int32_t *)(block + 0x38), *(int32_t *)(block + 0x3C), gobj);
        }
    }
    SysExeTickQueueTimer(iObjectSoundBlockLoopCallback, 5, block);
#undef ALIVE
}

void ObjectRemoveAndIgnoreBulletHoles(unsigned char *object)
{
    extern void EGSDisplayRemoveDamage(unsigned char *);
    if (object[0x24] & 0x80) {
        object[0x24] &= 0x7f;
        EGSDisplayRemoveDamage(object);
    }
}

void ObjectForceAnimDisplayState(uint8_t *obj, int show)
{
    extern void EGSDisplayAddAnim(uint8_t *, uint8_t *);
    extern void EGSDisplayDeleteAnim(uint8_t *, uint8_t *);
    if (obj[39] & 2)
        return;
    if (show) {
        EGSDisplayAddAnim(gCameraArray, *(uint8_t **)(obj + 8));
        (*(uint8_t **)(obj + 8))[8] &= ~8;
        SysPostMessage(5, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
    } else {
        SysPostMessage(4, 5, *(short *)(obj + 2), *(short *)(obj + 2), 0, 0, 0, 0);
        (*(uint8_t **)(obj + 8))[8] |= 8;
        EGSDisplayDeleteAnim(gCameraArray, *(uint8_t **)(obj + 8));
    }
}

/* ObjectHierarchialPartsProcessing: SYPHON.MAP name (port of SF3's match). For every game object whose parent id (or
 * link id for kind-4 objects) is the given parent and that passes test(part, kind), calls fn(part, arg) and, for
 * non-kind-4 parts, also fn on the linked object. */
void ObjectHierarchialPartsProcessing(uint8_t *parent, void *arg, uint8_t (*test)(uint8_t *, int), void (*fn)(uint8_t *, void *))
{
    typedef struct {
        uint8_t pad0[42];
        uint8_t kind;
        uint8_t pad43[5];
        int32_t parent;
        uint8_t pad52[20];
        int16_t link;
        int16_t pad74;
    } ObjectInfo76;
    extern int32_t gLevelGameObjCount;
    int i;
    int id;
    uint8_t *part;

    for (i = 0; i < gLevelGameObjCount; i++) {
        part = (uint8_t *)gGobjArray[i];
        if (part == 0)
            continue;
        if (part[38] != 4)
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].parent;
        else
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
        if (id != *(int16_t *)(parent + 2))
            continue;
        if (!test(part, ((ObjectInfo76 *)gameObjectsInfo)[i].kind))
            continue;
        fn(part, arg);
        if (part[38] != 4) {
            id = ((ObjectInfo76 *)gameObjectsInfo)[i].link;
            if (id != -1)
                fn((uint8_t *)gGobjArray[id], arg);
        }
    }
}

int ObjectInvisibleMatchToRefID(short refID, short type)
{
#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray_l[_i]; \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
    typedef struct {
        uint8_t pad0[42];
        uint8_t type;
        uint8_t pad1[5];
        int32_t refID;
        uint8_t pad2[24];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern int gLevelGameObjCount;
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo_l[i].type &&
            gameObjectsInfo_l[i].refID == refID) {
            return i;
        }
    }
    return refID;
}

uint8_t *ObjectMatchToRefID(short refID, short type)
{
#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray_l[_i]; \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
    typedef struct {
        uint8_t pad0[42];
        uint8_t type;
        uint8_t pad1[5];
        int32_t refID;
        uint8_t pad2[24];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern int gLevelGameObjCount;
    int i;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!OBJECT_GOBJ_INACTIVE(i) && type == gameObjectsInfo_l[i].type && gameObjectsInfo_l[i].refID == refID) {
            uint8_t *gobj = gGobjArray_l[i];

            if (gobj != 0 && gobj[38] != 4) {
                return gobj;
            }
        }
    }
    return gGobjArray_l[refID];
}

uint8_t *ObjectMatchToRefIDByCatID(short ref, short category)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(int *)(gameObjectsInfo + i * 76 + 48) == ref)
                return gobj;
        }
    }
    return (uint8_t *)gGobjArray[ref];
}

int ObjectMatchToRefID2ByCatID(int ref, int category, int *out)
{
    extern int gLevelGameObjCount;
    extern int LevelGameObjectIsInvisibleClass(short);
    int i;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (!(unsigned char)LevelGameObjectIsInvisibleClass(i)) {
            uint8_t *gobj = (uint8_t *)gGobjArray[i];
            if (gobj && category == gobj[38] && *(short *)(gameObjectsInfo + i * 76 + 72) == ref) {
                *out = i;
                return 1;
            }
        }
    }
    *out = ref;
    return 0;
}

int ObjectMatchTwoToRefID(int refID, int type, int *first, int *second, unsigned char reset)
{
#define OBJECT_GOBJ_INACTIVE(index) ({ int16_t _i = (index); int16_t _r = 0; \
    uint8_t *_g = gGobjArray_l[_i]; \
    if (_g == 0 || *(int32_t *)(_g + 8) == 0) _r = 1; _r; })
    typedef struct {
        uint8_t pad0[42];
        uint8_t type;
        uint8_t pad1[5];
        int32_t refID;
        uint8_t pad2[24];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    extern int gLevelGameObjCount;
    int i;

    if (reset) {
        *first = -1;
    }
    *second = -1;
    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo_l[i].type && gameObjectsInfo_l[i].refID == refID) {
            if (OBJECT_GOBJ_INACTIVE(i) || gGobjArray_l[i][38] != 4) {
                if (*first == -1) {
                    *first = i;
                } else if (*first != i) {
                    *second = i;
                    return 1;
                }
            }
        }
    }
    return 0;
}

void ObjectRefMultiSYSPOSTMSG4Ex(short id, short from, unsigned char type, unsigned char message,
                                 uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7)
{
    short cur = id;
    unsigned char more = 1;

    do {
        cur = *(int *)(gameObjectsInfo + cur * 76 + 48);
        if (cur != -1) {
            uint8_t *g = (uint8_t *)gGobjArray[cur];
            if (g && g[38] == 4) {
                more = 0;
            }
            SysPostMessage(type, message, from, cur, arg4, arg5, arg6, arg7);
        } else {
            more = 0;
        }
    } while (more);
}

void ObjectTurnOnString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern struct {
        int32_t count;
        int16_t object_class[4];
        int16_t object_subtype[4];
        char *string[4];
    } gObjectStringTable;
    extern struct { uint8_t unknown_00[0xd8]; int32_t interface; uint8_t unknown_dc[0x480]; } gPlayerInfo[];
    extern int32_t InterfaceAddMarker(int32_t interface, int16_t *object, char *string, int32_t color);
    int32_t count = mHStringObjectInfo.count;
    uint8_t *info;
    char *string;
    int32_t object_class, object_subtype;
    int32_t i;

    if (count >= 4)
        return;
    for (i = 0; i < count; i++)
        if (mHStringObjectInfo.object_id[i] == object[1])
            return;
    i = 0;
    count = gObjectStringTable.count;
    info = (uint8_t *)(object[1] * 76 + (uintptr_t)gameObjectsInfo);
    object_class = info[42];
    object_subtype = *(int16_t *)(info + 74);
    string = 0;
    for (; i < count; i++) {
        if (gObjectStringTable.object_class[i] == object_class
            && (gObjectStringTable.object_subtype[i] == object_subtype
                || gObjectStringTable.object_subtype[i] == -1)) {
            string = gObjectStringTable.string[i];
            break;
        }
    }
    if (string) {
        count = mHStringObjectInfo.count;
        mHStringObjectInfo.object_id[count] = object[1];
        mHStringObjectInfo.string_id[count] = InterfaceAddMarker(gPlayerInfo[0].interface, object, string, -1);
        mHStringObjectInfo.count++;
    }
}

void ObjectTurnOffString(int16_t *object)
{
    extern struct {
        int32_t count;
        int32_t object_id[4];
        int32_t string_id[4];
    } mHStringObjectInfo;
    extern void TextRemoveString(int32_t id);
    int32_t count = mHStringObjectInfo.count;
    uint8_t found;
    int32_t i, j, k;

    if (count > 0) {
        found = 0;
        for (i = 0; i < count; i++) {
            if (mHStringObjectInfo.object_id[i] == object[1]) {
                if (mHStringObjectInfo.string_id[i] != -1)
                    TextRemoveString(mHStringObjectInfo.string_id[i]);
                found = 1;
            }
        }
        if (found) {
            count = --mHStringObjectInfo.count;
            for (j = i, k = i + 1; j < count; j++, k++) {
                mHStringObjectInfo.object_id[j] = mHStringObjectInfo.object_id[k];
                mHStringObjectInfo.string_id[j] = mHStringObjectInfo.string_id[k];
            }
            mHStringObjectInfo.object_id[count] = -1;
            mHStringObjectInfo.string_id[count] = -1;
        }
    }
}

void iObjectExplosionFX(int object, int song, int intensity)
{
    extern char *gPlayerInfo;
    extern void SysPlaySong(int, int, int, int);
    extern int gExploShakeVector[];
    extern void GameCameraShakeStart(int, int, int, int, int *, int, int);
    int camera = *(int *)(*(char **)(gPlayerInfo + 0x20) + 0xe0);
    SysPlaySong(1, song, 0, object);
    GameCameraShakeStart(camera, 0, intensity, 1, gExploShakeVector, 0, 0);
}

/* ObjectHugeExplosion: SYPHON.MAP name (port of SF3's match). Once only (gDeviceDetonated): builds the object's
 * position (y negated; the copy is not passed on in retail), fires explosion FX 17, starts the big fire sound and the
 * fire wave, and kills everyone in range. */
void ObjectHugeExplosion(uint8_t *gobj, int arg)
{
    extern uint8_t gDeviceDetonated;
    extern void iObjectExplosionFX(int, int, int);
    extern void ObjectBigFireSndStart(void);
    extern void ParticleFireWaveDeath(void);
    extern void DamageKillAllPeople(int, int);
    int32_t pos[3];
    int32_t *frame;
    int32_t y;

    if (!gDeviceDetonated) {
        frame = *(int32_t **)(*(uint8_t **)(gobj + 8) + 12);
        pos[0] = frame[5];
        gDeviceDetonated = 1;
        y = frame[6];
        *(volatile int32_t *)&pos[1] = y;
        *(volatile int32_t *)&pos[1] = -y;
        pos[2] = frame[7];
        iObjectExplosionFX(0, 17, 10);
        ObjectBigFireSndStart();
        ParticleFireWaveDeath();
        DamageKillAllPeople(arg, 18);
    }
}

void ObjectExplosion(int object, int size, int damage)
{
    extern void iObjectExplosionFX(int, int, int);
    extern int gExploDir[];
    extern void ParticleExplosion(int, int, int *, int, int);
    extern void DamageExplosion(int, int, int);
    iObjectExplosionFX(object, 16, 5);
    ParticleExplosion(-1, object, gExploDir, size, 0);
    DamageExplosion(damage, object, 0);
}

uint32_t ObjectNightVisionGetState(void)
{
    extern int16_t gNightVisionGobjID;
    int32_t id = gNightVisionGobjID;
    uint32_t state = 0;
    if (id != -1) {
        uint8_t *info = gameObjectsInfo + id * 76;
        state = info[0x24] & 2;
    }
    return state;
}

void ObjectNightVisionSetState(unsigned char on)
{
    extern short gNightVisionGobjID;
    short id = gNightVisionGobjID;
    if (id != -1)
        SysPostMessage(on ? 16 : 17, 5, id, id, 0, 0, 0, 0);
}

void ObjectSavePosition(uint8_t *obj, uint8_t *save)
{
    struct { short x, y, z; } pos;
    int v[3];
    if ((obj[0] & 8) && *(short *)(*(uint8_t **)(obj + 24) + 8) > 0) {
        int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
        v[0] = m[5];
        v[1] = m[6];
        v[2] = m[7];
        v[1] = -v[1];
        pos.x = v[0];
        pos.y = v[1];
        pos.z = v[2];
    } else {
        pos.x = obj[0];
        pos.y = -32768;
        pos.z = obj[1];
    }
    **(int **)(save + 12) = (unsigned short)pos.x | ((unsigned short)pos.y << 16);
    **(short **)(save + 16) = pos.z;
}

/* Retain the retail stack accesses and full-width first coordinate. */
int32_t iObjectRestorePosition(uint32_t unused, const uint8_t *saved,
                                int32_t *output)
{
    int16_t position[3];
    register uint32_t first __asm__("$3") =
        *(const uint16_t *)(uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c);
    position[0] = first;
    __asm__ volatile ("" : : "r" (first), "m" (position[0]) : "memory");
    position[1] = *(const int16_t *)((uintptr_t)
        *(const volatile SfAddress *)(saved + 0x0c) + 2);
    __asm__ volatile ("" : : "r" (first), "m" (position[1]) : "memory");
    position[2] = *(const int16_t *)(uintptr_t)
        *(const SfAddress *)(saved + 0x10);
    output[0] = (int16_t)first;
    __asm__ volatile ("" : : : "memory");
    output[1] = position[1];
    output[2] = position[2];
    return position[1] != -32768;
}

int ObjectRestorePositionNPathInfo(uint8_t *obj, const uint8_t *saved)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct { uint8_t low : 3; uint8_t restored : 1; uint8_t high : 4; } ObjFlags;
    extern void EGSFrameUpdateHierarchy(uint8_t *frame);
    extern int32_t PathGetNumPoints(uint8_t *obj);
    extern void PathGetPoint(uint8_t *obj, int32_t index, Vec *point);
    Vec pos;
    Vec a;
    Vec b;
    Vec d;
    uint8_t *frame;
    int32_t i;
    int32_t n;

    if ((uint8_t)iObjectRestorePosition((uint32_t)obj, saved, &pos.x)) {
        ((ObjFlags *)obj)->restored = 1;
        frame = *(uint8_t **)(*(uint8_t **)(obj + 8) + 12);
        EGSFrameSetPosition((SfFrame *)frame, 0, (uint32_t *)&pos);
        if (*(int32_t *)(frame + 32) != 0)
            EGSFrameUpdateHierarchy(frame);
        *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = 0;
        *(int32_t *)(*(uint8_t **)(obj + 12) + 300) = 0;
        n = PathGetNumPoints(obj);
        PathGetPoint(obj, 0, &a);
        for (i = 1; i < n; i++) {
            PathGetPoint(obj, i, &b);
            d.x = b.x - a.x;
            d.y = b.y - a.y;
            d.z = b.z - a.z;
            GTEMath_VectorNormal((uint32_t *)&d, (uint32_t *)&d);
            if ((pos.x - a.x) * d.x + (pos.z - a.z) * d.z >= 0) {
                *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = i;
                break;
            }
            a = b;
        }
        if (i >= n)
            *(int32_t *)(*(uint8_t **)(obj + 12) + 292) = n - 1;
        return 1;
    }
    obj[0] = pos.x;
    obj[1] = pos.z;
    ((ObjFlags *)obj)->restored = 0;
    return 0;
}

void ObjectMultiStateSetModel(struct SfMultiStateObject {
                                  int16_t unknown_00;
                                  int16_t id;
                                  uint32_t flags_04;
                                  uint8_t *anim;
                                  uint8_t unknown_0c[27];
                                  uint8_t flags_27;
                              } *object, int32_t state)
{
    extern void EGSAnimHideDetailDef(uint8_t *anim);
    extern void EGSAnimShowDetailDef(uint8_t *anim);

    switch (state) {
    case 0:
        EGSAnimHideDetailDef(object->anim);
        break;
    case 1:
        if (object->anim[10] & 8)
            EGSAnimShowDetailDef(object->anim);
        break;
    case 2: {
        int32_t source = *(int32_t *)(gameObjectsInfo + object->id * 76 + 48);
        if (source != -1) {
            *(uint32_t *)(object->anim + 16) = *(uint32_t *)(*(uint8_t **)((uint8_t *)gGobjArray[source] + 8) + 16);
            EGSAnimHideDetailDef(object->anim);
            object->anim[10] &= ~8;
        }
        break;
    }
    case 3:
        object->flags_04 = (object->flags_04 & ~0xf00) | 0x300;
        object->flags_27 |= 2;
        break;
    }
    object->flags_04 = (object->flags_04 & ~0xf00) | ((state << 8) & 0xf00);
}

/* ObjectBeamSetFlashlightParams: SYPHON.MAP name. Sets the beam light's display-flashlight parameters for the lit
 * (220, 13) or unlit (200, 14) state. */
void ObjectBeamSetFlashlightParams(uint8_t *gobj, int on)
{
    if (on == 1) {
        EGSDisplayFlashlightParams(**(uint32_t ***)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36), 220, 13, 3);
    } else {
        EGSDisplayFlashlightParams(**(uint32_t ***)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36), 200, 14, 3);
    }
}

/* Bulk sweep round 32: MAIN routines ported from the SF3 decomp with SF2 symbols and structure offsets.
 * Each is compiled with gcc-2.7.2-psx and checked against its retail address and SHA-256; the manifest
 * records any assembler flags. */

/* ObjectBeamLightConsider: Places a beam light 0x1C0 units along the facing of its light carrier, averaging the two
 * linked objects' positions when both are alive, and attaches it to the holder's frame. */
void ObjectBeamLightConsider(void *gobj_arg)
{
    typedef struct SfBlVec { int32_t x, y, z; } SfBlVec;
    typedef struct SfBlFrame { uint8_t pad_0[4]; int16_t sx; uint8_t pad_6[4]; int16_t sy; uint8_t pad_c[4]; int16_t sz; uint8_t pad_12[2]; int32_t x, y, z; } SfBlFrame;
    typedef struct SfBlNode { uint8_t pad_0[12]; SfBlFrame *frame; uint8_t pad_10[16]; void *parent; } SfBlNode;
    typedef struct SfBlHealth { uint8_t pad_0[8]; int16_t health; } SfBlHealth;
    typedef struct SfBlGobj { uint8_t flags; uint8_t pad_1; int16_t id; uint8_t pad_4[4]; SfBlNode *node; uint8_t pad_c[12]; SfBlHealth *healthInfo; } SfBlGobj;
    typedef struct SfBlLight { SfBlGobj *gobj; union { int16_t idx; int32_t flags; } u; } SfBlLight;
    typedef struct SfBlInfo { uint8_t pad_0[36]; SfBlLight *light; uint8_t pad_28[8]; int32_t lightGobj; uint8_t pad_34[20]; int16_t target; uint8_t pad_4a[2]; } SfBlInfo;
    extern SfBlInfo *sfBlInfo __asm__("gameObjectsInfo");
    extern SfBlGobj **sfBlGobjs __asm__("gGobjArray");
    extern int32_t gExploDir[];
    extern void ObjectBeamSetFlashlightParams(SfBlGobj *gobj, int32_t mode);
    extern void EGSFrameRemoveNode(SfBlNode *node);
    extern void sfBlSetPosition(SfBlNode *node, int32_t a, SfBlVec *pos) __asm__("EGSFrameSetPosition");
    extern void EGSFrameSetOrientation(SfBlNode *node, int32_t a, int32_t *rot, int32_t b);
    extern void EGSFrameAddNode(SfBlNode *node, SfBlFrame *parent);
    SfBlGobj *gobj = gobj_arg;

    SfBlLight *light = sfBlInfo[gobj->id].light;
    int16_t idx = light->u.idx;
    int32_t target = sfBlInfo[gobj->id].target;
    uint8_t single;
    SfBlGobj *holder;
    SfBlGobj *other = 0;
    SfBlFrame *f;
    SfBlVec pos;
    SfBlVec at;
    SfBlVec dir;
    SfBlVec step;

    single = 1;
    if (idx != -1)
        holder = sfBlGobjs[idx];
    else
        holder = 0;
    if (target != -1) {
        other = sfBlGobjs[target];
        if (gobj->healthInfo->health > 0) {
            if (other->healthInfo->health > 0)
                single = 0;
        } else if (other->healthInfo->health > 0) {
            gobj = other;
        } else {
            if (holder != 0) {
                holder->flags &= ~2;
                sfBlInfo[holder->id].lightGobj = 0;
            }
            return;
        }
    } else if (gobj->healthInfo->health <= 0) {
        if (holder != 0) {
            holder->flags &= ~2;
            sfBlInfo[holder->id].lightGobj = 0;
        }
        return;
    }
    f = gobj->node->frame;
    pos.x = f->x;
    pos.y = f->y;
    pos.z = f->z;
    pos.y = -pos.y;
    if (single) {
        ObjectBeamSetFlashlightParams(gobj, 1);
    } else {
        ObjectBeamSetFlashlightParams(gobj, 2);
        {
            SfBlFrame *f2 = other->node->frame;
            SfBlVec p2;
            SfBlVec sum;

            p2.x = f2->x;
            p2.y = f2->y;
            p2.z = f2->z;
            p2.y = -p2.y;
            sum.x = pos.x + p2.x;
            sum.y = pos.y + p2.y;
            sum.z = pos.z + p2.z;
            pos.x = sum.x / 2;
            pos.y = sum.y / 2;
            pos.z = sum.z / 2;
        }
    }
    f = sfBlGobjs[sfBlInfo[gobj->id].lightGobj]->node->frame;
    dir.x = f->sx;
    dir.y = f->sy;
    dir.z = f->sz;
    dir.y = -dir.y;
    step.x = EGSMathFIXMul(dir.x, 0x1C0);
    step.y = EGSMathFIXMul(dir.y, 0x1C0);
    step.z = EGSMathFIXMul(dir.z, 0x1C0);
    at.x = pos.x + step.x;
    at.y = pos.y + step.y;
    at.z = pos.z + step.z;
    if (light->gobj->node->parent)
        EGSFrameRemoveNode(light->gobj->node);
    sfBlSetPosition(light->gobj->node, 0, &at);
    EGSFrameSetOrientation(light->gobj->node, 0, gExploDir, 0);
    light->u.flags |= 0x10000;
    if (holder != 0) {
        sfBlInfo[holder->id].lightGobj = (int32_t)light->gobj;
        EGSFrameAddNode(light->gobj->node, holder->node->frame);
    }
}

/* ObjectBeamLightShow: SYPHON.MAP name (port of SF3 main-a; SF2 retail 364 B vs prototype 452 B). Turns a beam light on
 * unless it is already lit (beam params +4 bit 16) or its switch object (info +72) is an active object with health
 * left: re-evaluates it (ObjectBeamLightConsider) and, when that lit it, enables the display flashlight and shows the
 * light in the source object's sectors. */
void ObjectBeamLightShow(uint8_t *gobj)
{
    extern void ObjectBeamLightConsider(uint8_t *gobj);
    extern void EGSDisplayFlashlightOn(int32_t light);
    extern void ObjectFlashlightSectorsShow(uint8_t *gobj, int32_t light);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = (uint8_t *)gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = 0;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = (uint8_t *)gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = 0;
    if (beam != 0 && !(*(uint32_t *)(beam + 4) & 0x10000)
        && (other == 0 || !(other[0] & 0x40) || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0)) {
        ObjectBeamLightConsider(gobj);
        if (*(uint32_t *)(beam + 4) & 0x10000) {
            EGSDisplayFlashlightOn(*(int32_t *)beam);
            if (source != 0)
                ObjectFlashlightSectorsShow(source, *(int32_t *)beam);
        }
    }
}

/* ObjectBeamLightHide: SYPHON.MAP name (port of SF3 main-a). Turns a lit beam light (beam params +4 bit 16) off when
 * the beam object is dead or its switch object (info +72) is not an active object with health left: hides it in the
 * source object's sectors, disables the display flashlight and clears the lit bit. When the beam object is dead but
 * the switch object is alive, the light is handed to the switch object (ObjectBeamLightShow). */
void ObjectBeamLightHide(uint8_t *gobj)
{
    extern void ObjectBeamLightShow(uint8_t *gobj);
    extern void EGSDisplayFlashlightOff(int32_t light);
    /* Retail passes the source object as a second argument (a1); the matched definition only reads the first. */
    extern void ObjectFlashlightSectorsHide(int32_t light, uint8_t *gobj);
    uint8_t *beam = *(uint8_t **)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 36);
    uint8_t *source;
    uint8_t *other;

    if (*(int16_t *)(beam + 4) != -1)
        source = (uint8_t *)gGobjArray[*(int16_t *)(beam + 4)];
    else
        source = 0;
    if (*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72) != -1)
        other = (uint8_t *)gGobjArray[*(int16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 76 + 72)];
    else
        other = 0;
    if (beam != 0 && (*(uint32_t *)(beam + 4) & 0x10000)) {
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 || other == 0 || !(other[0] & 0x40)
            || *(int16_t *)(*(uint8_t **)(other + 24) + 8) <= 0) {
            if (source != 0)
                ObjectFlashlightSectorsHide(*(int32_t *)beam, source);
            EGSDisplayFlashlightOff(*(int32_t *)beam);
            *(uint32_t *)(beam + 4) &= ~0x10000;
        }
        if (*(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0 && other != 0 && (other[0] & 0x40)
            && *(int16_t *)(*(uint8_t **)(other + 24) + 8) > 0)
            ObjectBeamLightShow(other);
    }
}

int ObjectBeamSourceCanHaveLensFlare(int id)
{
    int type = gameObjectsInfo[id * 76 + 0x2a];
    int result = 0;
    if (type == 65 || type == 58 || type == 59 || type == 36)
        result = 1;
    return result;
}

SfAddress ObjectBeamGetLensFlareSourceObject(int16_t *beam)
{
    extern SfAddress *gGobjArrayFar[] __asm__("gGobjArray");
    extern uint8_t *gameObjectsInfoFar[] __asm__("gameObjectsInfo");
    extern uint8_t ObjectBeamSourceCanHaveLensFlare(int32_t source);
    int32_t source = *(int32_t *)((uint32_t)(beam[1] * 76) + (uint32_t)gameObjectsInfoFar[0] + 0x30);
    if (source == -1)
        return 0;
    if (!ObjectBeamSourceCanHaveLensFlare(source))
        return 0;
    return gGobjArrayFar[0][source];
}

/* ObjectBeamRemoveLensFlare: SYPHON.MAP name (port of SF3's match). Turns off the lens flare of the beam's source
 * object (MultiPlayerLensFlare with all-zero parameters on its frame). */
void ObjectBeamRemoveLensFlare(uint8_t *gobj)
{
    extern uint8_t *ObjectBeamGetLensFlareSourceObject(uint8_t *gobj);
    extern void MultiPlayerLensFlare(void *frame, int a, int b, int c, int d);
    uint8_t *source = ObjectBeamGetLensFlareSourceObject(gobj);

    if (source != 0) {
        void *frame = *(void **)(*(uint8_t **)(source + 8) + 12);
        MultiPlayerLensFlare(frame, 0, 0, 0, 0);
    }
}

/* ObjectBeamCheckAndDestroy: SYPHON.MAP name (port of SF3's match). If the object's linked object is a beam (kind 9),
 * kills it (health -1, hidden flag), removes its display anim and, when it is lit, hides its light and lens flare. */
void ObjectBeamCheckAndDestroy(uint8_t *gobj)
{
    typedef struct { uint8_t pad42[42]; uint8_t kind; uint8_t pad43[29]; int16_t link; int16_t pad74; } BeamObjectInfo;
    extern void ObjectBeamLightHide(uint8_t *gobj);
    extern void ObjectBeamRemoveLensFlare(uint8_t *gobj);
    extern void EGSDisplayDeleteAnim(void *camera, void *anim);
    extern uint8_t gCameraArray[];
    extern BeamObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern uint8_t **gGobjArray_l __asm__("gGobjArray");
    int link = gameObjectsInfo_l[*(int16_t *)(gobj + 2)].link;
    uint8_t *beam;

    if (link == -1)
        return;
    if (gameObjectsInfo_l[link].kind != 9)
        return;
    beam = gGobjArray_l[link];
    *(int16_t *)(*(uint8_t **)(beam + 24) + 8) = -1;
    beam[39] |= 2;
    EGSDisplayDeleteAnim(gCameraArray, *(void **)(beam + 8));
    if (beam[0] & 0x40) {
        if (beam[0] & 2)
            ObjectBeamLightHide(beam);
        ObjectBeamRemoveLensFlare(beam);
    }
}

uint32_t iElectronicStopShockSnd(uint32_t channel)
{
    extern uint32_t SysStopSong(uint32_t song, uint32_t channel);
    return SysStopSong(1u, channel);
}

void ObjectElectricStartShockedSnd(int object)
{
    extern int SysPlaySong(int, int, int, int);
    extern void iElectronicStopShockSnd();
    extern void SysExeTickQueueTimer(void *, int, int);
    short song = SysPlaySong(1, 44, object, 0);
    SysExeTickQueueTimer(iElectronicStopShockSnd, 10, song);
}

void ObjectElectronicDestruction(uint8_t *obj, int32_t unusedSource)
{
    struct vec4 { int x, y, z, w; };
    extern struct vec4 gExploDir;
    extern void ParticleSmoke(int, struct vec4 *, struct vec4 *, int, int);
    extern void SysPlaySong(int, int, uint8_t *, int);
    extern void ObjectElectricStartShockedSnd(uint8_t *);
    extern void EGSAnimShowDetailDef(uint8_t *);
    struct vec4 v;
    struct vec4 *p = &v;
    int *m = *(int **)(*(uint8_t **)(obj + 8) + 12);
    (void)unusedSource;
    v.x = m[5];
    v.y = m[6];
    v.z = m[7];
    v.y = -v.y;
    if (obj[38] != 11) {
        if (obj[38] != 4)
            ParticleSmoke(-1, p, &gExploDir, 1433, 0);
        else
            SysPlaySong(0, 18, obj, 0);
    }
    ObjectElectricStartShockedSnd(obj);
    if ((*(uint8_t **)(obj + 8))[10] & 8)
        EGSAnimShowDetailDef(*(uint8_t **)(obj + 8));
    else if (obj[38] != 4)
        *(short *)(*(uint8_t **)(obj + 24) + 8) = *(short *)(*(uint8_t **)(obj + 24) + 6);
}

void ObjectSmallFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mSmallFireSndData, 2, 29, object);
}

void ObjectSmallFireSndStop(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern char mMedFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    extern void ObjectSoundBlockLoopStop(char *, int);
    extern void iObjectSoundBlockLoopStopAll(char *);
    extern void SysPlaySong(int, int, int, int);
    extern void SysStopSong(int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mSmallFireSndData, object);
}

void ObjectMedFireSndStart(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mMedFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStart(mMedFireSndData, 0, 37, object);
}

void ObjectMedFireSndStop(int object)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern char mMedFireSndData[];
    extern void ObjectSoundBlockLoopStart(char *, int, int, int);
    extern void ObjectSoundBlockLoopStop(char *, int);
    extern void iObjectSoundBlockLoopStopAll(char *);
    extern void SysPlaySong(int, int, int, int);
    extern void SysStopSong(int, int);
    if (!gUsingSndBigFire)
        ObjectSoundBlockLoopStop(mMedFireSndData, object);
}

void ObjectBigFireSndStart(void)
{
    extern unsigned char gUsingSndBigFire;
    extern char mSmallFireSndData[];
    extern char mMedFireSndData[];
    extern void iObjectSoundBlockLoopStopAll(char *);
    extern void SysPlaySong(int, int, int, int);
    if (!gUsingSndBigFire) {
        iObjectSoundBlockLoopStopAll(mSmallFireSndData);
        iObjectSoundBlockLoopStopAll(mMedFireSndData);
        gUsingSndBigFire = 1;
        SysPlaySong(0, 41, 0, 0);
    }
}

void ObjectBigFireSndStop(void)
{
    extern unsigned char gUsingSndBigFire;
    extern void SysStopSong(int, int);
    if (gUsingSndBigFire) {
        gUsingSndBigFire = 0;
        SysStopSong(0, 41);
    }
}

void ObjectGlassForceShatter(int object, unsigned char *glass, int c, int d, int e)
{
    extern void iDamageShowParticle(int, unsigned char *, int, int, int);
    short *pane;
    glass[1] &= 0x7f;
    pane = *(short **)(glass + 0x18);
    pane[4] = pane[3];
    iDamageShowParticle(object, glass, c, d, e);
    (*(short **)(glass + 0x18))[4] = -1;
    glass[1] |= 0x80;
}

#include <stdint.h>

/* Object lighting state shared with SF1/SF3. The SF2 retail player
 * record uses its render pointer at +0xE0. Local structures describe
 * the accessed fields, without claiming complete original layouts. */
void ObjectSetLightState(uint8_t *gobj, int32_t on)
{
typedef struct {
    uint8_t pad00[42];
    uint8_t type;
    uint8_t pad2B[5];
    int32_t lightReference;
    uint8_t pad34[24];
} LightObjectInfo;
extern LightObjectInfo *sf2_light_object_info __asm__("gameObjectsInfo");
extern int32_t gTerrSectorCount;
extern uint8_t *gTerrSector;
extern uint8_t gMultiPlayerFlag;
extern uint8_t *gPlayerInfo[];
extern uint8_t **sf2_gobj_array __asm__("gGobjArray");
extern void EGSAnimHideDetailDef(uint8_t *anim);
extern void EGSAnimShowDetailDef(uint8_t *anim);
extern int32_t TerrainSectorIsCached(int32_t sector);
extern int32_t EGSDisplayFindSectorWithLight(uint8_t *model, int32_t ref);
extern void EGSDisplaySectorLight(int32_t sector, int32_t ref, uint8_t on);
extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t ref);


    int32_t ref;
    int32_t type = -1;
    uint8_t changed = 0;
    uint8_t *model;
    uint8_t *node;
    uint8_t *other;
    uint16_t flags;
    uint8_t kind;
    int16_t otherType;
    int32_t objectKind;
    int32_t subtype;
    int32_t i;

    ref = sf2_light_object_info[*(int16_t *)(gobj + 2)].lightReference;
    if (on && (gobj[0] & 2))
        return;
    if (!on && !(gobj[0] & 2))
        return;
    if (on) {
        gobj[0] |= 0x12;
        *(uint32_t *)(*(uint8_t **)(gobj + 8) + 24) = 0;
        (*(uint8_t **)(gobj + 8))[9] = 23;
        if ((*(uint8_t **)(gobj + 8))[10] & 8)
            EGSAnimHideDetailDef(*(uint8_t **)(gobj + 8));
    } else {
        gobj[0] &= ~0x12;
        (*(uint8_t **)(gobj + 8))[9] = 64;
        if ((*(uint8_t **)(gobj + 8))[10] & 8)
            EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
    for (i = 0; i < gTerrSectorCount; i++) {
        if (TerrainSectorIsCached(i)) {
            model = *(uint8_t **)(gTerrSector + i * 64);
            if (EGSDisplayFindSectorWithLight(model, ref) == 0) {
                type = sf2_light_object_info[*(int16_t *)(gobj + 2)].type;
                if (type != 52 && type != 54 && type != 53)
                    EGSDisplaySectorLight(*(int32_t *)(*(uint8_t **)(model + 16) + 32), ref, on);
                else
                    EGSDisplayKillAnimatedLight(*(int32_t *)(*(uint8_t **)(model + 16) + 32), ref);
                changed = 1;
            }
        }
    }
    if (changed && type != 128 && !gMultiPlayerFlag) {
        node = *(uint8_t **)(**(uint8_t ***)(*(uint8_t **)(gPlayerInfo[0] + 0x20) + 0xE0) + 0x8C);
        while (node) {
            flags = *(uint16_t *)(*(uint8_t **)node + 0x14);
            if (flags & 0x2000) {
                other = sf2_gobj_array[flags & 0x3FF];
                kind = other[0x26];
                objectKind = kind;
                otherType = sf2_light_object_info[*(int16_t *)(other + 2)].type;
                subtype = otherType;
                if (objectKind != 14 && objectKind != 4 && objectKind != 11 && subtype != 10 && subtype != 71 && kind != 1 && kind != 2) {
                    *(uint32_t *)(*(uint8_t **)(other + 8) + 24) = 0;
                    (*(uint8_t **)(other + 8))[9] = 16;
                    (*(uint8_t **)(other + 8))[9] = 64;
                }
            }
            node = *(uint8_t **)(node + 8);
        }
    }
}

/* ObjectSetSectorLighting: for the light sector of a terrain sector with a light array, re-applies the light of every state-4 object in gGobjArray: objects with flag bits 0x12 are skipped unless +0x27 bit 1 is set, plain bit-1 objects get bit 1 cleared, and each object's light reference (gameObjectsInfo +0x30, skipped when -1) is re-lit with EGSDisplaySectorLight or, for animated light types 52..54, killed with EGSDisplayKillAnimatedLight; returns 9. Port of SF3 claude/sf3-match-main 5627b44 (object_set_sector_lighting.c, SF1 round-4 form) unchanged except the gLevelGameObjCount declaration */
int32_t ObjectSetSectorLighting(int32_t sector)
{
    typedef struct SfSlDisplay {
        uint8_t pad00[32];
        int32_t lightSector;
    } SfSlDisplay;
    typedef struct SfSlModel {
        uint8_t pad00[16];
        SfSlDisplay *display;
    } SfSlModel;
    typedef struct SfSlSector {
        SfSlModel *model;
        uint8_t pad04[60];
    } SfSlSector;
    typedef struct SfSlObj {
        union {
            uint32_t word;
            struct {
                uint8_t flags0;
                uint8_t pad01;
                int16_t id;
            } s;
        } h;
        uint8_t pad04[34];
        uint8_t state;
        uint8_t flags27;
    } SfSlObj;
    typedef struct SfSlInfo {
        uint8_t pad00[42];
        uint8_t type;
        uint8_t pad2B[5];
        int32_t refId;
        uint8_t pad34[24];
    } SfSlInfo;
    extern int32_t gTerrSectorCount;
    extern uint8_t *gTerrSector;
    extern int32_t gLevelGameObjCount;
    extern int32_t EGSDisplayGetSectorLightArray(int32_t sector);
    extern void EGSDisplaySectorLight(int32_t sector, int32_t light, int32_t on);
    extern void EGSDisplayKillAnimatedLight(int32_t sector, int32_t light);
    extern SfSlInfo *sfSlInfos __asm__("gameObjectsInfo");
    extern SfSlObj **sfSlGobjs __asm__("gGobjArray");
    SfSlSector *ts;
    int32_t lightSector;
    int32_t i;
    SfSlObj *gobj;
    uint32_t flags;
    int32_t type;
    int16_t ref;

    if (sector < gTerrSectorCount && sector >= 0) {
        ts = &((SfSlSector *)gTerrSector)[sector];
    } else {
        ts = 0;
    }
    lightSector = ts->model->display->lightSector;
    if (EGSDisplayGetSectorLightArray(lightSector)) {
        for (i = 0; i < gLevelGameObjCount; i++) {
            gobj = sfSlGobjs[i];
            if (gobj != 0 && gobj->state == 4) {
                flags = gobj->h.word & 0x12;
                if (flags == 0x12 && !(gobj->flags27 & 2)) {
                    continue;
                }
                if (flags == 2) {
                    gobj->h.s.flags0 &= ~2;
                }
                ref = sfSlInfos[gobj->h.s.id].refId;
                if (ref != -1) {
                    type = sfSlInfos[i].type;
                    if (type != 52 && type != 54 && type != 53) {
                        EGSDisplaySectorLight(lightSector, ref, 0);
                    } else {
                        EGSDisplayKillAnimatedLight(lightSector, ref);
                    }
                }
            }
        }
    }
    return 9;
}

/* ObjectBlinkingLightUpdateForShow: SYPHON.MAP name (port of SF3 main-a's match). A blinking light whose object is flagged
 * (+0 bit 0x20) or whose model counter ran out is destroyed (DamageDestroyImmediately, credited to player 1) unless
 * persistent (bit 0x01); otherwise it is switched on again with ObjectSetLightState and marked shown (bit 0x40). */
void ObjectBlinkingLightUpdateForShow(uint8_t *obj)
{
    extern uint8_t *gPlayerInfo_p[] __asm__("gPlayerInfo");
    extern void ObjectSetLightState(uint8_t *obj, int state);
    extern void DamageDestroyImmediately(int16_t by, int16_t id);
    if ((!(obj[0] & 0x20) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0) || (obj[0] & 1)) {
        obj[39] &= ~2;
        ObjectSetLightState(obj, 1);
        obj[0] |= 0x40;
    } else {
        DamageDestroyImmediately(*(int16_t *)(gPlayerInfo_p[0] + 2), *(int16_t *)(obj + 2));
    }
}

void ObjectBeaconUpdate(uint8_t *obj, unsigned char on)
{
    extern int ObjectMatchToRefID2ByCatID(int, int, int *);
    extern void ObjectBlinkingLightUpdateForShow(uint8_t *);
    int id;
    uint8_t *gobj;
    if (!(unsigned char)ObjectMatchToRefID2ByCatID(*(short *)(obj + 2), 4, &id))
        return;
    gobj = (uint8_t *)gGobjArray[id];
    if (on) {
        if (gobj[0] & 0x80)
            goto send;
        goto skip;
    } else {
        if (gobj[0] & 0x80)
            goto skip;
    }
send:
    SysPostMessage(18, 5, *(short *)(gobj + 2), *(short *)(gobj + 2), 0, 0, 0, 0);
skip:
    if ((obj[0] & 0x40) || **(int **)(obj + 8))
        ObjectBlinkingLightUpdateForShow(gobj);
}

uint32_t ObjectHelicopterPartsCheck(uint32_t unused, int32_t part)
{
    (void)unused;
    return part == 46 || part == 25;
}

int ObjectVehiclePartsCheck(unsigned char *object, int event)
{
    int result = 0;
    int type = object[0x26];
    if (type == 14 || type == 4)
        result = 1;
    else if ((unsigned int)(event - 32) < 2 && *(short *)(gameObjectsInfo + *(short *)(object + 2) * 76 + 0x4a) == 0)
        result = 1;
    return result;
}

void ObjectVehicleAnimDisplayState(char *object, int show)
{
    extern int ObjectVehiclePartsCheck();
    extern void ObjectForceAnimDisplayState();
    extern void ObjectHierarchialPartsProcessing(char *, int, void *, void *);
    ObjectHierarchialPartsProcessing(object, show, ObjectVehiclePartsCheck, ObjectForceAnimDisplayState);
    if (show)
        *(*(unsigned char **)(object + 8) + 8) &= ~8;
    else
        *(*(unsigned char **)(object + 8) + 8) |= 8;
}

/* ObjectOrientHuman: SYPHON.MAP name (port of SF3's match). Teleports the human to the orientation of object 'id'. */
void ObjectOrientHuman(void *gobj, int16_t id)
{
    typedef struct { int32_t vx, vy, vz, pad; } SVECTOR_;
    extern void ObjectIDGetOrientation(int id, SVECTOR_ *rot);
    extern void MovementGobjTeleport();
    extern void movementExecuteResetFunction_ByDirection(void (*fn)(), void *gobj, int a, SVECTOR_ *rot, int b);
    SVECTOR_ rot;
    ObjectIDGetOrientation(id, &rot);
    movementExecuteResetFunction_ByDirection(MovementGobjTeleport, gobj, 0, &rot, 0);
}

/* ObjectTeleportPlayer: teleports a gobj to an object's position/orientation (initial ones for multiplayer sector 666); for negative sectors keeps the gobj height, mirrors position and direction through a linked door (category 8) when the gobj is on the other side, and uses the player camera sector; for sectors >= 0 raises the target by the gobj pivot height. Ends with TerrainZoomAndOrient or (sector < -1) TerrainZoom. Fresh SF2 body following the SF3 claude/sf3-match-main ObjectTeleportPlayer (b172e1a) without SF3's saved-point block and level-19 height rule */
void ObjectTeleportPlayer(uint8_t *gobj, int32_t id, int32_t sector, uint8_t flag)
{
    typedef struct { int32_t x, y, z, pad; } SfTeleportVector;
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfTeleportMatrix;
    extern uint8_t **gPlayerCameraF8;
    extern void objIDGetInitOrientation(int16_t id, SfTeleportVector *dir);
    extern void objIDGetInitPosition(int16_t id, SfTeleportVector *pos);
    extern void ObjectIDGetOrientation(int16_t id, SfTeleportVector *dir);
    extern void ObjectIDGetPosition(int16_t id, SfTeleportVector *pos);
    extern uint8_t *ObjectMatchToRefIDByCatID(int16_t ref, int16_t category);
    extern void TerrainZoomAndOrient(uint8_t *gobj, SfTeleportVector *pos, SfTeleportVector *dir, int32_t sector, uint8_t flag);
    extern void TerrainZoom(uint8_t *gobj, SfTeleportVector *pos, int32_t sector, uint8_t flag);
    SfTeleportVector dir;
    SfTeleportVector door_dir;
    SfTeleportVector pos;
    SfTeleportVector door_pos;
    SfTeleportVector local;
    SfTeleportVector player;
    SfTeleportMatrix *frame;
    uint8_t *door;
    uint8_t orient = 1;

    if (gMultiPlayerFlag && sector == 666) {
        objIDGetInitOrientation(id, &dir);
        objIDGetInitPosition(id, &pos);
    } else {
        ObjectIDGetOrientation(id, &dir);
        ObjectIDGetPosition(id, &pos);
    }
    if (sector < 0) {
        player = **(SfTeleportVector **)(gobj + 0xC);
        pos.y = player.y;
        if (sector < -1) {
            orient = 0;
        } else {
            door = ObjectMatchToRefIDByCatID(id, 8);
            if (door != 0 && id != *(int16_t *)(door + 2)) {
                frame = *(SfTeleportMatrix **)(*(uint8_t **)(door + 8) + 0xC);
                door_dir.x = frame->m[0][2];
                door_dir.y = frame->m[1][2];
                door_dir.z = frame->m[2][2];
                door_dir.y = -door_dir.y;
                door_pos.x = frame->t[0];
                door_pos.y = frame->t[1];
                door_pos.z = frame->t[2];
                door_pos.y = -door_pos.y;
                if (((player.x - door_pos.x) * door_dir.x + (player.z - door_pos.z) * door_dir.z > 0)
                    != ((pos.x - door_pos.x) * door_dir.x + (pos.z - door_pos.z) * door_dir.z > 0)) {
                    EGSFrameTransformPoint((uint32_t *)&pos, 0, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), (uint32_t *)&local);
                    local.z = -local.z;
                    EGSFrameTransformPoint((uint32_t *)&local, *(SfFrame **)(*(uint8_t **)(door + 8) + 0xC), 0, (uint32_t *)&pos);
                    dir.x = -dir.x;
                    dir.y = -dir.y;
                    dir.z = -dir.z;
                }
            }
        }
        sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    } else {
        pos.y += MovementGobjGetPivotPointHeightAboveLowestPoint(gobj);
        if (sector == 666)
            sector = *(int16_t *)(*gPlayerCameraF8 + 0x1A0);
    }
    if (orient)
        TerrainZoomAndOrient(gobj, &pos, &dir, sector, flag);
    else
        TerrainZoom(gobj, &pos, sector, flag);
}

void ObjectDoQuip(int id)
{
    extern void SysSoundQueueXA(int, int);
    extern void StringContactMeiXingMsg(void);
    SysSoundQueueXA(*(short *)(gameObjectsInfo + id * 76 + 0x4a), 0);
    StringContactMeiXingMsg();
}

void ObjectUpdateAmbientObjectSetting(int index, int type)
{
#define OBJECT_INFO(index) ({ int16_t _i = (index); &gameObjectsInfo_l[_i]; })
    typedef struct {
        uint8_t pad0[36];
        uint8_t flags;
        uint8_t pad1[5];
        uint8_t type;
        uint8_t pad2[31];
        short setting;
        uint8_t pad3[0];
    } GameObjectInfo;
    extern GameObjectInfo *gameObjectsInfo_l __asm__("gameObjectsInfo");
    extern int gLevelGameObjCount;
    int i;
    int setting = gameObjectsInfo_l[index].setting;

    for (i = 0; i < gLevelGameObjCount; i++) {
        if (type == gameObjectsInfo_l[i].type) {
            GameObjectInfo *obj = OBJECT_INFO(i);

            if (setting == gameObjectsInfo_l[i].setting) {
                obj->flags |= 0x20;
            } else {
                obj->flags &= ~0x20;
            }
        }
    }
}

/* VIRTUALObjDispatch: VIRTUAL object message dispatcher: teleports the player, switches the camtroller to a fixed position or requests get-behind, and handles the virtual-mission triggers. */
typedef struct { int32_t vx, vy, vz, pad; } VirtPos; typedef struct { uint16_t type; uint16_t pad2; int32_t sender; int32_t id; int32_t data; } VirtMsg; void VIRTUALObjDispatch(VirtMsg *msg)
{
    extern uint8_t *gPlayerInfo;
    extern uint32_t gExeTick;
    extern void func_80043F24(int16_t id, VirtPos *out);
    extern void func_8005633C(uint8_t *joy, int32_t mode, VirtPos *pos, int32_t a, int32_t b);
    extern void func_80055EB8(uint8_t *joy);
    extern void func_80047E3C(uint8_t *gobj, int32_t id, int32_t a, int32_t b);
    extern uint8_t func_8002D6D8(int32_t a);
    extern void func_801621C0(uint8_t *info);
    int16_t sid = msg->id;
    uint8_t *info = gameObjectsInfo + sid * 76;
    uint8_t *obj = info;
    int32_t id = msg->id;
    int32_t cls = gameObjectsInfo[msg->id * 76 + 42];

    if (msg->type == 16) {
        if (cls == 0x5B) {
            if (!(info[36] & 0x20)) {
                int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
                uint8_t *g;

                info[36] |= 0x20;
                g = (uint8_t *)gGobjArray[link];
                if (g != 0 && g[38] == 12) {
                    int32_t ok = *(uint32_t *)(g + 4) >= gExeTick;

                    if (ok) {
                        info[36] &= 0xDF;
                        func_80047E3C((uint8_t *)gGobjArray[msg->sender], id, -1, 0);
                    }
                }
            }
        } else if (cls == 0x1E) {
            int32_t link = *(int32_t *)&gameObjectsInfo[msg->id * 76 + 48];
            uint8_t *joy = (uint8_t *)gGobjArray[msg->data];
            VirtPos pos;

            func_80043F24(sid, &pos);
            func_8005633C(joy, 1, &pos, 0, 1);
            if (link != -1) {
                if (gameObjectsInfo[link * 76 + 42] == 0x5B) {
                    int32_t next = *(int32_t *)&gameObjectsInfo[link * 76 + 48];
                    uint8_t ok = 1;

                    if (next != -1) {
                        uint8_t *g = (uint8_t *)gGobjArray[next];

                        if (g[38] == 12)
                            ok = *(uint32_t *)(g + 4) >= gExeTick;
                    }
                    if (ok)
                        func_80047E3C(joy, link, -1, 0);
                }
            }
        } else if (cls == 0x17) {
            if (!(info[36] & 0x20) && func_8002D6D8(0))
                info[36] |= 0x20;
        }
    } else if (msg->type == 17) {
        if (cls == 0x1E) {
            uint8_t *player = gPlayerInfo;
            VirtPos pos;

            func_80043F24(sid, &pos);
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(player + 32) + 224) + 308) == 6)
                func_80055EB8(player);
            func_8005633C(player, 0, &pos, 0, 1);
        }
    } else if (msg->type == 39) {
        *(int32_t *)msg->data = info[36];
    } else if (msg->type == 40) {
        info[36] = *(int32_t *)msg->data;
    } else if (msg->type == 2) {
        func_801621C0(obj);
    }
}
