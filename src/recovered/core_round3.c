#include "sf/recovered.h"

/* Partial views of retail fields; these are not original structure layouts. */

void EGSCameraSetReferenceAnim(uint8_t *camera, const uint32_t *animation)
{
    uint32_t initial_frame;
    *(uint32_t *)(camera + 0x134) = 1;
    *(uint32_t *)(camera + 0x9c) = (uint32_t)(uintptr_t)animation;
    *(uint32_t *)(camera + 0x138) = (uint32_t)(uintptr_t)(camera + 0xf8);
    *(uint32_t *)(camera + 0x104) = 0;
    initial_frame = animation[6];
    *(uint32_t *)(camera + 0xf8) = (uint32_t)(uintptr_t)animation;
    *(uint32_t *)(camera + 0xfc) = initial_frame;
}

void GameCameraCurrentModeGetDefaultDistance(uint8_t *camera, uint32_t *output)
{
    uint32_t mode = *(uint32_t *)(camera + 0x134);
    uint8_t *mode_data = camera;
    uint32_t setting;
    mode_data += mode * 60;
    setting = *(uint32_t *)(mode_data + 0xe60);
    camera += setting * 224;
    *output = *(uint32_t *)(camera + 0x164);
}

void GameCameraCurrentModeGetDefaultPitchAngle(uint8_t *camera, uint32_t *output)
{
    uint32_t mode = *(uint32_t *)(camera + 0x134);
    uint8_t *mode_data = camera;
    uint32_t setting;
    mode_data += mode * 60;
    setting = *(uint32_t *)(mode_data + 0xe60);
    camera += setting * 224;
    *output = *(uint32_t *)(camera + 0x154);
}

void ObjectSpecialLightDataInit(uint32_t *block, uint32_t a1, uint32_t a2, uint32_t a3)
{
    int32_t i;
    uint32_t fill;
    block[0] = 0;
    fill = (uint32_t)-1;
    for (i = 11; i >= 0; --i)
        block[1 + i] = fill;
    block[13] = (uint32_t)-1;
    block[14] = a1;
    block[15] = a2;
    block[16] = a3;
}

uint32_t iCASRequest(uint8_t *queue, uint32_t request)
{
    uint32_t current = queue[0];
    uint32_t slot = (uint8_t)current;
    if (slot < queue[1]) {
        uint32_t next = current + 1;
        uint32_t base = *(uint32_t *)(queue + 4);
        queue[0] = (uint8_t)next;
        *(uint32_t *)(uintptr_t)(base + slot * 4) = request;
    }
    return 1;
}

void iMovementInfoInitPathInfo(uint32_t *movement)
{
    movement[0x124 / 4] = 0;
    movement[0x128 / 4] = 0;
    movement[0x12c / 4] = 0;
    movement[0x130 / 4] = 0;
    movement[0x134 / 4] = 0;
    movement[0x138 / 4] = 0;
    movement[0x140 / 4] = 0;
    movement[0x144 / 4] = 0;
    movement[0x148 / 4] = 0;
    movement[0x14c / 4] = 0;
}
