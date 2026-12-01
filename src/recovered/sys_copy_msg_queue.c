#include "sf/recovered.h"

void SysCopyMsgQueue(uint8_t *input, uint8_t *output)
{
    uint32_t copied = 0;
    int32_t priority = 0;
    int32_t count = ((SfSystemMessageQueueView *)input)->count;
    int32_t index;

    for (; priority < 5; priority++) {
        if (!count)
            break;
        for (index = 0; index < count; index++) {
            SfSystemMessageCursorView *message =
                (SfSystemMessageCursorView *)(input + (uint32_t)index * 28u);
            uint16_t type;
            if (message->priority != priority)
                continue;
            type = message->type;
            if (!type)
                continue;
            if (gInEOLState && (type == 9 || type == 15))
                continue;
            EGSMiscMemcpy(output + 4 + copied++ * 28u,
                          input + 4 + (uint32_t)index * 28u, 7);
            message->type = 0;
        }
    }
    ((SfSystemMessageQueueView *)input)->count = 0;
    ((SfSystemMessageQueueView *)output)->count = (int32_t)copied;
}
