#include "sf/recovered.h"

void GSActivateGameObject(const uint8_t *object)
{
    SHReq(*(const int16_t *)(object + 2), 1);
}

void GSDeactivateGameObject(const uint8_t *object)
{
    if (!(object[39] & 1)) {
        SHReq(*(const int16_t *)(object + 2), 0);
    }
}
