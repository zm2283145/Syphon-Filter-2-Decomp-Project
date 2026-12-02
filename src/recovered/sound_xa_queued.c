#include "sf/recovered.h"

extern int32_t sf_xa_queue_word;

int32_t SysSoundIsXAQueued(void)
{
    return sf_xa_queue_word == -3;
}
