#include "sf/recovered.h"

/* AUTHORED name: OBJ_ELEF.BNR +0x0000; elevator message dispatcher. */
void OBJ_ELEF_0000(uint8_t *packet)
{
    extern void OBJ_ELEF_034C(int32_t source, int32_t id, uint8_t open);
    extern void OBJ_ELEF_04B0(int32_t id);
    extern void OBJ_ELEF_0594(uint8_t *object, int32_t kind, int32_t song);
    extern void ElevatorDoorSetInfo(SfAddress door, SfAddress info, int32_t id);
    extern void UseLockedStringMsg(int32_t source, int32_t id, int32_t kind);
    extern void SysExeTickQueueTimer(void *callback, int32_t delay, int32_t data);
    extern void ObjectTeleportPlayer(uint8_t *object, int32_t id, int32_t sector, uint8_t flag);
    extern uint8_t ObjectMatchTwoToRefID(int32_t ref, int32_t kind, int32_t *id,
                                         int16_t *other, int32_t flag);
    extern uint8_t *ObjectMatchToRefIDByCatID(int32_t ref, int32_t category);
    extern void ObjectIDGetPosition(int32_t id, SfOffset4 *position);
    extern void movementExecuteResetFunction_ByXZLookAtPoint(void *callback, uint8_t *object,
                                                             void *origin, SfOffset4 *point,
                                                             int32_t speed);
    extern void MovementGobjRequestTeleport(int32_t object, int32_t *request);
    extern void JoystickCameraRequestCutToBehind(uint8_t *object);
    extern void ELEVATORObjInit(uint8_t *object, int32_t unusedKind);
    extern uint8_t **gPlayerCameraF8;
    register uint8_t *message __asm__("$17") = packet;
    register int32_t idValue __asm__("$7") = *(int32_t *)(message + 8);
    register SfAddress *objects __asm__("$4") = (SfAddress *)gGobjArray;
    register uint8_t *infoBase __asm__("$3") = gameObjectsInfo;
    register uint8_t *object __asm__("$16");
    register uint8_t *info __asm__("$5");
    register uint32_t kind __asm__("$6");
    register uint32_t command __asm__("$3");
    register int32_t value __asm__("$18");
    register uint32_t flags __asm__("$3");
    register uint32_t mask __asm__("$2");
    struct { int32_t id; int16_t other; SfOffset4 point; } args;
    SfAddress *objectSlot;

    __asm__ volatile ("" : "=r"(idValue), "=r"(objects), "=r"(infoBase)
                         : "0"(idValue), "1"(objects), "2"(infoBase));
    objectSlot = (SfAddress *)((uint32_t)idValue * sizeof(*objects) + (uintptr_t)objects);
    mask = (uint32_t)idValue * 19;
    __asm__ volatile ("" : "=r"(mask), "=r"(objectSlot) : "0"(mask), "1"(objectSlot));
    info = (uint8_t *)(mask * 4 + (uintptr_t)infoBase);
    args.id = idValue;
    object = (uint8_t *)(uintptr_t)*objectSlot;
    kind = info[0x2a];
    command = *(uint16_t *)message;
    value = *(int16_t *)(info + 0x4a);

    if (command == 33) {
        flags = object[0];
        if (!(flags & 0x10)) {
            if (flags & 8)
                return;
            mask = flags & 0x20;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            if (mask)
                return;
            value = *(int32_t *)(info + 0x30);
            mask = (uint32_t)-1;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            if ((uint32_t)value == mask)
                return;
            mask = 0;
            OBJ_ELEF_034C(*(int32_t *)(message + 4), idValue, (uint8_t)mask);
            object[0] |= 0x20;
            ElevatorDoorSetInfo(*(SfAddress *)(message + 4), value, args.id);
        } else {
            UseLockedStringMsg(*(int32_t *)(message + 4), idValue, kind);
        }
    } else if (command == 22) {
        flags = object[0];
        if (!(flags & 8)) {
            uint8_t *paired;
            register int32_t ref __asm__("$4");
            register int32_t idArg __asm__("$6");
            register int32_t newId __asm__("$3");
            register uint8_t *newInfo __asm__("$3");
            register uint8_t *songObject __asm__("$4") = 0;
            register int32_t songKind __asm__("$5") = kind;
            register int32_t songValue __asm__("$6") = value;

            /* Keep argument setup ahead of the flag update in GCC's native schedule. */
            __asm__ ("" : "=r"(flags) : "0"(flags), "r"(songObject), "r"(songKind), "r"(songValue));
            mask = flags | 8;
            __asm__ ("" : "=r"(mask) : "0"(mask));
            object[0] = mask;
            OBJ_ELEF_0594(songObject, songKind, songValue);
            idArg = args.id;
            *(SfAddress *)(object + 4) = *(SfAddress *)(message + 4);
            SysExeTickQueueTimer(OBJ_ELEF_04B0, value, idArg);
            ObjectTeleportPlayer((uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 4)], args.id,
                                 *(int16_t *)(*gPlayerCameraF8 + 0x1a0), 0);
            newId = args.id;
            __asm__ volatile ("" : "=r"(newId) : "0"(newId));
            mask = (uint32_t)newId * 19;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            newInfo = (uint8_t *)(mask * 4 + (uintptr_t)gameObjectsInfo);
            __asm__ volatile ("" : "=r"(newInfo) : "0"(newInfo));
            ref = *(int32_t *)(newInfo + 0x30);
            if (ref != -1 && ObjectMatchTwoToRefID(ref, newInfo[0x2a], &args.id, &args.other, 0)) {
                paired = ObjectMatchToRefIDByCatID(args.other, 13);
                if (paired) {
                    register SfOffset4 *point __asm__("$16") = &args.point;
                    __asm__ volatile ("" : "=r"(point) : "0"(point));
                    ObjectIDGetPosition(*(int16_t *)(paired + 2), point);
                    movementExecuteResetFunction_ByXZLookAtPoint(
                        MovementGobjRequestTeleport,
                        (uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 4)], 0, point, 0);
                }
            }
            JoystickCameraRequestCutToBehind((uint8_t *)(uintptr_t)gGobjArray[*(int32_t *)(message + 4)]);
            SysPostMessage(35, 3, args.id, *(int32_t *)(message + 4), 0, 0, 0, 0);
        } else {
            mask = flags & 0xd7;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            object[0] = mask;
            OBJ_ELEF_034C(*(int32_t *)(message + 4), args.id, 1);
            SysPostMessage(1, 2, 0xffff, 0xffff, (uint16_t)args.id | 0xa0000, 0, 0, 0);
        }
    } else if (command == 47) {
        flags = object[0];
        if (!(flags & 0x10)) {
            mask = flags | 0x10;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            object[0] = mask;
        }
    } else if (command == 25) {
        flags = object[0];
        if (flags & 0x10) {
            mask = flags & 0xef;
            __asm__ volatile ("" : "=r"(mask) : "0"(mask));
            object[0] = mask;
        }
    } else if (command == 39) {
        **(uint16_t **)(message + 16) = object[0];
    } else if (command == 40) {
        object[0] = **(uint16_t **)(message + 16);
    } else if (command == 2) {
        ELEVATORObjInit(object, kind);
    }
}
