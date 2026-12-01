#include "sf/recovered.h"

void SysScriptEvent(const SfSystemMessageView *message)
{
    uint32_t event = message->event;
    ScriptEvent(event >> 16, event & 0xffffu);
}
