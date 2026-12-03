#include "sf/recovered.h"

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
