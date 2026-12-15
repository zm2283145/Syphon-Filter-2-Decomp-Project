#include "sf/recovered.h"

void PickupSetDataIDs(uint32_t packed, uint16_t *bit6, uint16_t *data_id)
{
    uint32_t id = packed & 0x3f;
    uint32_t bit = (packed >> 6) & 1;
    *data_id = id;
    *bit6 = bit;
}

/* iPickupObjectDetermineAmmo: SYPHON.MAP name (retail 0x800AB59C, 348 bytes, gcc-2.7.2-psx). Ammo granted
   by a pickup: per-weapon counts from gWeaponInfo (36-byte records; field names authored), the clip
   count in multiplayer, scaled by the clip multiplier and capped. The separate product local keeps
   gcc from swapping the mult operands (expand_binop puts the target operand first). */
int32_t iPickupObjectDetermineAmmo(uint8_t *object, int32_t unused, int32_t type, int32_t ammo, int32_t weapon)
{
    typedef struct SfWeaponInfo36 {
        uint8_t pad_00[12];
        uint8_t clip_0c;
        uint8_t ammo_0d;
        uint8_t ammo_0e;
        uint8_t flags_0f;
        uint8_t pad_10[20];
    } SfWeaponInfo36;
    extern SfWeaponInfo36 gWeaponInfo[];
    extern uint8_t gMultiPlayerFlag;
    int32_t n, max;

    if (type == 72 || gWeaponInfo[weapon].clip_0c == 0)
        n = gWeaponInfo[weapon].ammo_0d;
    else if (!gMultiPlayerFlag || !(gWeaponInfo[weapon].flags_0f & 7))
        n = gWeaponInfo[weapon].ammo_0e;
    else
        n = gWeaponInfo[weapon].clip_0c;
    if (ammo == 0) {
        if (n > 0) {
            ammo = n;
            if (type == 72)
                ammo *= (gWeaponInfo[weapon].flags_0f & 7) + 1;
        } else {
            ammo = gWeaponInfo[weapon].clip_0c != 0;
        }
    } else {
        if (n > 0) {
            int32_t t = n * ammo;
            ammo = t;
        }
        max = gWeaponInfo[weapon].clip_0c * ((gWeaponInfo[weapon].flags_0f & 7) + 1);
        if (gWeaponInfo[weapon].clip_0c && max < ammo)
            ammo = max;
    }
    return ammo;
}

void PickupObjectAddUseStrings(uint8_t *use, uint8_t *gobj, int32_t arg2, uint32_t packed)
{
    extern uint8_t gWeaponInfo[];
    extern int16_t mPickupTable[];
    extern void UseAddUseString(uint8_t *, uint8_t *, int32_t);
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    int16_t item, weapon;
    int32_t ammo;
    PickupSetDataIDs((uint8_t)packed, (uint16_t *)&item, (uint16_t *)&weapon);
    ammo = 0;
    if (weapon != 0) {
        UseAddUseString(use, gobj, gWeaponInfo[weapon * 0x24 + 0x1C]);
        ammo = iPickupObjectDetermineAmmo(use, gobj, 0x48, arg2, weapon);
    }
    if (item != 0)
        UseAddUseString(use, gobj, mPickupTable[item]);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, ammo, 1);
}

/* PickupObjectSet: SYPHON.MAP name (retail 0x800AB7E8, 256 bytes, gcc-2.7.2-psx). Records a picked-up
   object (up to 10 per list) in player 1's pickup list (gPlayerInfo+0x424), player 2's (multiplayer)
   or the shared list addressed through the MAP's gPlayerCameraArray+0x3974; player 2's list is that
   address + 2744. gPlayer2Gobj/gPlayer1Pickups/gOtherPickups and the list fields are AUTHORED names. */
void PickupObjectSet(int32_t object, int16_t id, int32_t value_36, int32_t value_2c, int32_t value_18, uint8_t value_40)
{
    typedef struct SfPickupList {
        int32_t count;
        int16_t id_04[10];
        int16_t value_18[10];
        uint8_t value_2c[10];
        uint8_t value_36[10];
        uint8_t value_40[10];
    } SfPickupList;
    extern int32_t mScriptedCamInUse;
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x55C");
    extern SfPickupList gPlayer1Pickups[] __asm__("gPlayerInfo+0x424");
    extern SfPickupList gOtherPickups[] __asm__("gPlayerCameraArray+0x3974");
    SfPickupList *list;
    int32_t n;

    if (mScriptedCamInUse == 0 && *(int16_t *)(*(uint8_t **)(((uint8_t **)gGobjArray)[object] + 24) + 8) > 0) {
        if (object != *(int16_t *)(gPlayerInfo + 2)) {
            if (gMultiPlayerFlag) {
                list = gOtherPickups;
                if (object == *(int16_t *)(gPlayer2Gobj[0] + 2))
                    list = (SfPickupList *)((uint8_t *)gOtherPickups + 2744);
            } else {
                list = gOtherPickups;
            }
        } else {
            list = gPlayer1Pickups;
        }
        n = list->count;
        if (n < 10) {
            list->id_04[n] = id;
            list->value_36[n] = value_36;
            list->value_2c[n] = value_2c;
            list->value_18[n] = value_18;
            list->value_40[n] = value_40;
            list->count++;
        }
    }
}

/* Authored name: retail-only helper split out of the MAP's iPickupComplete; no SYPHON.MAP counterpart. */
void sf_pickup_complete_notify(uint8_t *gobj, int32_t arg)
{
    extern void (*gObjectInteractionCallback)(int32_t);
    extern void LevelCheckObjectives(uint8_t *, int32_t, int32_t);
    if (gObjectInteractionCallback != 0)
        gObjectInteractionCallback(*(int16_t *)(gobj + 2));
    SysPostMessage(1, 2, 0xFFFF, 0xFFFF, *(uint16_t *)(gobj + 2) | 0xA0000, 0, 0, 0);
    LevelCheckObjectives(gobj, arg, 0);
}

void iPickupComplete(uint8_t *gobj, int32_t arg)
{
    extern uint8_t gMultiPlayerFlag_far[];
    extern int16_t gSysInfo[];
    extern void UseObjReactivate();
    extern void SysExeTickQueueTimer(SfAddress, int32_t, uint8_t *);
    extern void sf_pickup_complete_notify(uint8_t *, int32_t);
    uint16_t bit6, data_id;
    gobj[0] |= 0x20;
    sf_pickup_complete_notify(gobj, arg);
    PickupSetDataIDs(gobj[1], &bit6, &data_id);
    if (gMultiPlayerFlag_far[0] != 0 || gSysInfo[0] == 20)
        SysExeTickQueueTimer((SfAddress)UseObjReactivate, 600, gobj);
}

void iPickupEquipSound(uint32_t sound)
{
    extern void SysPlaySong(uint32_t a, uint32_t b, uint32_t c, uint32_t d);
    SysPlaySong(1, 0x14, sound, 0);
}

/* iPickupFromCrate: SYPHON.MAP name (SF2 prototype 0x800A9CB8, same size 248); SF2 port of the SF3 main-b routine
 * iPickupObjectCrateOpened. Plays the object's song and, for a model with a detail definition whose anim has flag 8,
 * removes the damage decals and shows the detail definition. gameObjectsInfo_far / gameObjectsModelInfo_far are lui
 * views of gameObjectsInfo / gameObjectsModelInfo (names used by the other sources). */
void iPickupFromCrate(uint8_t *gobj)
{
    typedef struct SfPickupObjectInfo {
        int32_t model_00;
        uint8_t pad_04[38];
        uint8_t song_2a;
        uint8_t pad_2b[31];
        int16_t sound_4a;
        uint8_t pad_4c[0];
    } SfPickupObjectInfo;

    typedef struct SfPickupModelInfo {
        int32_t data_00;
        uint8_t *detail_04;
        uint8_t pad_08[12];
    } SfPickupModelInfo;

    extern SfPickupObjectInfo *gameObjectsInfo_far;

    extern SfPickupModelInfo *gameObjectsModelInfo_far;

    extern void ObjectPlaySong(int32_t song, int32_t sound, int32_t a, int32_t b, int32_t c, uint8_t *gobj, int32_t d);

    extern void EGSDisplayRemoveDamage(uint8_t *gobj);

    extern void EGSAnimShowDetailDef(uint8_t *anim);
    ObjectPlaySong(gameObjectsInfo_far[*(int16_t *)(gobj + 2)].song_2a, gameObjectsInfo_far[*(int16_t *)(gobj + 2)].sound_4a, 0, 0, 0, gobj, 0);
    if (*gameObjectsModelInfo_far[gameObjectsInfo_far[*(int16_t *)(gobj + 2)].model_00].detail_04 != 0
        && ((*(uint8_t **)(gobj + 8))[10] & 8)) {
        EGSDisplayRemoveDamage(gobj);
        EGSAnimShowDetailDef(*(uint8_t **)(gobj + 8));
    }
}

void PickupObjectOpenCrate(uint32_t unused, int32_t index)
{
    extern void iPickupFromCrate(void);
    extern void SysExeTickQueueTimer(void (*callback)(void), uint32_t ticks, uint8_t *argument);
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[index];
    if (!(object[0] & 0x20)) {
        SysExeTickQueueTimer(iPickupFromCrate, 16, object);
    }
}

void PickupItemFromCrateComplete(uint8_t *use, int32_t index, int32_t arg)
{
    extern SfAddress *gGobjArray_far[];
    extern uint8_t *gameObjectsInfo_far[];
    extern void iPickupEquipSound(uint8_t *);
    extern void iPickupComplete(uint8_t *, int32_t);
    extern void UseObject(uint8_t *, uint8_t *);
    uint8_t *gobj = (uint8_t *)gGobjArray_far[0][index];
    uint8_t *info;
    int32_t t, v;
    if (!(gobj[0] & 0x20)) {
        info = gameObjectsInfo_far[0];
        t = *(int16_t *)(info + *(int16_t *)(gobj + 2) * 0x4C + 0x48);
        if (t != -1)
            v = info[t * 0x4C + 0x2A];
        else
            v = -1;
        if (v != 73)
            iPickupEquipSound(gobj);
        iPickupComplete(gobj, arg);
        UseObject(use, gobj);
    }
}

/* iPickupObjectTakenMsg: SYPHON.MAP name (SF2 counterpart, same TextIsStringShowing/TextComputeChecksum/strlen/TextChangeStringDuration/TextRemoveString/InterfaceMessage sequence). Picks player 1, player 2 (multiplayer) or the shared record like PickupObjectSet; list of 35 message handles at record+1136 with checksums at +140 (SF3: 41 at +1160). Index-first address (slot << 2) + list keeps retail's addu operand order. */
void iPickupObjectTakenMsg(int32_t id, const uint8_t *msg, int32_t slot)
{
    extern uint8_t gMultiPlayerFlag;
    extern uint8_t *gPlayerInfo;
    extern uint8_t *gPlayer2Gobj[] __asm__("gPlayerInfo+0x55C");
    extern uint8_t gOtherPlayerInfo[] __asm__("pickupNpcQueue-0x424");
    extern int32_t TextIsStringShowing(int32_t string);
    extern void TextChangeStringDuration(int32_t string, int32_t duration);
    extern void TextRemoveString(int32_t string);
    extern int32_t InterfaceMessage(int32_t a, const uint8_t *msg, int32_t b);
    extern int32_t strlen(const uint8_t *s);
    uint8_t *info;
    SfTakenMsgList *list;
    int32_t *entry;
    uint8_t show;

    if (id != *(int16_t *)(gPlayerInfo + 2)) {
        if (gMultiPlayerFlag) {
            info = gOtherPlayerInfo;
            if (id == *(int16_t *)(gPlayer2Gobj[0] + 2))
                info = gOtherPlayerInfo + 2744;
        } else {
            info = gOtherPlayerInfo;
        }
    } else {
        info = (uint8_t *)&gPlayerInfo;
    }
    list = (SfTakenMsgList *)(info + 1136);
    entry = (int32_t *)((uint32_t)(slot << 2) + (uint32_t)list);
    if (TextIsStringShowing(*entry)) {
        if (list->checksum_8c[slot] == (uint8_t)TextComputeChecksum(msg)) {
            TextChangeStringDuration(*entry, strlen(msg) * 2 + 24);
            show = 0;
        } else {
            TextRemoveString(*entry);
            show = 1;
        }
    } else {
        show = 1;
    }
    if (show) {
        list->string_00[slot] = InterfaceMessage(*(int32_t *)(info + 216), msg, 0);
        list->checksum_8c[slot] = TextComputeChecksum(msg);
    }
}

/* iPickupHandleMatchedWeaponID: SF3 port (relocation-masked match). Returns the
 * associated weapon when the player already owns it. */
int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon)
{
#ifdef SF_PS1_MATCHING
#define PICKUP_REGISTER(name) __asm__(name)
#else
#define PICKUP_REGISTER(name)
#endif
    typedef struct SfWeaponMatchView {
        uint8_t pad_00[12];
        uint8_t pickupAmmo_0c;
        uint8_t pad_0d[3];
        uint32_t flags_10;
        uint8_t pad_14[16];
    } SfWeaponMatchView;
    extern SfWeaponMatchView gWeaponInfo[];
    register int32_t original PICKUP_REGISTER("$7") = weapon;
    register int32_t ammo PICKUP_REGISTER("$5");

    if (gWeaponInfo[original].pickupAmmo_0c != 0) {
        register uint32_t flags PICKUP_REGISTER("$2") = gWeaponInfo[original].flags_10;
        ammo = flags >> 8;
#ifdef SF_PS1_MATCHING
        /* Keep the original ID and both stages of the six-bit lookup live together. */
        __asm__("" : : "r"(ammo), "r"(flags), "r"(original));
#endif
        ammo &= 0x3F;
    } else {
        ammo = 0;
    }

    if (!((gWeaponInfo[original].flags_10 >> 6) & 1) && ammo != 0) {
        uint32_t *bits = (uint32_t *)(*(uint8_t **)((uint8_t *)(uintptr_t)gGobjArray[id] + 32) + 60);
        int32_t index = ammo;
        uint32_t tag = (uintptr_t)bits & 3;
        int32_t word;
        uint32_t mask;

        if (tag) {
            index = ammo + (tag << 3);
            bits = (uint32_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = index >> 5;
        mask = 1u << (index & 0x1F);
        if (bits[word] & mask)
            return ammo;
    }
    return original;
#undef PICKUP_REGISTER
}

/* PickupObjectIsNotMaxed (SYPHON.MAP; port of SF3 main-b): refuses a pickup the player cannot use - weapon ammo already\n * at maximum, or armour already at 600 - and shows the 'take' message for it. SF2 uses message types 30 (armour) and\n * 34 (taken). gWeaponPickupAmmo (gWeaponInfo+0xC) is the SF3 project's authored name. */
uint8_t PickupObjectIsNotMaxed(int32_t id, int32_t pickupId)
{
    extern int32_t mScriptedCamInUse;
    extern SfWeaponPickupView gWeaponPickupAmmo[];
    extern int32_t iPickupHandleMatchedWeaponID(int32_t id, int32_t weapon);
    extern uint8_t WeaponHasMaxAmmo(uint8_t *gobj, int32_t weapon);
    extern void iPickupObjectTakenMsg(int32_t id, SfAddress msg, int32_t type);
    extern void sf_pickup_complete_notify(uint8_t *, int32_t);
    uint8_t *gobj = (uint8_t *)gGobjArray[id];
    uint8_t *pickup = (uint8_t *)gGobjArray[pickupId];
    uint16_t item;
    uint16_t weapon_;
    SfAddress msg = 0;
    uint8_t result = 1;
    int32_t weapon;
    int32_t match;

    if (mScriptedCamInUse != 0 || *(int16_t *)(*(uint8_t **)(gobj + 24) + 8) <= 0) {
        return 0;
    }
    PickupSetDataIDs(pickup[1], &item, &weapon_);
    weapon = (int16_t)weapon_;
    match = iPickupHandleMatchedWeaponID(id, weapon);
    if (match != 0 && WeaponHasMaxAmmo(gobj, match)) {
        StringTakeObjectMsg(id, &msg, gWeaponPickupAmmo[weapon].ammo_00 * ((gWeaponPickupAmmo[weapon].clips_03 & 7) + 1),
                            gWeaponPickupAmmo[weapon].message_10, 3);
        result = 0;
    }
    if ((int16_t)item == 1 && *(int16_t *)(*(uint8_t **)(gobj + 24) + 6) >= 600) {
        StringTakeObjectMsg(id, &msg, 1, 30, 3);
        result = 0;
    }
    if (result == 0) {
        iPickupObjectTakenMsg(id, msg, 34);
        sf_pickup_complete_notify(pickup, gameObjectsInfo[*(int16_t *)(pickup + 2) * 76 + 42]);
    }
    return result;
}

void iPickupUpdateData(uint8_t *data, int32_t index)
{
    register int32_t previous __asm__("$2") = *(const int32_t *)data;
    int32_t count;
    *(uint32_t *)data = (uint32_t)previous - 1u;
    /* Retain the old count separately from its updated storage. */
    __asm__("" : "=r"(previous) : "0"(previous));
    count = previous;
    if (index < count) {
        uint32_t next = (uint32_t)index + 1u;
        do {
            uint8_t *destination = data + index;
            const uint8_t *source = data + next;
            ((int16_t *)(data + 4))[index] = ((const int16_t *)(data + 4))[next];
            destination[0x36] = source[0x36];
            destination[0x2c] = source[0x2c];
            ((int16_t *)(data + 0x18))[index] =
                ((const int16_t *)(data + 0x18))[next];
            destination[0x40] = source[0x40];
            ++index;
            ++next;
        } while (index < count);
    }
    ((int16_t *)(data + 4))[count] = -1;
    (data + count)[0x36] = 0;
    (data + count)[0x2c] = 0;
    *(uint16_t *)(data + 0x18 + (uint32_t)count * 2) = 0;
    (data + count)[0x40] = 0;
}

uint8_t PickupObjectTake(int32_t id, int32_t fromCrate)
{
#define SHORT_AT(ptr, offset) (*(int16_t *)((uint8_t *)(ptr) + (offset)))
#define PTR_AT(ptr, offset) (*(uint8_t **)((uint8_t *)(ptr) + (offset)))
#define BIND(v) __asm__ ("" : "=r"(v) : "0"(v))
#define HAS_WEAPON(player, weapon) ({ \
    register uint32_t address_ __asm__("$4"); \
    register uint32_t word_ __asm__("$2"); \
    register int32_t bit_ __asm__("$3"); \
    register uint32_t mask_ __asm__("$8"); \
    register uint8_t *inventory_ __asm__("$2") = PTR_AT(player, 32); \
    address_ = (uint32_t)(inventory_ + 60); \
    BIND(address_); \
    word_ = address_ & 3; \
    __asm__ (".set\tnoreorder\n\t" \
             "beq %2,$0,1f\n\tmove %0,%3\n\t" \
             "sll %2,%2,3\n\taddu %0,%3,%2\n\tli %2,-4\n\tand %1,%1,%2\n" \
             "1:\n\t.set\treorder" \
             : "=r"(bit_), "=r"(address_), "=r"(word_) \
             : "r"(weapon), "1"(address_), "2"(word_)); \
    word_ = bit_ >> 5; \
    bit_ &= 31; \
    __asm__ ("" : "=r"(bit_), "=r"(word_) : "0"(bit_), "1"(word_)); \
    word_ = ((uint32_t *)address_)[word_]; \
    __asm__ ("addiu %0,$0,1\n\tsllv %1,%0,%1" \
             : "=r"(mask_), "=r"(bit_) : "1"(bit_), "r"(word_)); \
    word_ & bit_; \
})

    extern int32_t mScriptedCamInUse;
    extern uint8_t pickupMultiplayer[];
    extern uint8_t *volatile pickupPlayer, *volatile pickupOtherPlayer;
    extern uint8_t pickupNpcQueue[], pickupPlayerQueue[];
    extern volatile SfWeaponPickupView gWeaponPickupAmmo[];
    extern int32_t iPickupHandleMatchedWeaponID(int32_t, int32_t);
    extern uint8_t WeaponHasMaxAmmo(uint8_t *, int32_t);
    extern int32_t WeaponAddAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponTransferAmmo(uint8_t *, int32_t, int32_t);
    extern void WeaponAdd(uint8_t *, int32_t, int32_t);
    extern void iPickupObjectTakenMsg(int32_t, const uint8_t *, int32_t);
    extern void PickupItemFromCrateComplete(int32_t, int32_t, int32_t);
    extern void SysExeTickQueueTimer(void (*)(void), uint32_t, uint8_t *);
    extern void iPickupEquipSound(void);
    extern void pickupNotifyNetwork(uint8_t *, int32_t);
    /* The shared call uses a fifth o32 argument already set at sp+16. */
    extern void pickupSendPreparedMessage(int32_t, SfAddress *, int32_t, int32_t)
        __asm__("StringTakeObjectMsg");
    typedef struct {
        uint8_t ammo;
        uint8_t pad0[3];
        uint32_t flags;
        uint8_t pad1[28];
    } PickupWeaponFlags;
    extern volatile PickupWeaponFlags pickupWeaponFlags[] __asm__("gWeaponPickupAmmo");
    struct {
        SfAddress weaponMessage;
        SfAddress armourMessage;
        volatile uint8_t crate;
        uint8_t pad0[7];
        uint8_t *volatile queue;
        uint8_t pad1[4];
        volatile uint8_t gotArmour;
        uint8_t pad2[7];
        uint8_t anyTaken;
        uint8_t pad3[7];
        volatile uint8_t sound;
        uint8_t pad4[7];
    } scratch;
    register int32_t taker __asm__("$18");
    register uint8_t *player __asm__("$19");
    register SfAddress *objects __asm__("$2");
    register int32_t objectOffset __asm__("$3");
    register uint8_t **playerEntry __asm__("$3");
    register int32_t scripted __asm__("$2");
    register int32_t i __asm__("$23");
    register int16_t *fields16 __asm__("$20");
    register uint8_t *fields8 __asm__("$22");

    taker = id;
    BIND(taker);
    objects = gGobjArray;
    BIND(objects);
    __asm__ ("sll %0,%1,2" : "=r"(objectOffset) : "r"(taker), "r"(objects));
    scratch.anyTaken = 0;
    scratch.sound = 0;
    scratch.armourMessage = 0;
    scratch.weaponMessage = 0;
    scratch.crate = fromCrate;
    __asm__ ("addu %0,%1,%2" : "=r"(playerEntry) : "r"(objectOffset), "r"(objects) : "memory");
    scripted = mScriptedCamInUse;
    player = *playerEntry;
    __asm__ ("" : "=r"(scripted), "=r"(player) : "0"(scripted), "1"(player));
    if (scripted || SHORT_AT(PTR_AT(player, 24), 8) <= 0)
        return 0;
    {
        register uint8_t *data __asm__("$8");
        register int32_t actor __asm__("$2") = SHORT_AT(pickupPlayer, 2);
        /* Fall back to the NPC queue except for either local player. The
         * second player's queue is 2,744 bytes past the NPC queue. */
        __asm__ (".set\tnoreorder\n\tbeq %3,%0,1f\n\tnop\n\t"
                 "lui %0,%%hi(pickupMultiplayer)\n\tlbu %0,%%lo(pickupMultiplayer)(%0)\n\tnop\n\t"
                 "beq %0,$0,2f\n\tnop\n\t"
                 "lui %0,%%hi(pickupOtherPlayer)\n\tlw %0,%%lo(pickupOtherPlayer)(%0)\n\tnop\n\tlh %0,2(%0)\n\t"
                 "lui %1,%%hi(pickupNpcQueue)\n\taddiu %1,%1,%%lo(pickupNpcQueue)\n\t"
                 "bne %3,%0,4f\n\tsw %1,%2\n\tj 3f\n\taddiu %1,%1,2744\n"
                 "2:\n\tlui %1,%%hi(pickupNpcQueue)\n\taddiu %1,%1,%%lo(pickupNpcQueue)\n\t"
                 "j 4f\n\tsw %1,%2\n"
                 "1:\n\tlui %1,%%hi(pickupPlayerQueue)\n\taddiu %1,%1,%%lo(pickupPlayerQueue)\n"
                 "3:\n\tsw %1,%2\n4:\n\t.set\treorder"
                 : "=r"(actor), "=r"(data), "=m"(scratch.queue)
                 : "r"(taker), "0"(actor) : "memory");
    }
    {
        register uint8_t *data __asm__("$8") = scratch.queue;
        register int32_t count __asm__("$2");
        register int32_t scaled __asm__("$2");
        BIND(data);
        __asm__ volatile ("lw %0,0(%1)\n\tnop" : "=r"(count) : "r"(data) : "memory");
        __asm__ volatile ("" : "=r"(count) : "0"(count));
        __asm__ ("addiu %0,%1,-1" : "=r"(i) : "r"(count));
        BIND(i);
        if (i < 0)
            goto afterQueue;
        scaled = i * 2;
        BIND(scaled);
        __asm__ ("addu %0,%1,%2" : "=r"(fields16) : "r"(scaled), "r"(data));
        __asm__ ("addu %0,%1,%2" : "=r"(fields8) : "r"(i), "r"(data));
        BIND(fields16);
        BIND(fields8);
    }
    for (; i >= 0; --fields16, --i, --fields8) {
        register int32_t weapon __asm__("$17");
        register int32_t match __asm__("$16");
        register int32_t gotWeapon __asm__("$21");
        register int32_t kind __asm__("$3");
        register int32_t one __asm__("$8");
        register uint32_t didTake __asm__("$2");
        register uint32_t removeStatus __asm__("$2");
        int32_t remove;
        if (!scratch.crate) {
            if (fields8[64])
                continue;
        } else {
            int32_t object = fields16[2];
            if (object != -1 && (*(uint8_t *)gGobjArray[object] & 32))
                continue;
        }
        gotWeapon = 0;
        BIND(gotWeapon);
        {
            register int32_t hasCrate __asm__("$2") = scratch.crate;
            __asm__ ("move %0,$0" : "=r"(remove) : "r"(hasCrate));
            __asm__ (".set\tnoreorder\n\tbne %1,$0,1f\n\tsb $0,%2\n\t"
                     "lbu %1,64(%3)\n\tnop\n\tsltiu %1,%1,1\n\tmove %0,%1\n"
                     "1:\n\t.set\treorder"
                     : "=r"(remove), "=r"(hasCrate), "=m"(scratch.gotArmour)
                     : "r"(fields8), "0"(remove), "1"(hasCrate) : "memory");
        }
        weapon = fields8[44];
        BIND(weapon);
        {
            register int32_t matchActor __asm__("$4");
            __asm__ ("move %0,%1" : "=r"(matchActor) : "r"(taker), "r"(weapon));
            match = iPickupHandleMatchedWeaponID(matchActor, weapon);
        }
        BIND(match);
        if (match) {
            register int32_t amount __asm__("$6");
            register int32_t msg __asm__("$7");
            register int32_t recipient __asm__("$4");
            register SfAddress *message __asm__("$5");
            register int32_t *messageArgs __asm__("$29");
            register int32_t index __asm__("$2");
            if (!HAS_WEAPON(player, match))
                goto addWeapon;
            if (WeaponHasMaxAmmo(player, match))
                goto fullAmmo;
            {
                register uint8_t *addPlayer __asm__("$4") = player;
                register int32_t existing __asm__("$5") = match;
                register int32_t added __asm__("$2");
                register int32_t action __asm__("$2");
                __asm__ ("" : "=r"(addPlayer), "=r"(existing) : "0"(addPlayer), "1"(existing));
                added = WeaponAddAmmo(addPlayer, existing, fields16[12]);
                gotWeapon = 1;
                __asm__ ("move %0,%3\n\taddiu %1,$sp,24\n\tmove %2,%4"
                         : "=r"(recipient), "=r"(message), "=r"(amount)
                         : "r"(taker), "r"(added), "m"(scratch.weaponMessage));
                index = weapon * 36;
                BIND(index);
                msg = ((volatile uint8_t *)gWeaponPickupAmmo)[index + 16];
                action = 2;
                BIND(action);
                __asm__ ("" : "=r"(messageArgs));
                messageArgs[4] = action;
                goto sendMessage;
            }
fullAmmo:
            {
                register int32_t clips __asm__("$6");
                register int32_t rounds __asm__("$3");
                register int32_t times8 __asm__("$2") = weapon * 8;
                register int32_t action __asm__("$2");
                __asm__ ("addu %0,%0,%1\n\tsll %0,%0,2" : "=r"(index)
                         : "r"(weapon), "0"(times8));
                clips = ((volatile uint8_t *)gWeaponPickupAmmo)[index + 3];
                rounds = ((volatile uint8_t *)gWeaponPickupAmmo)[index];
                __asm__ ("" : "=r"(clips), "=r"(rounds) : "0"(clips), "1"(rounds));
                amount = rounds * ((clips & 7) + 1);
                recipient = taker;
                message = &scratch.weaponMessage;
                BIND(amount);
                msg = ((volatile uint8_t *)gWeaponPickupAmmo)[index + 16];
                action = 3;
                BIND(action);
                __asm__ ("" : "=r"(messageArgs) : "r"(amount));
                messageArgs[4] = action;
                goto sendMessage;
            }
addWeapon:
            {
                register int32_t fromWeapon __asm__("$5");
                register uint32_t weaponFlags __asm__("$2");
                register int32_t action __asm__("$8");
                if (!pickupWeaponFlags[match].ammo)
                    goto noTransferSource;
                weaponFlags = pickupWeaponFlags[match].flags;
                BIND(weaponFlags);
                __asm__ ("srl %0,%1,8" : "=r"(fromWeapon) : "r"(weaponFlags));
                fromWeapon &= 63;
                goto transferSourceReady;
noTransferSource:
                fromWeapon = 0;
transferSourceReady:
                BIND(fromWeapon);
                weaponFlags = pickupWeaponFlags[match].flags;
                BIND(weaponFlags);
                gotWeapon = 1;
                if (((weaponFlags >> 6) & 1) && fromWeapon) {
                    if (HAS_WEAPON(player, fromWeapon))
                        WeaponTransferAmmo(player, fromWeapon, match);
                    __asm__ ("addiu %0,$0,1" : "=r"(gotWeapon));
                }
                WeaponAdd(player, match, fields16[12]);
                recipient = taker;
                BIND(recipient);
                index = weapon * 36;
                BIND(index);
                message = &scratch.weaponMessage;
                BIND(message);
                msg = ((volatile uint8_t *)gWeaponPickupAmmo)[index + 16];
                __asm__ ("lh %0,24(%2)\n\taddiu %1,$0,1" : "=r"(amount), "=r"(action)
                         : "r"(fields16), "r"(msg) : "memory");
                __asm__ ("" : "=r"(messageArgs));
                messageArgs[4] = action;
            }
sendMessage:
            pickupSendPreparedMessage(recipient, message, amount, msg);
            iPickupObjectTakenMsg(taker, (const uint8_t *)scratch.weaponMessage, weapon);
        }
        kind = fields8[54];
        BIND(kind);
        one = 1;
        if (!kind)
            goto noArmour;
        BIND(one);
        if (kind == one) {
            if (SHORT_AT(PTR_AT(player, 24), 6) < 600) {
                register int32_t recipient __asm__("$4");
                one = 1;
                BIND(one);
                __asm__ ("move %0,%1" : "=r"(recipient) : "r"(taker), "r"(one));
                scratch.gotArmour = one;
                StringTakeObjectMsg(recipient, &scratch.armourMessage, 1, 30, kind);
                removeStatus = (uint8_t)remove;
                BIND(removeStatus);
                if (removeStatus) {
                    register uint8_t *status __asm__("$4") = PTR_AT(player, 24);
                    register int32_t health __asm__("$2") = SHORT_AT(status, 6);
                    register int32_t armour __asm__("$3");
                    register int32_t max __asm__("$2");
                    register int32_t overMax __asm__("$2");
                    BIND(health);
                    armour = health + 250;
                    BIND(armour);
                    max = 600;
                    BIND(max);
                    overMax = max < armour;
                    BIND(overMax);
                    if (overMax)
                        armour = 600;
                    SHORT_AT(status, 6) = armour;
                } else {
                    SHORT_AT(PTR_AT(player, 24), 6) = 600;
                }
            } else {
                register int32_t recipient __asm__("$4");
                register int32_t action __asm__("$2") = 3;
                __asm__ ("sw %1,16($sp)\n\tmove %0,%2" : "=r"(recipient)
                         : "r"(action), "r"(taker) : "memory");
                pickupSendPreparedMessage(recipient, &scratch.armourMessage, 1, 30);
            }
            iPickupObjectTakenMsg(taker, (const uint8_t *)scratch.armourMessage, 34);
        }
noArmour:
        didTake = (uint8_t)gotWeapon;
        BIND(didTake);
        if (didTake || scratch.gotArmour) {
            if (scratch.crate) {
                int32_t object = fields16[2];
                if (object != -1)
                    PickupItemFromCrateComplete(taker, object, gameObjectsInfo[object * 76 + 42]);
            }
            one = 1;
            BIND(one);
            removeStatus = (uint8_t)remove;
            BIND(removeStatus);
            scratch.anyTaken = one;
            if (!removeStatus)
                continue;
            scratch.sound = one;
        }
        removeStatus = (uint8_t)remove;
        BIND(removeStatus);
        if (removeStatus)
            iPickupUpdateData(scratch.queue, i);
    }
afterQueue:
    if (scratch.sound) {
        SysExeTickQueueTimer(iPickupEquipSound, 1, player);
        if (pickupMultiplayer[0])
            pickupNotifyNetwork(player, 8);
    }
    {
        register uint8_t result __asm__("$8") = scratch.anyTaken;
        __asm__ ("" : : "r"(result), "m"(scratch.anyTaken));
        return result;
    }
#undef BIND
#undef HAS_WEAPON
#undef PTR_AT
#undef SHORT_AT
}

extern uint32_t sf_use_object_interaction_callback_word;
uint32_t UseSetLevSpecObjCallback(uint32_t callback_word)
{
    uint32_t previous = sf_use_object_interaction_callback_word;
    sf_use_object_interaction_callback_word = callback_word;
    return previous;
}

uint32_t IsWideDoor(const uint8_t *gobj)
{
    const uint8_t *owner = (const uint8_t *)(uintptr_t)*(const uint32_t *)(gobj + 8);
    const uint8_t *door = (const uint8_t *)(uintptr_t)*(const uint32_t *)(owner + 16);
    uint32_t wide = 0;
    if (*(const int32_t *)(door + 16) - *(const int32_t *)(door + 0) >= 225 ||
        *(const int32_t *)(door + 24) - *(const int32_t *)(door + 8) >= 225)
        wide = 1;
    return wide;
}

void ElevatorDoorSetInfo(int32_t id, int32_t door, int32_t elevator)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ObjectRefMultiSYSPOSTMSG4Ex(int16_t, int16_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);
    int16_t *info;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            info = (int16_t *)sf_elevator_door_info_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                info = (int16_t *)(sf_elevator_door_info_npc + 0xAB8);
        } else
            info = (int16_t *)sf_elevator_door_info_npc;
    } else
        info = (int16_t *)((uint8_t *)gPlayerInfo + 0x528);
    info[0] = door;
    info[1] = elevator;
    if (elevator != -1)
        ObjectRefMultiSYSPOSTMSG4Ex(elevator, id, 18, 3, 0, 0, 0, 0);
}

void ElevatorDoorStopCheck(int32_t id, int32_t door)
{
    extern SfAddress gPlayerInfo[];
    extern uint8_t gMultiPlayerFlag_far[];
    extern uint8_t sf_elevator_door_info_npc[];
    extern void ElevatorDoorSetInfo(int32_t, int32_t, int32_t);
    int16_t *info;
    if (id != *(int16_t *)((uint8_t *)gPlayerInfo[0] + 2)) {
        if (gMultiPlayerFlag_far[0] != 0) {
            info = (int16_t *)sf_elevator_door_info_npc;
            if (id == *(int16_t *)((uint8_t *)gPlayerInfo[0x157] + 2))
                info = (int16_t *)(sf_elevator_door_info_npc + 0xAB8);
        } else
            info = (int16_t *)sf_elevator_door_info_npc;
    } else
        info = (int16_t *)((uint8_t *)gPlayerInfo + 0x528);
    if (info[0] == door) {
        SysPostMessage(0x16, 3, id, info[1], 0, 0, 0, 0);
        ElevatorDoorSetInfo(id, -1, -1);
    }
}

void iPickupAutomaticActionMsgHandler(uint8_t *use, uint8_t *gobj, int32_t arg, int32_t arg3)
{
    typedef struct { int32_t model; uint8_t pad[0x48]; } SfInfo;
    typedef struct { int32_t a; uint8_t *flags; uint8_t pad[0xC]; } SfModelInfo;
    extern uint8_t *gameObjectsInfo_far[];
    extern SfModelInfo *gameObjectsModelInfo_far[];
    extern int32_t iPickupObjectDetermineAmmo(uint8_t *, uint8_t *, int32_t, int32_t, int32_t);
    extern void PickupObjectSet(uint8_t *, int32_t, int32_t, int32_t, int32_t, int32_t);
    extern uint8_t PickupObjectTake(uint8_t *, int32_t);
    extern void iPickupComplete(uint8_t *, int32_t);
    int16_t item, weapon;
    PickupSetDataIDs(gobj[1], (uint16_t *)&item, (uint16_t *)&weapon);
    PickupObjectSet(use, *(int16_t *)(gobj + 2), item, weapon, iPickupObjectDetermineAmmo(use, gobj, 0x47, arg3, weapon), 0);
    if (PickupObjectTake(use, 0)) {
        iPickupComplete(gobj, arg);
        if (*gameObjectsModelInfo_far[0][((SfInfo *)gameObjectsInfo_far[0])[*(int16_t *)(gobj + 2)].model].flags != 0)
            *(uint8_t *)(*(uint8_t **)(gobj + 8) + 8) |= 8;
    } else
        SysPostMessage(9, 4, (uint32_t)use, *(int16_t *)(gobj + 2), 0, 0, 0, 0);
}

/* PICKUPObjDispatch (0x800AC9E0): port of the SF3 pickup object message dispatcher. Callees are
 * SF2's MAP names; three whose recovered.h prototypes differ are bound by asm-label aliases, as
 * are the object tables. SF2 registers the pickup use string with action 0x22 (SF3: 0x28). */
typedef struct { int32_t snd; uint8_t pad4[0x26]; uint8_t kind; uint8_t pad2B[5]; int32_t next; uint8_t pad34[0x16]; int16_t sub; } SfPkXEnt; typedef struct { uint8_t pad0[4]; uint8_t *on; uint8_t pad8[0xC]; } SfPkSnd; typedef struct { uint8_t pad0[8]; uint8_t b8; uint8_t pad9; uint8_t bA; } SfPkSub8; typedef struct { uint8_t pad0[0x108]; int16_t x, y, z; } SfPkBody; typedef struct { union { int32_t w; struct { uint8_t fl; uint8_t b1; int16_t type; } s; } u; uint8_t pad4[4]; SfPkSub8 *p8; SfPkBody *pC; } SfPkObj; typedef struct { uint16_t msg; uint16_t pad2; int32_t a4; int32_t idx; union { int32_t id; int32_t *p; } arg; } SfPkMsg; typedef struct { int32_t vx, vy, vz; } SfPkV3; extern SfPkXEnt *pkInfo __asm__("gameObjectsInfo"); extern SfPkObj **pkGobjs __asm__("gGobjArray"); extern SfPkSnd *pkModel __asm__("gameObjectsModelInfo"); void iPickupAutomaticActionMsgHandler(int32_t a, SfPkObj *o, int32_t k, int32_t s); void CobjAddBulletCollisionBoxGobj(SfPkObj *o, int32_t a, int32_t b, int32_t c); void pkCobjAdd(SfPkObj *o, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("CobjAddCollisionBoxGobj"); void CobjRemoveBulletCollisionBoxGobj(SfPkObj *o); void pkCobjRemove(SfPkObj *o) __asm__("CobjRemoveCollisionBoxGobj"); void ObjectIDGetPosition(int32_t t, SfPkV3 *v); uint8_t UseStringAlreadyInList(int32_t id, int32_t t); void pkPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage"); void PickupObjectAddUseStrings(int32_t id, SfPkObj *o, int32_t s, int32_t b); void UseAddUseString(int32_t id, SfPkObj *o, int32_t n); void ObjectRefMultiSYSPOSTMSG4Ex(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h); void UseRemoveUseString(int32_t id, int32_t t); void PickupObjectTake(int32_t a, int32_t b); void PickupItemFromCrateComplete(int32_t a, int32_t i, int32_t k); void EGSAnimShowDetailDef(SfPkSub8 *p); void PICKUPObjInit(SfPkObj *o, int32_t k, int32_t s); void PICKUPObjDispatch(SfPkMsg *m)
{
    SfPkObj *obj;
    int32_t kind;
    int32_t sub;
    uint8_t fl;
    int32_t id;
    int32_t snd;
    int32_t i;
    SfPkV3 v;
    SfPkV3 pos;
    SfPkBody *b;
    SfPkSub8 *p;
    int32_t msg;

    obj = pkGobjs[m->idx];
    kind = pkInfo[obj->u.s.type].kind;
    sub = pkInfo[obj->u.s.type].sub;
    msg = m->msg;
    if (msg == 9) {
        if ((obj->u.w & 0x24) == 4)
            iPickupAutomaticActionMsgHandler(m->a4, obj, kind, sub);
    } else if (msg == 5) {
        if (*pkModel[pkInfo[m->idx].snd].on != 0 && kind != 0x47) {
            CobjAddBulletCollisionBoxGobj(obj, 1, 0, 0);
            pkCobjAdd(obj, 1, 0, 1, 0);
        }
    } else if (msg == 4) {
        if (*pkModel[pkInfo[m->idx].snd].on != 0 && kind != 0x47) {
            CobjRemoveBulletCollisionBoxGobj(obj);
            pkCobjRemove(obj);
        }
    } else if (msg == 16) {
        fl = obj->u.s.fl;
        if (!(fl & 4)) {
            id = m->arg.id;
            if (!(fl & 0x20)) {
                if (kind != 0x47) {
                    ObjectIDGetPosition(obj->u.s.type, &v);
                    b = pkGobjs[id]->pC;
                    pos.vx = b->x;
                    pos.vy = b->y;
                    pos.vz = b->z;
                    snd = 0x15;
                    if (v.vy < pos.vy + 0x40)
                        snd = 0x14;
                    if (!UseStringAlreadyInList(id, obj->u.s.type)) {
                        obj->u.s.fl |= 4;
                        pkPostMessage(snd, 4, obj->u.s.type, id, 0, 0, 0, 0);
                        if (kind != 0x49) {
                            PickupObjectAddUseStrings(id, obj, sub, obj->u.s.b1);
                        } else {
                            UseAddUseString(id, obj, 0x22);
                            ObjectRefMultiSYSPOSTMSG4Ex(obj->u.s.type, obj->u.s.type, 0x10, 5, id, 0, 0, 0);
                        }
                    }
                } else {
                    obj->u.s.fl = fl | 4;
                    iPickupAutomaticActionMsgHandler(id, obj, kind, sub);
                }
            }
        }
    } else if (msg == 17) {
        fl = obj->u.s.fl;
        if (fl & 4) {
            id = m->arg.id;
            if (kind == 0x47) {
                obj->u.s.fl = fl & 0xFB;
            } else if (UseStringAlreadyInList(id, obj->u.s.type)) {
                obj->u.s.fl &= 0xFB;
                UseRemoveUseString(id, obj->u.s.type);
                pkPostMessage(0x17, 4, obj->u.s.type, id, 0, 0, 0, 0);
                if (kind == 0x49)
                    ObjectRefMultiSYSPOSTMSG4Ex(obj->u.s.type, obj->u.s.type, 0x11, 5, id, 0, 0, 0);
            }
        }
    } else if (msg == 20 || msg == 21) {
        PickupObjectTake(m->a4, 1);
        if (kind == 0x49) {
            i = obj->u.s.type;
            PickupItemFromCrateComplete(m->a4, i, kind);
            while ((i = pkInfo[i].next) != -1) {
                if (!(pkGobjs[i]->u.s.fl & 0x20))
                    PickupItemFromCrateComplete(m->a4, i, pkInfo[i].kind);
            }
        }
        fl = obj->u.s.fl;
        if (fl & 0x20)
            obj->u.s.fl = fl & 0xFB;
    } else if (msg == 39) {
        *m->arg.p = obj->u.s.fl;
    } else if (msg == 40) {
        obj->u.s.fl = *m->arg.p;
        if ((obj->u.s.fl & 0x20) && *pkModel[pkInfo[m->idx].snd].on != 0) {
            p = obj->p8;
            if (p->bA & 8) {
                if (kind != 0x47)
                    EGSAnimShowDetailDef(p);
                else
                    p->b8 |= 8;
            }
        }
    } else if (msg == 2) {
        PICKUPObjInit(obj, kind, sub);
    }
}
