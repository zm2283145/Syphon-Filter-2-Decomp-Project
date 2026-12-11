#include "sf/recovered.h"

int32_t iInterfaceThreatSetLevel(uint8_t *entry)
{
    extern uint8_t *gPlayerInfo;
    extern uint8_t *D_8012AAD0;
    extern uint32_t iFadeColor(uint32_t color, uint32_t target);
    uint8_t *object = *(uint8_t **)entry;
    int32_t id = *(int16_t *)(object + 2);
    int32_t kind = gameObjectsInfo[id * 76 + 42];
    int32_t level = 0;
    int32_t target;
    uint8_t *record;

    if (object[39] & 0x10)
        goto unavailable;
    if (object[38] != 2) {
        register int32_t objectKind __asm__("$3") = kind;
        __asm__("" : "=r"(objectKind) : "0"(objectKind));
        if (objectKind != 24)
            goto color;
    }
    target = **(int16_t **)(object + 20);
    if (target == *(int16_t *)(gPlayerInfo + 2))
        goto target_level;
    if (!gMultiPlayerFlag)
        goto color;
    if (target != *(int16_t *)(D_8012AAD0 + 2))
        goto color;
target_level:
    record = *(uint8_t * volatile *)(object + 20);
    level = *(int32_t *)(record + 232) & 0xffff3fff;
    if ((uint32_t)level > 4096)
        level = (level > 4096) << 12;
    goto color;
unavailable:
    level = -1;
color:
    *(int32_t *)(entry + 4) = level;
    if (level < 0) {
        level = 0xfa6464;
    } else if (level < 1363) {
        level *= 768;
        level /= 4096;
        level = 0xff00 | (uint8_t)level;
    } else if (level < 2727) {
        level = (level - 1363) * 768;
        level /= 4096;
        level = 0xff | ((uint8_t)~level << 8);
    } else {
        level = 0xff;
    }
    *(uint32_t *)(entry + 20) = iFadeColor(*(uint32_t *)(entry + 20), level) | 0x28000000;
    return *(int32_t *)(entry + 4);
}
