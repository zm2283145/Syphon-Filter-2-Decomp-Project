#include "sf/recovered.h"

void SysPostMessage(uint8_t type, uint8_t priority, uint32_t first,
                    uint32_t second, uint32_t argument0, uint32_t argument1,
                    uint32_t argument2, uint32_t argument3)
{
    SfSystemMessageSlotView *message;
    int32_t count, index;

    if (!type || ((SfSystemMessageQueueView *)sysMsgQueue)->count >= 100)
        return;
    count = ((SfSystemMessageQueueView *)sysMsgQueue)->count;
    message = (SfSystemMessageSlotView *)(sysMsgQueue + 4 + (uint32_t)count * 28u);
    message->argument0 = argument0;
    message->argument1 = argument1;
    message->argument2 = argument2;
    message->argument3 = argument3;
    if (first == 0xffffu) {
        if (sysTable[type].prepare)
            sysTable[type].prepare(message, argument0, argument1,
                                   argument2, argument3);
    } else if (first == 0xfffeu) {
        SfSystemDispatchView *entry =
            (SfSystemDispatchView *)(uintptr_t)(type * 12u +
                ((SfSystemTablePointerView *)sf2_level_index)->table);
        if (entry->prepare)
            entry->prepare(message, argument0, argument1, argument2, argument3);
    }
    if (priority == 5) {
        if (second == 0xffffu) {
            message->argument0 = argument0;
            sysTable[type].dispatch(message);
        } else if (second == 0xfffeu) {
            ((SfSystemDispatchView *)(uintptr_t)
                ((SfSystemTablePointerView *)sf2_level_index)->table)
                [type].dispatch(message);
        } else {
            uint32_t kind = gameObjectsInfo[second * 76u + 42u];
            SfAddress object = gGobjArray[second];
            SfSystemMessageObjectDispatch dispatch = gDispatchFunctions[kind];
            SfSystemMessageSlotView local;
            local.type = type;
            local.priority = priority;
            local.first = first;
            local.second = second;
            local.argument0 = argument0;
            local.argument1 = argument1;
            local.argument2 = argument2;
            local.argument3 = argument3;
            if (dispatch)
                dispatch(&local, 0, object, kind);
        }
    } else {
        for (index = 0; index < ((SfSystemMessageQueueView *)sysMsgQueue)->count; index++) {
            if (sf2_sys_messages[index].type == type &&
                sf2_sys_messages[index].first == first &&
                sf2_sys_messages[index].second == second &&
                second != 0xfffeu && second != 0xffffu)
                return;
        }
        message->type = type;
        message->priority = priority;
        message->first = first;
        message->second = second;
        message->argument0 = argument0;
        ((SfSystemMessageQueueView *)sysMsgQueue)->count =
            (int32_t)((uint32_t)((SfSystemMessageQueueView *)sysMsgQueue)->count + 1u);
    }
}
