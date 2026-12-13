#include "sf/recovered.h"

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
