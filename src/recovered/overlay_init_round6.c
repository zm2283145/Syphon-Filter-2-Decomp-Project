#include "sf/recovered.h"

void EFFECTS4ObjInit(uint8_t *gobj)
{
    gobj[0x27] = 0;
    gobj[0x24] &= 0xDF;
}

void VIRTUALObjInit(uint8_t *gobj)
{
    gobj[0x27] = 0;
    gobj[0x24] &= 0xD3;
}

uint8_t PathSetupEX(void *path, uint8_t mode)
{
    extern uint8_t PathSetupInternal(void *path, uint8_t mode, uint32_t with_move_info);
    return PathSetupInternal(path, mode, 1);
}

uint8_t PathSetupEX_NoMoveInfo(void *path, uint8_t mode)
{
    extern uint8_t PathSetupInternal(void *path, uint8_t mode, uint32_t with_move_info);
    return PathSetupInternal(path, mode, 0);
}

SfAddress LevelGetHMDModel(SfAddress hog, SfAddress name, SfAddress output)
{
    extern SfAddress EGSHogGetBlockByName(SfAddress hog, SfAddress name,
                                          SfAddress output);
    return EGSHogGetBlockByName(hog, name, output);
}
