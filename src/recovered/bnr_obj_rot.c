#include "sf/recovered.h"

/* Message dispatcher at OBJ_ROT.BNR +0x0000; the MAP labels only the module. */

void OBJ_ROT_0000(uint8_t *input)
{
    typedef struct {
        int32_t x, y, z;
        uint32_t : 32;
    } Rotation;
    extern int32_t CobjAddBulletCollisionBoxGobj(SfAddress, uint8_t, SfAddress, uint8_t);
    extern int32_t CobjRemoveBulletCollisionBoxGobj(uint8_t *);
    extern int MovementAddGobj(char *);
    extern int MovementRemoveGobj(void *);
    extern int MovementCalculateApproachSpeed(uint8_t *, uint8_t *, uint32_t);
    extern void snd_SetSoundPitchBend(uint8_t *, int32_t, int16_t);
    extern int32_t snd_GetSoundPitch(uint8_t *, int32_t, int32_t);
    extern void snd_SetSoundPitch(uint8_t *, int32_t, int32_t);
    extern void ObjectSoundBlockLoopStart(int *, int, int, short *);
    extern void ObjectSoundBlockLoopStop(int *, uint8_t *);
    extern int16_t SysPlaySong(int32_t, int32_t, int32_t, int32_t *);
    extern void SysStopSong(int32_t, int32_t);
    extern void DamageGOBJDestroy(uint8_t *, uint8_t *, int16_t);
    extern void ROTATINGObjInit(uint8_t *, int32_t);
    extern uint8_t *gPlayerInfo[];
    extern uint8_t *volatile rotationBank0 __asm__("mSndBankList");
    extern volatile int gRotationPitch_8011F710;
    extern int16_t rotatingLevelIndex __asm__("sf2_level_index");
    extern int mVehicleSndData[];
    extern int rotLoopSound_80113E00[];
    register uint8_t *msg __asm__("$6") = input;
    register SfAddress *objects __asm__("$4") = gGobjArray;
    register uint8_t *gobj __asm__("$16") =
        (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 8)];
    register int32_t id __asm__("$3") = *(int16_t *)(gobj + 2);
    register uintptr_t tableOffset __asm__("$2") = id * 76;
    register uintptr_t table __asm__("$3") = (uintptr_t)gameObjectsInfo;
    register uint8_t *info __asm__("$5") = (uint8_t *)(tableOffset + table);
    register uint32_t updateMessage __asm__("$2") = 9;
    register uint32_t type __asm__("$3") = *(uint16_t *)msg;
    register uint32_t kind __asm__("$17") = info[42];
    Rotation rotation;

#define OBJECT_INFO ((uintptr_t)(*(int16_t *)(gobj + 2) * 76) + (uintptr_t)gameObjectsInfo)
#define LINKED_ID (*(int32_t *)(OBJECT_INFO + 48))
#define OBJECT_HEALTH(obj) (*(int16_t *)(*(uint8_t **)((obj) + 24) + 8))
    if (type == updateMessage) {
        register int32_t linkedId __asm__("$18") = *(int32_t *)(info + 48);
        register uint8_t *player __asm__("$19");
        register uint8_t *bank __asm__("$17");
        register uint32_t tracker __asm__("$20");
        register int32_t pitch __asm__("$16");
        register int32_t speed __asm__("$2");
        register uint8_t *target __asm__("$4");
        register uint8_t *playerArg __asm__("$5");
        register uint8_t *movement __asm__("$2");
        register uint32_t classId __asm__("$2");
        register uint32_t useTracker __asm__("$2");
        register int32_t doppler __asm__("$2");
        register int32_t rotationSpeed __asm__("$4");
        register int32_t product __asm__("$3");
        register SfAddress *targetSlots __asm__("$3");
        register uintptr_t targetOffset __asm__("$2");
        register uint8_t *bankArg __asm__("$4");
        register int32_t songArg __asm__("$5");
        register int32_t voiceArg __asm__("$6");
        if (linkedId == -1)
            return;
        player = gPlayerInfo[0];
        rotationSpeed = gRotationPitch_8011F710;
        movement = *(uint8_t *volatile *)(player + 32);
        bank = rotationBank0;
        movement = *(uint8_t *volatile *)(movement + 220);
        product = (int32_t)(32767u * (uint32_t)rotationSpeed);
        classId = *(int32_t *)(movement + 472);
        useTracker = classId == 18;
        __asm__ volatile ("" : : "r" (useTracker));
        tracker = useTracker;
        pitch = (int16_t)(product / 128);
        snd_SetSoundPitchBend(bank, 42, pitch);
        snd_SetSoundPitchBend(bank, 43, pitch);
        snd_SetSoundPitchBend(bank, 44, pitch);
        targetSlots = gGobjArray;
        targetOffset = linkedId * 4;
        target = *(uint8_t **)(targetOffset + (uintptr_t)targetSlots);
        playerArg = player;
        if ((target[0] & 0x40) || rotatingLevelIndex != 4)
            speed = MovementCalculateApproachSpeed(target, playerArg, tracker);
        else
            speed = 0;
        doppler = snd_GetDopplerPitchMod(GameVelocityToMilesPerHour(speed));
        bankArg = bank;
        songArg = 42;
        voiceArg = -1;
        __asm__ volatile ("" : "=r" (doppler) : "0" (doppler), "r" (bankArg),
                          "r" (songArg), "r" (voiceArg));
        pitch = doppler;
        snd_SetSoundPitch(bank, 42, snd_GetSoundPitch(bankArg, songArg, voiceArg) + pitch);
        snd_SetSoundPitch(bank, 43, snd_GetSoundPitch(bank, 43, -1) + pitch);
        snd_SetSoundPitch(bank, 44, snd_GetSoundPitch(bank, 44, -1) + pitch);
    } else if (type == 5) {
        if (gobj[0] & 0x40)
            return;
        CobjAddBulletCollisionBoxGobj((SfAddress)(uintptr_t)gobj, 1, 0, 0);
        if (!(gobj[0] & 1))
            CobjAddCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj, 1, 0, 1, 1);
        MovementAddGobj((char *)gobj);
        if (kind == 25) {
            rotation.y = 0;
            rotation.x = 0;
            rotation.z = 0x29F49F;
            if (LINKED_ID == -1)
                ObjectSoundBlockLoopStart(rotLoopSound_80113E00, 0, 64, (short *)gobj);
            else
                ObjectSoundBlockLoopStart(mVehicleSndData, 0, 42, (short *)gobj);
        } else {
            rotation.z = 0;
            rotation.x = 0;
            rotation.y = 0x29F49F;
            ObjectSoundBlockLoopStart(mVehicleSndData, 0, 42, (short *)gobj);
            SysPlaySong(0, 43, (int32_t)(uintptr_t)gobj, 0);
            SysPlaySong(0, 44, (int32_t)(uintptr_t)gobj, 0);
            gobj[36] |= 0x40;
        }
        *(Rotation *)(*(uint8_t **)(gobj + 12) + 224) = rotation;
        gobj[0] = (gobj[0] | 0x40) & ~0x80;
    } else if (type == 4) {
        if (!(gobj[0] & 0x40))
            return;
        CobjRemoveBulletCollisionBoxGobj(gobj);
        if (!(gobj[0] & 1))
            CobjRemoveCollisionBoxGobj((SfCollisionBoxOwner12 *)gobj);
        MovementRemoveGobj(gobj);
        if (kind == 25) {
            register int32_t objectId __asm__("$3") = *(int16_t *)(gobj + 2);
            register uintptr_t offset __asm__("$2") = objectId * 76;
            register uintptr_t metadata __asm__("$3") = (uintptr_t)gameObjectsInfo;
            register uintptr_t address __asm__("$2") = offset + metadata;
            register int32_t linkedId __asm__("$3") = *(int32_t *)(address + 48);
            register int32_t absent __asm__("$2") = -1;
            register int *sounds __asm__("$4");
            __asm__ volatile ("" : "=r" (linkedId) : "0" (linkedId), "r" (absent) : "$4");
            sounds = mVehicleSndData;
            if (linkedId == absent)
                sounds = rotLoopSound_80113E00;
            ObjectSoundBlockLoopStop(sounds, gobj);
        } else {
            ObjectSoundBlockLoopStop(mVehicleSndData, gobj);
            SysStopSong(0, 43);
            SysStopSong(0, 44);
            gobj[36] &= ~0x40;
        }
        gobj[0] &= ~0x40;
    } else if (type == 24) {
        uint8_t *other = (uint8_t *)(uintptr_t)objects[*(int32_t *)(msg + 4)];
        if (OBJECT_HEALTH(other) > 0)
            DamageGOBJDestroy(other, gobj, 18);
    } else if (type == 12) {
        int32_t link;
        register uint32_t flags __asm__("$5");
        register uint32_t newFlags __asm__("$2");
        if (OBJECT_HEALTH(gobj) > 0)
            return;
        flags = gobj[0];
        if (flags & 0x80)
            return;
        newFlags = flags | 0x80;
        gobj[0] = newFlags;
        link = LINKED_ID;
        if (link != -1) {
            uint8_t *other = (uint8_t *)(uintptr_t)gGobjArray[link];
            if (OBJECT_HEALTH(other) > 0) {
                uint8_t *source = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(msg + 4)];
                DamageGOBJDestroy(other, source, 16);
            }
            if (kind == 25) {
                if (gobj[0] & 0x40)
                    ObjectSoundBlockLoopStop(mVehicleSndData, gobj);
            } else if (gobj[0] & 0x40) {
                ObjectSoundBlockLoopStop(mVehicleSndData, gobj);
                SysStopSong(0, 43);
                SysStopSong(0, 44);
                gobj[36] &= ~0x40;
            }
        }
        gobj[39] |= 2;
    } else if (type == 40) {
        if (OBJECT_HEALTH(gobj) <= 0) {
            uint8_t flags = gobj[0] | 0x80;
            uint8_t collision = gobj[39] | 2;
            gobj[0] = flags;
            gobj[39] = collision;
        }
    } else if (type == 2) {
        ROTATINGObjInit(gobj, kind);
    }
#undef OBJECT_HEALTH
#undef LINKED_ID
#undef OBJECT_INFO
}
