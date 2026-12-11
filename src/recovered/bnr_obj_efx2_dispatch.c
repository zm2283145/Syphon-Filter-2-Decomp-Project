#include "sf/recovered.h"

/* AUTHORED name: OBJ_EFX2.BNR +0x0000; message dispatcher. */
void OBJ_EFX2_0000(uint8_t *message)
{
    extern void OBJ_EFX2_0284(uint8_t *object);
    extern void OBJ_EFX2_0370(uint8_t *object);
    extern void EFFECTS2ObjInit(uint8_t *object, uint32_t mode);
    extern void ObjectSoundBlockLoopStart(int *block, int32_t channel, int32_t sound,
                                          int16_t *object);
    extern void ObjectSoundBlockLoopStop(int *block, uint8_t *object);
    extern void ObjectPlaySong(int32_t type, int32_t id, int32_t channel, int32_t mode,
                               int32_t song, uint8_t *object, int32_t flags);
    extern void ObjectStopSong(int32_t type, int32_t id, int32_t channel, int32_t mode,
                               int32_t song);
    extern int mWaterSndData[];
    uint8_t *object = (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 8)];
    int32_t index = *(int16_t *)(object + 2);
    uint32_t command = *(uint16_t *)message;
    register uintptr_t scaledIndex __asm__("$2") = index * 19;
    register uintptr_t infoBase __asm__("$3") = (uintptr_t)gameObjectsInfo;
    register uint8_t *info __asm__("$2");
    uint32_t type;
    int32_t songID;
    uint8_t flags;

    __asm__ volatile ("" : "=r"(scaledIndex) : "0"(scaledIndex), "r"(infoBase));
    info = (uint8_t *)((scaledIndex << 2) + infoBase);
    type = info[0x2a];
    songID = *(int16_t *)(info + 0x4a);

    if (command == 9) {
        if (type == 82)
            OBJ_EFX2_0284(object);
        else if (type == 83 && (object[0] & 2))
            OBJ_EFX2_0370(object);
    } else if (command == 5) {
        flags = object[0] | 0x40;
        object[0] = flags;
        if (type == 82)
            ObjectPlaySong(82, songID, 1, 0, 13, object, 0);
        else if (type == 83 && (flags & 2))
            ObjectSoundBlockLoopStart(mWaterSndData, 0, 49, (int16_t *)object);
        else
            return;
        goto show;
    } else if (command == 4) {
        flags = object[0];
        object[0] = flags & 0xbf;
        if (type == 82) {
            register int32_t kind __asm__("$4") = 82;
            register int32_t id __asm__("$5") = songID;
            register int32_t channel __asm__("$6") = 1;
            register int32_t mode __asm__("$7") = 0;
            __asm__ volatile ("" : "=r"(kind), "=r"(id), "=r"(channel), "=r"(mode)
                                  : "0"(kind), "1"(id), "2"(channel), "3"(mode));
            ObjectStopSong(kind, id, channel, mode, 13);
        } else if (type == 83) {
            if (flags & 2)
                ObjectSoundBlockLoopStop(mWaterSndData, object);
        } else
            return;
        object[0x24] &= 0xbf;
    } else if (command == 16 || command == 18) {
        if (type == 83) {
            flags = object[0];
            if (!(flags & 2)) {
                flags |= 2;
                object[0] = flags;
                if (flags & 0x40) {
                    ObjectSoundBlockLoopStart(mWaterSndData, 0, 49, (int16_t *)object);
                    OBJ_EFX2_0370(object);
                }
show:
                object[0x24] |= 0x40;
            }
        }
    } else if (command == 39) {
        if (type == 83)
            **(uint32_t **)(message + 12) = object[0];
    } else if (command == 40) {
        if (type == 83)
            object[0] = **(uint32_t **)(message + 12);
    } else if (command == 2) {
        EFFECTS2ObjInit(object, type);
    }
}
