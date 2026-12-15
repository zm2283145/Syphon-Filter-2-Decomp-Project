#include "sf/recovered.h"

/* WeaponUpdate: Per-frame weapon pickup update: animates dropped weapons and hands them to nearby players. */
void WeaponUpdate(uint8_t *gobj)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfWuVec;

    extern int32_t mWeaponUsed[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t mWeaponFramePool[];
    extern uint8_t *gTerrSector_b __asm__("gTerrSector");
    extern struct { uint8_t pad[14]; uint8_t ammo; uint8_t rest[21]; } gWeaponInfo[30];
    extern void EGSDisplayAddAnim(uint8_t *display, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *display, uint8_t *anim);
    extern void PickupSetDataIDs_s(uint32_t packed, int16_t *a, int16_t *b) __asm__("PickupSetDataIDs");
    extern void PickupObjectSet(int32_t id, int32_t a, int32_t b, int32_t c, int32_t d, int32_t e);
    extern uint8_t PickupObjectTake(int32_t id, int32_t a);
    uint8_t **disp = *(uint8_t ***)(*(uint8_t **)(gobj + 32) + 224);
    int32_t i;
    SfWuVec pos;
    int32_t dist;
    int16_t id1;
    int16_t id2;
    int32_t ammo;

    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];

        if (mWeaponUsed[i] < 0)
            continue;
        if (**(int32_t **)(gTerrSector_b + mWeaponUsed[i] * 64) != 0) {
            if (*(uint8_t **)(anim + 12) == 0) {
                *(uint8_t **)(anim + 12) = mWeaponFramePool + i * 36;
                EGSDisplayAddAnim(*disp, anim);
            }
            pos = *(SfWuVec *)*(uint8_t **)(gobj + 12);
            pos.vy = -pos.vy;
            EGSGeometry_GetFuzzyDistancePoint2Point(&pos.vx, (int32_t *)(*(uint8_t **)(anim + 12) + 20), &dist);
            if (dist < 192) {
                PickupSetDataIDs_s(anim[22], &id1, &id2);
                if (id2 != 0)
                    ammo = gWeaponInfo[id2].ammo;
                else
                    ammo = 0;
                PickupObjectSet(*(int16_t *)(gobj + 2), -1, id1, id2, ammo, 0);
                if (PickupObjectTake(*(int16_t *)(gobj + 2), 0)) {
                    mWeaponUsed[i] = -1;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
            }
        } else if (*(uint8_t **)(anim + 12) != 0) {
            *(uint8_t **)(anim + 12) = 0;
            EGSDisplayDeleteAnim(*disp, anim);
        }
    }
}

/* Bounded views of observed retail offsets; original structures are unknown. */
uint32_t WeaponNumAvailable(const uint8_t *owner)
{
    const uint32_t *weapons = (const uint32_t *)(uintptr_t)*(const uint32_t *)(owner + 32);
    const uint32_t *masks = weapons + 15;
    uint32_t count = 0;
    uint32_t bits = masks[0];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    bits = masks[1];
    while (bits) {
        bits &= bits - 1;
        ++count;
    }
    return count;
}

void WeaponAdd(uint8_t *player, int weapon, int ammo)
{
#define BIT_ARRAY_SET(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] |= mask_; \
    })

    extern void WeaponAddAmmo(uint8_t *, int, int);
    extern void WeaponSelect(uint8_t *, int, int);
    unsigned char first = WeaponNumAvailable((const uint8_t *)player) == 0;

    BIT_ARRAY_SET(*(uint8_t **)(player + 32) + 60, weapon);
    if (ammo)
        WeaponAddAmmo(player, weapon, ammo);
    if (first)
        WeaponSelect(player, weapon, 0);
}

void WeaponRemove(uint8_t *player, int weapon)
{
#define BIT_ARRAY_CLEAR(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] &= ~mask_; \
    })

    extern int WeaponGetNextID(uint8_t *);
    extern void WeaponSelect(uint8_t *, int, int);
    struct inv { uint32_t bits[2]; uint16_t ammo[32][2]; };
    struct inv *inv = (struct inv *)(*(uint8_t **)(player + 32) + 60);
    uint16_t *ammo = inv->ammo[weapon];

    if (*(int *)(*(uint8_t **)(player + 32) + 204) == weapon)
        WeaponSelect(player, WeaponGetNextID(player), 0);
    ammo[0] = 0;
    ammo[1] = 0;
    BIT_ARRAY_CLEAR(inv, weapon);
}

void WeaponTransferAmmo(uint8_t *gobj, int32_t from, int32_t to)
{
    typedef struct { uint16_t clip, spare; } AmmoPair;
    extern void WeaponAdd(uint8_t *gobj, int32_t weapon, int32_t ammo);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t flag);
    extern void WeaponRemove(uint8_t *gobj, int32_t weapon);
    uint8_t *info = *(uint8_t **)(gobj + 32);
    AmmoPair *a = (AmmoPair *)info + from;

    a += 17;
    WeaponAdd(gobj, to, a->clip + a->spare);
    if (*(int32_t *)(info + 204) == from)
        WeaponSelect(gobj, to, 0);
    WeaponRemove(gobj, from);
}

void WeaponSpecialUse(char *owner, int weapon)
{
    struct ammo { unsigned short clip; unsigned short reserve; };
    extern struct { char pad[12]; unsigned char unlimited; char pad2[23]; } gWeaponInfo[];
    extern void InterfaceWeaponDisplayUpdate(int);
    struct ammo *ammo = (struct ammo *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    if (!gWeaponInfo[weapon].unlimited && ammo->reserve) {
        ammo->reserve--;
        if (weapon == *(int *)(*(char **)(owner + 0x20) + 0xcc))
            InterfaceWeaponDisplayUpdate(*(int *)(*(char **)(owner + 0x20) + 0xd8));
    }
}

int WeaponHasMaxAmmo(char *owner, int weapon)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    extern struct { char pad[12]; unsigned char max; char pad2[2]; unsigned char clips; char pad3[20]; } gWeaponInfo[];
    struct slot *ammo = (struct slot *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    int max = gWeaponInfo[weapon].max;
    if (max != 0) {
        int clips = gWeaponInfo[weapon].clips & 7;
        if (clips)
            return !(ammo->clip + ammo->reserve < max * (clips + 1));
        return !(ammo->clip < max);
    }
    return 0;
}

int32_t WeaponAddAmmo(uint8_t *gobj, int32_t weapon, int32_t amount)
{
    extern struct {
        uint8_t unknown_00[12];
        uint8_t clip_size;
        uint8_t unknown_0d[2];
        uint8_t clips;
        uint8_t unknown_10[20];
    } gWeaponInfo[];
    extern void WeaponReload(uint8_t *gobj, int32_t weapon);
    extern void InterfaceWeaponDisplayUpdate(int32_t display);
    uint8_t *state = *(uint8_t **)(gobj + 32);
    int32_t offset = weapon * 4 + 68;
    uint16_t *ammo = (uint16_t *)(state + offset);
    int32_t clip_size = gWeaponInfo[weapon].clip_size;

    if (clip_size) {
        int32_t clips = gWeaponInfo[weapon].clips & 7;
        if (clips) {
            int32_t reserve = ammo[0];
            int32_t loaded = ammo[1];
            int32_t max;
            if (reserve >= clip_size * (clips + 1))
                return 0;
            reserve += amount;
            max = clip_size * clips;
            if (reserve > max) {
                int32_t excess = reserve - max;
                reserve = max;
                if (excess) {
                    loaded += excess;
                    if (loaded > clip_size) {
                        amount -= loaded - clip_size;
                        loaded = clip_size;
                    }
                    ammo[1] = loaded;
                }
            }
            ammo[0] = reserve;
            if (ammo[1] == 0)
                WeaponReload(gobj, weapon);
        } else {
            int32_t loaded, max;
            ammo[1] += amount;
            loaded = ammo[1];
            max = gWeaponInfo[weapon].clip_size;
            if (loaded > max) {
                amount -= loaded - max;
                ammo[1] = max;
            }
        }
    } else {
        ammo[1] += amount;
    }
    if (weapon == *(int32_t *)(state + 204))
        InterfaceWeaponDisplayUpdate(*(int32_t *)(state + 216));
    return amount;
}

void WeaponSetAmmo(char *owner, int weapon, int amount)
{
    extern void WeaponAddAmmo(char *, int, int);
    struct ammo { short clip; short reserve; };
    struct ammo *ammo = (struct ammo *)(*(char **)(owner + 0x20) + 0x44) + weapon;
    ammo->reserve = 0;
    ammo->clip = 0;
    WeaponAddAmmo(owner, weapon, amount);
}

int WeaponGetAnim(int id)
{
    extern int mWeaponAnimPool[];
    extern int mWeaponUsed[];
    int i;
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == id)
            return mWeaponAnimPool[i];
    }
    return 0;
}

/* SYPHON.MAP WeaponGetTip (anchor delta 0x26D4). Transforms the weapon's tip
 * offset by the holder's Y-flipped matrix. */
int32_t WeaponGetTip(uint8_t *gobj, uint8_t *tip)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *sf_gPlayer2Info;
    extern uint8_t gWeaponInfo[];
    extern uint16_t D_8012F080;
    extern int16_t D_8012F082;
    extern uint16_t D_8012F084;
    extern int16_t D_8012F086;
    extern uint16_t D_8012F088;
    extern int16_t D_8012F08A;
    extern uint16_t D_8012F08C;
    extern int16_t D_8012F08E;
    extern uint16_t D_8012F090;
    extern int32_t D_8012F094;
    extern int32_t D_8012F098;
    extern int32_t D_8012F09C;
    int32_t weapon;
    uint8_t *info;
    uint8_t *matrix;

    if (gobj == gPlayerInfo || gobj == sf_gPlayer2Info) {
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    } else {
        weapon = *(uint16_t *)(*(int16_t *)(gobj + 2) * 0x4C + gameObjectsInfo + 0x24) & 0x3F;
    }
    info = gWeaponInfo + weapon * 36;
    *(int32_t *)(tip + 0) = 0;
    *(int32_t *)(tip + 4) = (int8_t)info[0x1E];
    *(int32_t *)(tip + 8) = (int8_t)info[0x1F];
    matrix = *(uint8_t **)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
    D_8012F080 = *(uint16_t *)(matrix + 0x00);
    D_8012F082 = -(int16_t)*(uint16_t *)(matrix + 0x02);
    D_8012F084 = *(uint16_t *)(matrix + 0x04);
    D_8012F086 = -(int16_t)*(uint16_t *)(matrix + 0x06);
    D_8012F088 = *(uint16_t *)(matrix + 0x08);
    D_8012F08A = -(int16_t)*(uint16_t *)(matrix + 0x0A);
    D_8012F08C = *(uint16_t *)(matrix + 0x0C);
    D_8012F08E = -(int16_t)*(uint16_t *)(matrix + 0x0E);
    D_8012F090 = *(uint16_t *)(matrix + 0x10);
    D_8012F094 = *(int32_t *)(matrix + 0x14);
    D_8012F098 = -*(int32_t *)(matrix + 0x18);
    D_8012F09C = *(int32_t *)(matrix + 0x1C);
    ApplyMatrixLV((uint8_t *)&D_8012F080, (uint32_t *)tip, (uint32_t *)tip);
    *(int32_t *)(tip + 0) += D_8012F094;
    *(int32_t *)(tip + 4) += D_8012F098;
    *(int32_t *)(tip + 8) += D_8012F09C;
    return 1;
}

void WeaponSetPreviousNextIDs(int id, int prev, int next)
{
    extern char mWeaponPrev[];
    extern char mWeaponNext[];
    mWeaponPrev[id] = prev;
    mWeaponNext[id] = next;
}

/* WeaponGetPreviousID: Returns the previous weapon the player owns, wrapping through the weapon order. */
int WeaponGetPreviousID(uint8_t *gobj, int id)
{
    #ifndef SF3_WEAPON_BIT_TEST_H
    #define SF3_WEAPON_BIT_TEST_H
    #define SF3_WEAPON_BIT_TEST(ptr, idx, aligned, unit) ({ \
            uint32_t *bits_ = (uint32_t *)(ptr); \
            int32_t index_ = (idx); \
            int32_t word_; \
            uint32_t mask_; \
            uint32_t tag_ = (uintptr_t)bits_ & 3; \
            if (tag_) { \
                index_ += tag_ << 3; \
                bits_ = (uint32_t *)((uintptr_t)bits_ & (aligned)); \
            } \
            word_ = index_ >> 5; \
            mask_ = (unit) << (index_ & 0x1f); \
            (bits_[word_] & mask_) != 0; \
        })
    #endif
    #define NULL ((void *)0)
    extern uint8_t mWeaponPrev[];

    uint8_t *info = *(uint8_t **)(gobj + 32);
    uint32_t *available = (uint32_t *)(info + 60);
    int start = id;

    if (available != NULL) {
        int current;
        id = mWeaponPrev[id];
        current = *(int32_t *)(info + 204);
        if (id != current) {
            uint32_t *bits = available;
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                if (SF3_WEAPON_BIT_TEST(bits, id, alignMask, lowBit))
                    break;
                if (id == start)
                    break;
                id = mWeaponPrev[id];
            } while (id != stop);
        }
    }
    return id;
}

/* WeaponGetNextID: walks the mWeaponNext successor table from id until an owned weapon bit is set (bit array at info+60, unaligned base folded into the index), the search returns to the start id, or the current weapon (info+204) is reached. Ported from the SF3 decomp (weapon_get_next_id.c) with SF2's 204-byte current-weapon offset */
int WeaponGetNextID(uint8_t *gobj, int id)
{
    extern uint8_t mWeaponNext[];
    uint8_t *info = *(uint8_t **)(gobj + 32);
    int start = id;

    if ((int32_t)WeaponNumAvailable(gobj) > 0) {
        int current;
        id = mWeaponNext[id];
        current = *(int32_t *)(info + 204);
        if (id != current) {
            uint32_t *bits = (uint32_t *)(*(uint8_t **)(gobj + 32) + 60);
            uintptr_t alignMask = ~(uintptr_t)3;
            uint32_t lowBit = 1;
            int stop = current;

            do {
                uint32_t *bits_ = bits;
                int32_t index_ = id;
                uint32_t tag_ = (uintptr_t)bits_ & 3;
                int32_t word_;
                uint32_t mask_;
                if (tag_) {
                    index_ += tag_ << 3;
                    bits_ = (uint32_t *)((uintptr_t)bits_ & alignMask);
                }
                word_ = index_ >> 5;
                mask_ = lowBit << (index_ & 0x1f);
                if ((bits_[word_] & mask_) != 0)
                    break;
                if (id == start)
                    break;
                id = mWeaponNext[id];
            } while (id != stop);
        }
    }
    return id;
}

/* sf_func_80063900: Allocates a weapon animation slot from the 30-entry ring, preferring a free slot, records the owner id and returns the slot's animation. */
uint8_t *sf_func_80063900(int32_t id, int32_t *slot)
{
    extern int32_t D_8011F154;
    extern int32_t mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    int32_t cur = D_8011F154;
    int32_t i = cur + 1;
    int32_t free = -1;

    if (i >= 30)
        i = 0;
    while (i != D_8011F154) {
        if (mWeaponUsed[i] == -1)
            break;
        if (!(mWeaponUsed[i] & 0x80000000) && free < 0)
            free = i;
        i++;
        if (i >= 30)
            i = 0;
    }
    if (i == D_8011F154 && *(int32_t *)(mWeaponAnimPool[i] + 12)) {
        i++;
        if (free >= 0)
            i = free;
    }
    mWeaponUsed[i] = id;
    D_8011F154 = i;
    if (slot)
        *slot = i;
    return mWeaponAnimPool[i];
}

/* SYPHON.MAP WeaponReplace: finds (or allocates) the display anim for the
 * object's held weapon, then either attaches the weapon model to it or
 * releases the slot and the anim when the weapon has no model. */
void WeaponReplace(uint8_t *gobj)
{
    extern uint8_t *gPlayer1Gobj[] __asm__("gPlayerInfo");
    extern uint8_t *gPlayer2Gobj[] __asm__("sf_gPlayer2Info");
    extern uint8_t *gObjectsInfoBase[] __asm__("gameObjectsInfo");
    extern uint8_t gWeaponInfo[];
    extern uint8_t *mWeaponUsed[];
    extern uint8_t *mWeaponAnimPool[];
    extern uint8_t *gUseMsgs[][4];
    extern int32_t D_8011F154;
    extern char weaponNameFormat_8010A75C[];
    extern uint8_t *func_80063900(uint8_t *gobj, int32_t flags);
    extern void EGSDisplayAddAnim(uint8_t *list, uint8_t *anim);
    extern void EGSDisplayDeleteAnim(uint8_t *list, uint8_t *anim);
    char name[80];
    int32_t weapon;
    uint8_t *info;
    int32_t i;
    uint8_t *anim;

    if (gobj == gPlayer1Gobj[0] || gobj == gPlayer2Gobj[0]) {
        weapon = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
    } else {
        weapon = *(uint16_t *)(gObjectsInfoBase[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
    }
    info = gWeaponInfo + weapon * 0x24;
    if (weapon == 0) {
        return;
    }
    for (i = 0; i < 30; i++) {
        if (mWeaponUsed[i] == gobj) {
            break;
        }
    }
    if (i < 30) {
        anim = mWeaponAnimPool[i];
    } else {
        anim = func_80063900(gobj, 0);
        i = D_8011F154;
    }
    if (*(int32_t *)(info + 4) != 0) {
        *(uint8_t **)(anim + 0x18) = 0;
        anim[9] = 0x11;
        *(uint8_t **)(anim + 0x18) = *(uint8_t **)(gobj + 8);
        *(int32_t *)(anim + 0xC) = *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 8) + 0x18) + 0x20);
        *(int32_t *)(anim + 0x10) = *(int32_t *)(info + 4);
        if (gobj == gPlayer1Gobj[0] || gobj == gPlayer2Gobj[0]) {
            *(int16_t *)(anim + 0x16) = *(int32_t *)(*(uint8_t **)(gobj + 0x20) + 0xCC);
        } else {
            *(int16_t *)(anim + 0x16) = *(uint16_t *)(gObjectsInfoBase[0] + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        }
        EGSDisplayAddAnim(gCameraArray, anim);
        return;
    }
    *(int32_t *)(anim + 0xC) = 0;
    mWeaponUsed[i] = (uint8_t *)-1;
    sprintf(name, weaponNameFormat_8010A75C, gUseMsgs[gWeaponInfo[weapon * 0x24 + 0x1C]][0]);
    EGSDisplayDeleteAnim(gCameraArray, anim);
}

/* WeaponSelect: SYPHON.MAP name (port of SF3 main-a's match, SF2 shape). Selects weapon w for the object; 36 / 35 mean
 * previous / next. "Next" (when not quiet and more than one weapon is available) skips weapons that are not available
 * (gWeaponInfo[w] byte +12) or have no ammo. Unless quiet, updates the HUD, reloads and requests CAS action 38; the
 * weapon id is mirrored into the object info (+36 bits 0..5). */
void WeaponSelect(uint8_t *gobj, int w, int quiet)
{
    typedef struct {
        uint8_t pad0[36];
        uint16_t weapon : 6;
        uint16_t rest : 10;
        uint8_t pad38[38];
    } ObjectInfo76;
    typedef struct {
        uint8_t pad0[12];
        uint8_t available;
        uint8_t pad13[23];
    } WeaponInfo36;
    typedef struct {
        uint8_t pad0[8];
        uint16_t ammo[42][2];
    } WeaponInventory;
    extern ObjectInfo76 *gameObjectsInfo_l[] __asm__("gameObjectsInfo");
    extern WeaponInfo36 gWeaponInfo[];
    extern int WeaponGetPreviousID(uint8_t *gobj, int id);
    extern int WeaponGetNextID(uint8_t *gobj, int id);
    extern void InterfaceWeaponChange(int handle);
    extern void WeaponReload(uint8_t *gobj, int w);
    extern void CASRequestAction(int id, int action);
    uint8_t *mi;
    WeaponInventory *inv;

    mi = *(uint8_t **)(gobj + 32);
    inv = (WeaponInventory *)(mi + 60);

    if (w == 36) {
        w = WeaponGetPreviousID(gobj, *(int32_t *)(mi + 204));
    } else if (w == 35) {
        w = WeaponGetNextID(gobj, *(int32_t *)(mi + 204));
        if (!quiet && (int)WeaponNumAvailable(gobj) >= 2) {
            for (;;) {
                if (gWeaponInfo[w].available && (inv->ammo[w][1] != 0 || inv->ammo[w][0] != 0))
                    break;
                w = WeaponGetNextID(gobj, w);
            }
        }
        *(int32_t *)((uint8_t *)inv + 144) = w;
        goto done;
    }
    *(int32_t *)(mi + 204) = w;
done:
    if (!quiet) {
        InterfaceWeaponChange(*(int32_t *)(mi + 216));
        WeaponReload(gobj, w);
        CASRequestAction(*(int16_t *)(gobj + 2), 38);
    }
    gameObjectsInfo_l[0][*(int16_t *)(gobj + 2)].weapon = w;
}

void WeaponDrop(uint8_t *object, int makePickup)
{
    typedef struct {
        int16_t basis[3][3];
        int16_t pad;
        int32_t position[3];
        int32_t state;
    } DropFrame;
    typedef struct {
        uint8_t pad0[9];
        uint8_t type;
        uint8_t flags;
        uint8_t pad1;
        DropFrame *frame;
        uint32_t callback;
        uint8_t pad2[2];
        uint16_t sector;
        uint32_t state;
    } DropAnim;
    typedef struct {
        uint8_t pad0[36];
        uint16_t status;
        uint8_t pad1[4];
        uint8_t type;
        uint8_t pad2[33];
    } DropOwnerInfo;
    extern int32_t mWeaponUsed[];
    extern DropAnim *mWeaponAnimPool[];
    extern DropFrame mWeaponFramePool[];
    extern DropOwnerInfo *volatile dropObjectInfo;
    extern uint8_t *volatile dropPlayer, *volatile dropOtherPlayer;
    extern uint8_t **volatile dropDefaultCamera;
    extern uint8_t gCameraArray[];
    extern const uint8_t dropMultiplayer[];
    extern volatile uint32_t dropCallback;
    extern void EGSDisplayDeleteAnim(uint8_t *, DropAnim *);
    extern void EGSDisplayAddAnim(uint8_t *, DropAnim *);
    extern void MatrixNormal_0(DropFrame *, DropFrame *);
    extern DropAnim *sf_func_80063900(int32_t, int32_t *);
    register uint8_t *owner __asm__("$18") = object;
    int make = makePickup;
    register int32_t sectorOwner __asm__("$20") = -1;
    register int32_t i __asm__("$23") = 0;
    register int32_t *used __asm__("$19") = mWeaponUsed;
    register int32_t animOffset __asm__("$22") = 0;
    register DropFrame *frame __asm__("$17") = mWeaponFramePool;
    register int32_t frameOffset __asm__("$21") = 0;
    register DropAnim *anim __asm__("$16");
    int32_t slot;

#define WORD_AT(ptr, offset) (*(uint32_t *)((uint8_t *)(ptr) + (offset)))
#define HALF_AT(ptr, offset) (*(int16_t *)((uint8_t *)(ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((uint8_t *)(ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
    BIND(owner);
    BIND(make);
    BIND(sectorOwner);
    BIND(i);
    BIND(used);
    BIND(animOffset);
    BIND(frame);
    BIND(frameOffset);
    do {
        if ((uint8_t *)*used == owner) {
            uint8_t flags;
            anim = *(DropAnim **)((uint8_t *)mWeaponAnimPool + animOffset);
            flags = anim->flags;
            *(volatile uint32_t *)&anim->state = 0;
            anim->type = 17;
            *(volatile uint32_t *)&anim->state = 0;
            anim->flags = flags & ~16;
            if (!(uint8_t)make) {
                *used = -1;
                anim->frame = 0;
                EGSDisplayDeleteAnim(gCameraArray, anim);
                goto next;
            } else {
                register uint8_t **camera __asm__("$2");
                uint8_t *sector;
                if (owner == dropPlayer || owner == dropOtherPlayer) {
                    camera = *(uint8_t ***)(PTR_AT(owner, 32) + 224);
                    BIND(camera);
                } else {
                    camera = dropDefaultCamera;
                    BIND(camera);
                }
                sector = (uint8_t *)EGSDisplayGetPointSector(*camera, anim->frame->position);
                if (sector) {
                    DropFrame *source;
                    sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    *used = sectorOwner;
                    source = anim->frame;
                    *frame = *source;
                    *(int32_t *)((uint8_t *)mWeaponFramePool + frameOffset + 32) = 0;
                    anim->frame = frame;
                    frame->basis[0][0] = 0;
                    frame->basis[2][0] = 0;
                    frame->basis[1][1] = 0;
                    frame->basis[1][2] = 0;
                    MatrixNormal_0(frame, frame);
                    {
                        register int32_t offset __asm__("$2") =
                            -(HALF_AT(PTR_AT(owner, 12), 262) + 40);
                        register uint8_t *player __asm__("$2");
                        BIND(offset);
                        frame->position[1] = offset;
                        player = dropPlayer;
                        BIND(player);
                        if (owner == player)
                            goto playerSector;
                        player = dropOtherPlayer;
                        BIND(player);
                        if (owner != player)
                            goto objectSector;
playerSector:
                        anim->sector = WORD_AT(PTR_AT(owner, 32), 204);
                        goto clearStatus;
objectSector:
                        anim->sector = dropObjectInfo[HALF_AT(owner, 2)].status & 63;
                        goto clearStatus;
                    }
                } else {
                    *used = -1;
                    anim->frame = 0;
                    EGSDisplayDeleteAnim(gCameraArray, anim);
                }
clearStatus:
                dropObjectInfo[HALF_AT(owner, 2)].status &= 0xffc0;
            }
        }
next:
        ++used;
        animOffset += 4;
        ++frame;
        ++i;
        frameOffset += 36;
    } while (i < 30);

    if ((uint8_t)make && !dropMultiplayer[0]) {
        register int allowed __asm__("$5") = 0;
        register int proof __asm__("$2");
        if (owner == dropPlayer || owner == dropOtherPlayer) {
            allowed = 1;
        } else {
            register int32_t index __asm__("$3") = HALF_AT(owner, 2);
            register int32_t offset __asm__("$2");
            register DropOwnerInfo *info __asm__("$4");
            register DropOwnerInfo *table __asm__("$3");
            BIND(index);
            offset = index * 5 * 4 - index;
            BIND(offset);
            table = dropObjectInfo;
            BIND(table);
            offset *= 4;
            __asm__ ("addu %0,%1,%2" : "=r"(info) : "r"(offset), "r"(table));
            BIND(info);
            if (info->type != 65 && (info->status & 0x4000))
                allowed = 1;
        }
        proof = allowed;
        BIND(proof);
        if (proof) {
            uint8_t *health = PTR_AT(owner, 24);
            if (HALF_AT(health, 8) <= 0 && HALF_AT(health, 6)) {
                register DropAnim *pickup __asm__("$9");
                register DropFrame *source __asm__("$7");
                register DropFrame *pickupFrame __asm__("$6");
                register DropAnim *allocated __asm__("$2");
                if (sectorOwner < 0) {
                    register uint8_t *camera __asm__("$4");
                    register const int32_t *position __asm__("$5");
                    register uint8_t *model __asm__("$3");
                    uint8_t *sector;
                    if (owner == dropPlayer || owner == dropOtherPlayer) {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 32);
                        model = PTR_AT(owner, 8);
                        __asm__ ("" : "=r"(state), "=r"(model) : "0"(state), "1"(model));
                        camera = **(uint8_t ***)(state + 224);
                        position = (const int32_t *)PTR_AT(model, 12);
                        __asm__ ("" : "=r"(camera), "=r"(position) : "0"(camera), "1"(position));
                    } else {
                        register uint8_t *state __asm__("$2") = PTR_AT(owner, 8);
                        BIND(state);
                        position = (const int32_t *)PTR_AT(state, 12);
                        camera = *dropDefaultCamera;
                    }
                    sector = (uint8_t *)EGSDisplayGetPointSector(camera, position + 5);
                    if (sector)
                        sectorOwner = HALF_AT(PTR_AT(PTR_AT(sector, 16), 32), 2);
                    if (sectorOwner < 0)
                        return;
                }
                allocated = sf_func_80063900(sectorOwner, &slot);
                {
                    register uint8_t *body __asm__("$3");
                    register DropFrame *pool __asm__("$4");
                    register int32_t index __asm__("$3");
                    register int32_t offset __asm__("$2");
                    body = PTR_AT(owner, 8);
                    BIND(body);
                    body = PTR_AT(body, 24);
                    __asm__ ("move %0,%1" : "=r"(pickup) : "r"(allocated), "r"(body));
                    source = (DropFrame *)PTR_AT(body, 52);
                    index = slot;
                    __asm__ ("la %0,mWeaponFramePool" : "=r"(pool) : "r"(index), "r"(source));
                    offset = index * 36;
                    BIND(offset);
                    __asm__ ("addu %0,%1,%2" : "=r"(pickupFrame) : "r"(offset), "r"(pool));
                }
                *pickupFrame = *source;
                {
                    register uint8_t *camera __asm__("$4") = gCameraArray;
                    register int32_t index __asm__("$5");
                    register int32_t baseOffset __asm__("$3");
                    register uint8_t *model __asm__("$2");
                    register int32_t height __asm__("$2");
                    register uint32_t callback __asm__("$6");
                    register int32_t ownerIndex __asm__("$3");
                    BIND(camera);
                    index = slot;
                    model = PTR_AT(owner, 12);
                    __asm__ ("" : "=r"(index), "=r"(model) : "0"(index), "1"(model));
                    baseOffset = index * 9;
                    BIND(baseOffset);
                    height = HALF_AT(model, 262);
                    __asm__ ("" : "=r"(baseOffset) : "0"(baseOffset), "r"(height));
                    baseOffset *= 4;
                    *(uint32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 32) = 0;
                    __asm__ ("" : "=r"(height) : "0"(height) : "memory");
                    *(int32_t *)((uint8_t *)mWeaponFramePool + baseOffset + 24) = -(height + 40);
                    pickup->sector = 64;
                    ownerIndex = HALF_AT(owner, 2);
                    callback = dropCallback;
                    {
                        register int32_t offset __asm__("$2");
                        __asm__ ("" : "=r"(ownerIndex), "=r"(callback) : "0"(ownerIndex), "1"(callback));
                        offset = ownerIndex * 5 * 4 - ownerIndex;
                        BIND(offset);
                        ((DropOwnerInfo *)((uint8_t *)dropObjectInfo + offset * 4))->status &= 0xbfff;
                    }
                    pickup->callback = callback;
                    EGSDisplayAddAnim(camera, pickup);
                }
            }
        }
    }
#undef BIND
#undef PTR_AT
#undef HALF_AT
#undef WORD_AT
}

int WeaponReload(char *owner, int weapon)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    extern struct { char pad[12]; unsigned char max; char pad2[23]; } gWeaponInfo[];
    extern void InterfaceWeaponDisplayUpdate(int);
    char *info = *(char **)(owner + 0x20);
    struct slot *ammo = (struct slot *)(info + (weapon * 4 + 0x44));
    int need;
    int reserve = ammo->reserve;
    if (reserve != 0) {
        need = gWeaponInfo[weapon].max - ammo->clip;
        if (need > 0) {
            if (need < reserve) {
                ammo->reserve -= need;
                ammo->clip += need;
            } else {
                ammo->clip += reserve;
                ammo->reserve = 0;
            }
            InterfaceWeaponDisplayUpdate(*(int *)(info + 0xd8));
            return 1;
        }
    }
    return 0;
}

void WeaponPlayReloadSndCASAnimCB(short id, int unused, int empty)
{
    extern struct { uint8_t *gobj; char pad[0x558]; } gPlayerInfo[];
    extern void SysPlaySong(int, int, uint8_t *, int);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    int type;
    if (gobj == gPlayerInfo[0].gobj || gobj == gPlayerInfo[1].gobj)
        type = *(int *)(*(uint8_t **)(gobj + 32) + 204);
    else
        type = *(unsigned short *)(gameObjectsInfo + *(short *)(gobj + 2) * 76 + 36) & 0x3f;
    if (type == 8) {
        if (empty)
            return;
        SysPlaySong(1, 6, gobj, 0);
    } else {
        SysPlaySong(1, 19, gobj, 0);
    }
}

void WeaponDoFiredCallback(int weapon, int shooter)
{
    extern short gSneakFailObjID;
    if (gSneakFailObjID != -1)
        SysPostMessage(6, 5, weapon, gSneakFailObjID, shooter, 0, 0, 0);
}

/* sf_func_800644AC: fired-weapon handler. NPC shooters play the weapon song or sound, count down the refire latch and request the fire CAS action; players spend a round, play the shot and request a reload or clip-swap action when the clip runs dry. */
void sf_func_800644AC(uint8_t *gobj, int32_t slot) {
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *sf_gPlayer2Info[];
    extern struct {
        uint8_t pad0[0xC];
        uint8_t refire;
        uint8_t uses_ammo;
        uint8_t pad0e;
        uint8_t clips;
        uint8_t pad10[2];
        int8_t song;
        int8_t wpn_snd;
        int16_t npc_snd;
        uint8_t pad16[0xE];
    } gWeaponInfo[];
    extern void SysPlaySong(int32_t, int32_t, uint8_t *, int32_t);
    extern void SysPlayWpnSnd(int32_t, int32_t, uint8_t *, int32_t);
    extern void WeaponDoFiredCallback(int32_t, int32_t);
    extern uint8_t WeaponReload(uint8_t *, int32_t);
    extern void WeaponPlayReloadSndCASAnimCB(int32_t, int32_t, int32_t);
    extern void NPCSoundGobj(int32_t, int32_t, int32_t, int32_t);
    extern void InterfaceWeaponDisplayUpdate(int32_t);
    extern int32_t CASRequestAction(int32_t, int32_t);
    extern int32_t func_8014C8A4(int32_t);
#define BFT(ptr, idx) ({ \
        uint32_t *bits_ = (uint32_t *)(ptr); \
        int32_t index_ = (idx); \
        int32_t word_; \
        uint32_t mask_; \
        uint32_t tag_ = (uint32_t)bits_ & 3; \
        if (tag_) { \
            index_ += tag_ << 3; \
            bits_ = (uint32_t *)((uint32_t)bits_ & ~3u); \
        } \
        word_ = index_ >> 5; \
        mask_ = 1 << (index_ & 0x1f); \
        bits_[word_] & mask_; \
    })
    struct {
        uint8_t pad0[0x44];
        struct { uint16_t clips; uint16_t rounds; } ammo[0x22];
        int32_t weapon;
        uint8_t padd0[8];
        int32_t display;
    } *mode;
    uint16_t *ammo;
    uint8_t *ai;
    int8_t snd;
    uint8_t fire;

    if (gobj != gPlayerInfo[0] && gobj != sf_gPlayer2Info[0]) {
        int32_t weapon;
        weapon = *(uint16_t *)(gameObjectsInfo + *(int16_t *)(gobj + 2) * 0x4C + 0x24) & 0x3F;
        snd = gWeaponInfo[weapon].wpn_snd;
        if (snd == -2) {
            int32_t song;
            if (gMultiPlayerFlag) {
                song = func_8014C8A4(weapon);
            } else {
                song = gWeaponInfo[weapon].song;
            }
            SysPlaySong(1, song, gobj, 0);
        } else if (snd >= 0) {
            SysPlayWpnSnd(1, snd, gobj, (*(int32_t *)(*(uint8_t **)(gobj + 0x1C) + 0xC) << 20) >> 28);
        }
        WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
        if ((gWeaponInfo[weapon].clips & 7) || (fire = 1, weapon == 9)) {
            (*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8))[0x3A]--;
            ai = *(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8);
            fire = 0;
            if (ai[0x3A] == 0) {
                fire = 1;
                ai[0x3A] = gWeaponInfo[weapon].refire;
            }
        }
        if (*(uint8_t **)(gobj + 0x10) && fire) {
            if (weapon != 8 && weapon != 0x15 && weapon != 0x1C) {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x3E;
            } else {
                *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30) = 0x55;
            }
            *(int8_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x34) = 0x14;
            if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                CASRequestAction(*(int16_t *)(gobj + 2), 6);
            }
            CASRequestAction(*(int16_t *)(gobj + 2), *(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0x1C) + 8) + 0x30));
        }
    } else {
        int32_t weapon;
        mode = *(void **)(gobj + 0x20);
        weapon = slot;
        if (weapon == 0) {
            weapon = mode->weapon;
        }
        ammo = (uint16_t *)&mode->ammo[weapon];
        if (ammo[1] != 0) {
            if (gWeaponInfo[weapon].uses_ammo != 0) {
                ammo[1]--;
            }
            snd = gWeaponInfo[weapon].song;
            if (snd >= 0) {
                int32_t song;
                if (gMultiPlayerFlag) {
                    song = func_8014C8A4(weapon);
                } else {
                    song = snd;
                }
                SysPlaySong(1, song, gobj, 0);
                if ((uint32_t)(weapon - 0x16) >= 2) {
                    NPCSoundGobj(2, *(int16_t *)(gobj + 2), 0, gWeaponInfo[weapon].npc_snd);
                    WeaponDoFiredCallback(*(int16_t *)(gobj + 2), weapon);
                }
            }
        }
        if ((*(uint8_t **)(gobj + 0x10))[0xC] != 8
            && (!(gWeaponInfo[weapon].clips & 7) || (ammo[1] == 0 && ammo[0] != 0))) {
            if (weapon != 8 && weapon != 0x15 && weapon != 0x1C) {
                if (WeaponReload(gobj, weapon)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x3E);
                }
            } else {
                uint8_t *bits = *(uint8_t **)(gobj + 0x10);
                if (!BFT(bits, 3) && !BFT(bits, 2)) {
                    if (*(int32_t *)(*(uint8_t **)(*(uint8_t **)(gobj + 0xC) + 0x158) + 0x38) == 6) {
                        CASRequestAction(*(int16_t *)(gobj + 2), 6);
                    }
                    CASRequestAction(*(int16_t *)(gobj + 2), 0x55);
                } else if (weapon == 8) {
                    WeaponPlayReloadSndCASAnimCB(*(int16_t *)(gobj + 2), 0x55, 0);
                }
            }
        }
        InterfaceWeaponDisplayUpdate(mode->display);
    }
}
#undef BFT

void WeaponGetRounds(char *owner, int weapon, int *clip, int *reserve)
{
    struct slot { unsigned short reserve; unsigned short clip; };
    struct info { char pad[0x44]; struct slot ammo[1]; };
    extern short particleTaserState;
    if (weapon == 18) {
        if (clip) {
            if (particleTaserState == 0)
                *clip = 1;
            else
                *clip = 0;
        }
        if (reserve)
            *reserve = 0;
    } else {
        if (clip)
            *clip = (*(struct info **)(owner + 0x20))->ammo[weapon].clip;
        if (reserve)
            *reserve = (*(struct info **)(owner + 0x20))->ammo[weapon].reserve;
    }
}

int WeaponGetTotalAmmoCount(int a, int b)
{
    extern void WeaponGetRounds(int, int, int *, int *);
    int clip, reserve;
    WeaponGetRounds(a, b, &clip, &reserve);
    return clip + reserve;
}

/* WeaponTaser (SF2 0x80064A74, 3692 bytes; SYPHON.MAP name, prototype 0x80064298, 3592 B): the taser weapon. On fire it
 * picks the target (sniper scope hit with bone bits, or the aim target), starts ParticleTaser, damages struck windows;
 * while the arc holds it shocks the victim (action 0x51, fire at tick 31, the electrocute animation and song) and drives
 * the interaction/taser camtroller modes; on release or loss it retracts, finishes the victim (0x7FFF damage after 30
 * ticks) and resets. Fresh C with SF1's matched WeaponTaser (UnfilteredSyphon weapon.c, used with the author's
 * permission) as orientation. FORCED MATCH (1 construct, marked FORCED below and listed in forced_match): the one-field struct
 * view WtPl for the player's sniper word in the fire path, beside byte-offset access elsewhere. Ordinary typed access: the
 * camera flags are read as gCameraArray[0].flags through a camera struct. Original note: the player's sniper word and the camera flags are read through struct
 * views (they let sched move those loads above the gp-flag stores, as retail does). */

/* WeaponTaser: taser weapon fire / hold / release */
typedef struct WtVec { int32_t x, y, z, pad; } WtVec; typedef struct WtGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[8]; WtVec *move; uint32_t *bits; uint8_t *target; int16_t *health; uint32_t *npc; uint8_t *player; uint8_t pad24[2]; uint8_t state; } WtGobj; typedef struct WtPl { uint8_t pad000[0x204]; int32_t sniper; } WtPl; typedef struct WtWeapon { int16_t pad_00; int16_t death_action; uint32_t accuracy : 6; uint32_t near_damage : 10; uint32_t far_damage : 10; uint32_t pad_bits : 6; uint8_t pad_08[28]; } WtWeapon; extern WtWeapon npcWeaponInfo[]; extern WtGobj **wtGobjs __asm__("gGobjArray"); extern WtGobj *wtP1 __asm__("gPlayerInfo"); extern WtGobj *wtP2 __asm__("sf_gPlayer2Info"); extern uint8_t *wtObjInfo __asm__("gameObjectsInfo"); extern int16_t particleTaserState; extern uint8_t D_8011F724; extern int32_t D_8011F15C; extern int16_t D_8011F158; extern int16_t gTaserGobjID; extern WtVec D_8010A78C; extern uint8_t sf_camera_fade_flag_8011f650; extern struct WtCam { uint8_t pad00[6]; uint16_t flags; uint8_t pad08[472]; } wtCams[] __asm__("gCameraArray"); extern WtVec *SniperGetTarget(WtGobj *gobj, int32_t *id); extern void ParticleTaserSetTarget(WtGobj *gobj, int32_t bone); extern void wtParticleTaser(WtGobj *gobj, void *aim) __asm__("ParticleTaser"); extern void NPCDamagedByPC(int32_t id); extern void DamageShowFlakJacketMsg(int32_t id); extern void wtDamage(int16_t from, int16_t by, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ"); extern int32_t SysPlaySong(int32_t a, int32_t b, void *c, int32_t d); extern void SysStopSong(int32_t a, int32_t b); extern void CASRequestAction(int32_t id, int32_t action); extern void NPCSoundGobj(int32_t a, int32_t id, void *c, int32_t d); extern void EGSGeometryINT_GetXZDistancePoint2Point(WtVec *a, WtVec *b, int32_t *out); extern void EGSGeometryINT_GetDistancePointToPoint(WtVec *a, WtVec *b, int32_t *out); extern void wtNormal(WtVec *in, WtVec *out) __asm__("GTEMath_VectorNormal"); extern void EGSGeometry_VectorRotateYXZ(WtVec *in, WtVec *rot, WtVec *out); extern int32_t EGSMathFIXMul(int32_t a, int32_t b); extern int rand(void); extern void JoystickSetCamtrollerModeInteraction(WtGobj *gobj, int32_t on, WtGobj *who, WtVec *at, void *arg, int32_t f); extern void JoystickSetCamtrollerModeTaser(WtGobj *gobj, int32_t on, WtGobj *vic, int32_t f); extern void CameraSetTarget(uint8_t *cam, uint8_t *target); extern void NPCPutFireOnNPCShow(int32_t id); extern void func_800A0F4C(WtGobj *gobj); extern void wtDirOff(WtGobj *gobj, int32_t a, int32_t b) __asm__("JoystickDirInputDeactivate"); extern void ParticleTaserRetract(void); extern void JoystickCameraRequestGetBehind(WtGobj *gobj); static inline uint8_t WtFriendly(WtGobj *g) { int32_t r = 0; uint8_t *info; if (g == wtP1 || g == wtP2 || ((info = (uint8_t *)(g->id * 76 + (uintptr_t)wtObjInfo))[42] != 65 && (*(uint16_t *)(info + 36) & 0x4000))) r = 1; return r; } static inline int16_t WtDmg(int32_t d) { if (d == 1022) return -2; return d; } static inline int32_t WtBit(uint32_t *bits, int32_t idx) { uint32_t tag = (uint32_t)bits & 3; int32_t word; uint32_t mask; if (tag) { idx += tag << 3; bits = (uint32_t *)((uint32_t)bits & ~3u); } word = idx >> 5; mask = 1u << (idx & 0x1f); return (bits[word] & mask) != 0; } static inline int32_t WtK(int32_t d) { int32_t v = d * 3 / 4; int32_t m, k; m = 128; if (v < 128) m = v; k = 16; if (k < m) k = m; return k; } void WeaponTaser(WtGobj *gobj, uint8_t fire)
{
    /* FORCED: one_field_struct_view (WtPl) for player +0x204 in the fire path */

    uint8_t *pl;
    uint8_t *sn;
    void *camArg;
    int32_t stop = 0;

    pl = gobj->player;
    sn = pl + 0x200;
    camArg = pl + 0xe4;
    if (fire) {
        if (particleTaserState == 0 && D_8011F724) {
            WtGobj *target;

            D_8011F15C = -1;
            D_8011F724 = 0;
            target = 0;
            if (((WtPl *)pl)->sniper && gTaserGobjID == -1) { /* FORCED: one_field_struct_view - lets sched move the load above the gp-flag stores */
                int32_t hitId;
                WtVec *aim;
                uint32_t i;

                aim = SniperGetTarget(gobj, &hitId);
                if (hitId >= 0)
                    target = wtGobjs[hitId];
                if (target != 0 && !(WtFriendly(target) && !(*(uint32_t *)(sn + 0xc) & 1) && (*(uint32_t *)(sn + 0xc) & 0x6000))
                    && !WtBit(target->bits, 10) && !(target->npc && (*target->npc & 1))
                    && target->health[4] != 0x7fff && target->health[4] > 0) {
                    int32_t bone = -1;
                    uint32_t bits = *(uint32_t *)(sn + 0xc);
                    int32_t b;

                    gTaserGobjID = hitId;
                    for (b = 0; b < 15; b++) {
                        if (bits & 1) {
                            bone = b;
                            break;
                        }
                        bits >>= 1;
                    }
                    ParticleTaserSetTarget(target, bone);
                    wtParticleTaser(gobj, aim);
                    NPCDamagedByPC(gTaserGobjID);
                    *(int16_t *)gobj->target = hitId;
                } else {
                    gTaserGobjID = -1;
                    wtParticleTaser(gobj, aim);
                    if (hitId >= 0 && WtFriendly(wtGobjs[hitId]))
                        DamageShowFlakJacketMsg(hitId);
                }
                if (*(uint32_t *)(sn + 0x194) != 0) {
                    for (i = 0; i < *(uint32_t *)(sn + 0x194); i++) {
                        WtGobj *w = ((WtGobj **)(sn + 0x7c))[i];

                        if (wtObjInfo[w->id * 76 + 42] == 41)
                            stop = 1;
                        else
                            wtDamage(gobj->id, gobj->id, ((WtGobj **)(sn + 0x7c))[i]->id, WtDmg(npcWeaponInfo[18].near_damage), 16);
                    }
                }
            } else {
                int16_t tid = *(int16_t *)gobj->target;

                if (tid >= 0 && *(int16_t *)(gobj->target + 0x3e) > 0 && gTaserGobjID == -1) {
                    WtGobj *hit = wtGobjs[tid];

                    if ((uint32_t)(hit->state - 1) < 2 && hit->health[4] > 0 && !WtBit(hit->bits, 10)
                        && !(hit->npc && (*hit->npc & 1))) {
                        if (WtFriendly(hit))
                            DamageShowFlakJacketMsg(hit->id);
                        else if (hit->health[4] != 0x7fff)
                            target = hit;
                    }
                }
                if (target) {
                    ParticleTaserSetTarget(target, -1);
                    gTaserGobjID = target->id;
                    wtParticleTaser(gobj, gobj->target + 0x4c);
                } else if (*(uint32_t *)gobj->target & 0x20000) {
                    wtParticleTaser(gobj, gobj->target + 0x4c);
                } else {
                    wtParticleTaser(gobj, gobj->target + 0x5c);
                }
                if (*(int16_t *)(gobj->target + 0x44) >= 0) {
                    if (wtObjInfo[*(int16_t *)(gobj->target + 0x44) * 76 + 42] == 41)
                        stop = 1;
                    else
                        wtDamage(gobj->id, gobj->id, *(int16_t *)(gobj->target + 0x44), WtDmg(npcWeaponInfo[18].near_damage), 16);
                }
            }
            SysPlaySong(1, 13, gobj, 0);
        } else if (particleTaserState == 2) {
            WtGobj *hit;

            if (gTaserGobjID == -1) {
                stop = 1;
                goto done;
            }
            hit = wtGobjs[gTaserGobjID];
            if (!hit->npc || !(*hit->npc & 0x80)) {
                stop = 1;
                goto done;
            }
            if (D_8011F15C == -1) {
                if (hit->health[4] > 0) {
                    CASRequestAction(gTaserGobjID, 0x51);
                    NPCSoundGobj(1, gTaserGobjID, 0, 0xc80);
                    D_8011F15C = 0;
                    if (hit->npc && (hit->npc[1] & 0x10000))
                        D_8011F15C = 30;
                }
            } else {
                if (!*(int32_t *)(gobj->player + 0x204)) {
                    WtVec from, to, dir, out, ofs, rot;
                    int32_t dist;
                    WtGobj *vic;
                    uint8_t close;
                    uint8_t *cam;

                    rot = D_8010A78C;
                    vic = wtGobjs[gTaserGobjID];
                    close = 0;

                    if (((uint8_t *)vic->bits)[12] == 2 || WtBit(vic->bits, 20))
                        close = 1;
                    cam = *(uint8_t **)(gobj->player + 0xe0);
                    from = *gobj->move;
                    to = *vic->move;
                    EGSGeometryINT_GetXZDistancePoint2Point(&from, &to, &dist);
                    dir.x = from.x - to.x;
                    dir.y = from.y - to.y;
                    dir.z = from.z - to.z;
                    wtNormal(&dir, &dir);
                    EGSGeometry_VectorRotateYXZ(&dir, &rot, &out);
                    ofs.x = EGSMathFIXMul(out.x, WtK(dist));
                    ofs.y = EGSMathFIXMul(out.y, WtK(dist));
                    ofs.z = EGSMathFIXMul(out.z, WtK(dist));
                    EGSGeometryINT_GetDistancePointToPoint(&from, &to, &dist);
                    ofs.x += from.x;
                    ofs.y += from.y;
                    ofs.z += from.z;
                    ofs.y += 0xa0;
                    if (!WtBit(vic->bits, 0x22) && *(int32_t *)(cam + 0x134) != 13 && *(int32_t *)(cam + 0x134) != 7) {
                        if ((dist < 0x141 && (rand() & 1)) || (dist < 0x1e1 && close)) {
                            JoystickSetCamtrollerModeInteraction(gobj, 1, gobj, &ofs, camArg, 1);
                        } else {
                            JoystickSetCamtrollerModeTaser(gobj, 1, vic, 1);
                            if (dist < 0x141 || close) {
                                *(int32_t *)(cam + 0xb0) = 0x9c;
                                cam[0xd4] = 1;
                                CameraSetTarget(*(uint8_t **)(cam + 0xa4) + 0x798, cam + 0xa8);
                            }
                        }
                        sf_camera_fade_flag_8011f650 = 1;
                        wtCams[0].flags |= 0x40;
                    }
                }
                if (++D_8011F15C == 31) {
                    NPCPutFireOnNPCShow(gTaserGobjID);
                    NPCSoundGobj(1, gTaserGobjID, 0, 0x3e80);
                }
                if (D_8011F158 == -1)
                    D_8011F158 = SysPlaySong(1, 0x2c, wtGobjs[gTaserGobjID], 0);
                func_800A0F4C(wtGobjs[gTaserGobjID]);
                if (!*(int32_t *)(sn + 4)) {
                    if (*(int16_t *)(gobj->target + 0x40) == gTaserGobjID && !(*(uint32_t *)gobj->target & 0x20000))
                        stop = 1;
                } else {
                    int32_t id2;

                    SniperGetTarget(gobj, &id2);
                    if (id2 >= 0 && id2 != gTaserGobjID)
                        stop = 1;
                }
            }
        }
    done:
        if (D_8011F724)
            wtDirOff(gobj, -1, 0);
    } else {
        D_8011F724 = 1;
        stop = 1;
    }
    if (stop) {
        if (particleTaserState) {
            if (!*(int32_t *)(gobj->player + 0x204)) {
                int32_t m = *(int32_t *)(*(uint8_t **)(gobj->player + 0xe0) + 0x134);
                uint8_t behind = 0;

                if (m == 13 || m == 7)
                    behind = 1;
                JoystickSetCamtrollerModeInteraction(gobj, 0, gobj, 0, camArg, 1);
                JoystickSetCamtrollerModeTaser(gobj, 0, 0, 1);
                sf_camera_fade_flag_8011f650 = 0;
                if (behind)
                    JoystickCameraRequestGetBehind(gobj);
                wtCams[0].flags &= ~0x40;
            }
            ParticleTaserRetract();
            if (gTaserGobjID != -1) {
                if (wtGobjs[gTaserGobjID]->health[4] > 0) {
                    if (D_8011F15C >= 30)
                        wtDamage(gobj->id, gobj->id, gTaserGobjID, 0x7fff, 0x52);
                    else
                        CASRequestAction(gTaserGobjID, 0x53);
                }
                gTaserGobjID = -1;
            }
            wtDirOff(gobj, 0, 0);
            D_8011F15C = -1;
        }
        if (D_8011F158 != -1) {
            SysStopSong(1, D_8011F158);
            D_8011F158 = -1;
        }
    }
}

int WeaponGetSaveInfo(struct wsave { int16_t x; int16_t y; int16_t z; int16_t id; } *out)
{
    struct frame { int pad[5]; int x; int y; int z; int pad2; };
    extern uint32_t mWeaponUsed[30];
    extern struct frame mWeaponFramePool[30];
    extern uint8_t *mWeaponAnimPool[30];
    extern void WeaponDrop(uint32_t, int);
    int i;

    for (i = 0; i < 30; i++) {
        uint32_t w = mWeaponUsed[i];
        if ((w & 0x80000000) && w != (uint32_t)-1 && *(short *)(*(uint8_t **)(w + 24) + 8) <= 0) {
            WeaponDrop(w, 1);
        }
    }
    for (i = 0; i < 30; i++) {
        uint8_t *anim = mWeaponAnimPool[i];
        uint32_t used = mWeaponUsed[i];
        if (!(used & 0x80000000)) {
            struct frame *f = &mWeaponFramePool[i];
            out[i].x = f->x;
            out[i].y = f->y;
            out[i].z = f->z;
            out[i].id = anim[22] | ((used & 0xff) << 8);
        } else {
            out[i].id = 0;
        }
    }
    return 1;
}

/* WeaponRestoreSaveInfo: SYPHON.MAP name (SF2 0x80063238). Restores the 30 weapon pickups from the save records written
 * by WeaponGetSaveInfo: position, anim id, owner slot; re-randomises a pickup frame whose matrix is not upright and
 * reloads the pickup's weapon data (gWeaponInfo entries are 36 bytes). Shape from SF1 main-a (SIPHON.MAP
 * WeaponRestoreSaveInfo). mVestMasterAnim is a guess name. */
int32_t WeaponRestoreSaveInfo(int16_t *data_words)
{
    typedef struct { int16_t m[3][3]; int16_t pad; int32_t t[3]; uint8_t opaque_20[4]; } SfPickupFrame;
    typedef struct { int16_t x, y, z; int16_t id; } SfWeaponSaveEntry;
    SfWeaponSaveEntry *data = (SfWeaponSaveEntry *)data_words;
    extern uint32_t mWeaponUsed[30];
    extern uint8_t mWeaponFramePool[30 * 36];
    extern uint8_t *mWeaponAnimPool[30];
    extern uint8_t gWeaponInfo[];
    extern int32_t mVestMasterAnim;
    extern int rand(void);
    extern void OuterProduct12(int32_t *a, int32_t *b, int32_t *out);
    int32_t i;
    for (i = 0; i < 30; i++) {
        uint8_t *info = mWeaponAnimPool[i];
        if (data[i].id != 0) {
            SfPickupFrame *frame = &((SfPickupFrame *)mWeaponFramePool)[i];
            uint32_t kind;
            SfPickupFrame *matrix;
            frame->t[0] = data[i].x;
            frame->t[1] = data[i].y;
            frame->t[2] = data[i].z;
            *(int16_t *)(info + 22) = *(uint8_t *)&data[i].id;
            mWeaponUsed[i] = (uint32_t)(data[i].id >> 8);
            matrix = frame;
            if (matrix->m[1][0] != 1 && matrix->m[1][0] != -1) {
                int32_t a[3];
                int32_t b[3];
                a[0] = 0;
                b[0] = (rand() & 1) ? 4096 : -4096;
                b[2] = 0;
                b[1] = 0;
                matrix->m[1][0] = (int16_t)b[0];
                matrix->m[1][1] = (int16_t)b[1];
                matrix->m[1][2] = (int16_t)b[2];
                for (;;) {
                    a[1] = rand() << 1;
                    if (a[1] != 0)
                        break;
                    a[2] = rand() << 1;
                    if (a[2] != 0)
                        break;
                }
                GTEMath_VectorNormal((const uint32_t *)a, (uint32_t *)a);
                OuterProduct12(a, b, b);
                matrix->m[0][0] = (int16_t)a[0];
                matrix->m[0][1] = (int16_t)a[1];
                matrix->m[0][2] = (int16_t)a[2];
                matrix->m[2][0] = (int16_t)b[0];
                matrix->m[2][1] = (int16_t)b[1];
                matrix->m[2][2] = (int16_t)b[2];
            }
            kind = (uint16_t)data[i].id & 0x3f;
            if (kind != 0)
                *(int32_t *)(info + 16) = *(int32_t *)(gWeaponInfo + kind * 36 + 4);
            else
                *(int32_t *)(info + 16) = mVestMasterAnim;
        } else {
            *(int32_t *)(info + 12) = 0;
            mWeaponUsed[i] = 0xFFFFFFFF;
        }
    }
    return 1;
}

/* WeaponMakeRoundsString: Formats the weapon's clip and reserve round counts into the interface string. */
void WeaponMakeRoundsString(uint8_t *info, int32_t w, char *s)
{


    extern uint8_t gWeaponInfo[];
    uint16_t *slot = (uint16_t *)(*(uint8_t **)(info + 32) + 60);
    int32_t total;
    int32_t clip;
    char *p;

    slot += w * 2;
    total = slot[4];
    clip = slot[5];

    if (gWeaponInfo[w * 36 + 13] == 0) {
        s[0] = 0;
        return;
    }
    if (clip >= 100)
        clip = 99;
    s[0] = clip / 10 + '0';
    s[1] = clip % 10 + '0';
    if (total > 0) {
        s[2] = '/';
        if (total >= 100) {
            p = s + 4;
            s[3] = total / 100 + '0';
            total %= 100;
        } else {
            p = s + 3;
        }
        p[0] = total / 10 + '0';
        p[1] = total % 10 + '0';
        p[2] = 0;
    } else {
        s[2] = 0;
    }
}

int WeaponGetFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 1 ? 2 : weapon].word[6] >> 26) & 0x1f;
}

int WeaponGetPlayerFireRate(int weapon)
{
    extern struct { unsigned int word[9]; } gWeaponInfo[];
    return (gWeaponInfo[weapon == 2 ? 1 : weapon].word[6] >> 26) & 0x1f;
}
