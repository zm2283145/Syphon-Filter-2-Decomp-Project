#include "sf/recovered.h"

#include "sf/recovered.h"

/* JoystickInfoReset: SYPHON.MAP name. Restores player 'player''s joystick info to defaults: button table from gJoyMap,
 * mJoyBtnInfo slot, default mode, direction-input / virtual-stick / camtroller tables and cleared state. */
void JoystickInfoReset(int player)
{
    typedef struct { uint8_t *gobj; uint8_t pad[216]; uint8_t *joy; uint8_t pad2[1148]; } PlayerRec;
    typedef struct { int map[9]; } JoyMap;
    typedef struct {
        uint32_t b0 : 1; uint32_t b1 : 1; uint32_t b2 : 1; uint32_t b3 : 1;
        uint32_t b4 : 1; uint32_t b5 : 1; uint32_t b6 : 1; uint32_t rest : 25;
    } JoyFlags;
    extern PlayerRec gPlayerInfo_r[] __asm__("gPlayerInfo");
    extern JoyMap gJoyMap[];
    extern uint8_t mJoyBtnInfo[];
    extern uint8_t mJoystickDirInput[];
    extern uint8_t mJoystickDirInputToVirtualStickMaps[];
    extern uint8_t mJoystickMap_DirInputMapType_To_RotationMode[];
    extern uint8_t mJoystickCamtrollerModeMaps[];
    extern void JoystickSetMode(uint8_t *info, int mode);
    extern void iJoystickSetCamtrollerMode(uint8_t *info, int mode, int flag);
    uint8_t *info = gPlayerInfo_r[player].joy;
    int i;

    for (i = 0; i < 9; i++) {
        ((int *)(info + 28))[((JoyMap *)((int)gJoyMap + player * 36))->map[i]] = i;
    }
    *(uint8_t **)(info + 16) = mJoyBtnInfo + player * 3072;
    *(int *)(info + 8) = 0;
    *(int *)(info + 12) = 0;
    ((JoyFlags *)(info + 24))->b4 = 0;
    ((JoyFlags *)(info + 24))->b5 = 0;
    ((JoyFlags *)(info + 24))->b6 = 0;
    info[25] = 0;
    info[26] = 0;
    JoystickSetMode(info, 0);
    *(int16_t *)(info + 92) = 4055;
    *(int16_t *)(info + 94) = 1644;
    *(uint8_t **)(info + 96) = mJoystickDirInput;
    ((JoyFlags *)(info + 24))->b1 = 0;
    ((JoyFlags *)(info + 24))->b2 = 0;
    ((JoyFlags *)(info + 24))->b3 = 0;
    for (i = 0; i < 6; i++) {
        *(int *)(info + i * 60 + 144) = 0;
        *(int *)(info + i * 60 + 148) = 0;
        *(int *)(info + i * 60 + 152) = 0;
    }
    *(uint8_t **)(info + 460) = mJoystickDirInputToVirtualStickMaps;
    *(uint8_t **)(info + 464) = mJoystickMap_DirInputMapType_To_RotationMode;
    *(uint8_t **)(info + 468) = mJoystickCamtrollerModeMaps;
    *(int *)(info + 472) = 0;
    *(int *)(info + 476) = 0;
    iJoystickSetCamtrollerMode(info, *(int *)(info + 472), 1);
    *(int *)(info + 480) = -1;
    *(int *)(info + 484) = -1;
    *(int *)(info + 488) = 0;
    *(int *)(info + 492) = 0;
    *(int *)(info + 496) = 0;
    *(int *)(info + 500) = 0;
    *(int *)(info + 504) = 0;
    *(int *)(info + 508) = 0;
    info[512] = 0;
    info[20] = 0;
    info[21] = 0;
    *(int *)(info + 516) = 0;
    *(int *)(info + 520) = 0;
    *(int *)(info + 524) = 0;
    info[528] = 1;
    info[529] = 1;
    *(int *)(info + 532) = 0;
    *(int *)(info + 536) = 0;
    *(int *)(info + 540) = 0;
    *(int *)(info + 544) = 0;
    *(int *)(info + 548) = 0;
    *(int *)(info + 552) = 0;
    *(int *)(info + 556) = 0;
    *(int *)(info + 564) = 0;
    *(int *)(info + 568) = 0;
    *(int *)(info + 572) = 0;
    *(int *)(info + 580) = -1;
    *(int *)(info + 584) = 0;
    *(int *)(info + 588) = 0;
    *(uint8_t **)(info + 592) = info + 444;
    *(uint8_t **)(info + 596) = info + 100;
    *(int16_t *)(info + 600) = 0;
    *(int16_t *)(info + 602) = 0;
    *(int16_t *)(info + 604) = 0;
    *(int16_t *)(info + 608) = 0;
    *(int16_t *)(info + 610) = 0;
    *(int16_t *)(info + 612) = 0;
    *(int16_t *)(info + 700) = 0;
    *(int16_t *)(info + 702) = 0;
    *(int16_t *)(info + 704) = 0;
    *(int16_t *)(info + 708) = 0;
    *(int16_t *)(info + 710) = 0;
    *(int16_t *)(info + 712) = 0;
    *(int16_t *)(info + 716) = 0;
    *(int16_t *)(info + 718) = 0;
    *(int16_t *)(info + 720) = 0;
    *(int16_t *)(info + 724) = 0;
    *(int16_t *)(info + 726) = 0;
    *(int16_t *)(info + 728) = 0;
    *(int16_t *)(info + 732) = 0;
    *(int16_t *)(info + 22) = 0;
}


