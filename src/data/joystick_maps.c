/* Joystick mapping tables.
 * Retail .data 0x80114150-0x80114678. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

int mJoystickDefaultMapInfo[54] = {
    61, 14, 1, 0, 0, 0, 35, 0,
    1, 0, 0, 0, 4, 66, 1, 0,
    0, 0, 67, 68, 0, 0, 0, 0,
    67, 68, 0, 0, 0, 0, 95, 0,
    1, 0, 0, 0, 11, 12, 1, 3,
    0, 0, 22, 23, 0, 0, 0, 0,
    52, 0, 0, 0, 0, 0,
};

int mJoystickSniperMapInfo[54] = {
    0, 14, 1, 0, 0, 0, 35, 0,
    1, 0, 0, 0, 4, 66, 1, 0,
    0, 0, 67, 68, 0, 0, 0, 0,
    67, 68, 0, 0, 0, 0, 95, 0,
    1, 0, 0, 0, 11, 12, 1, 0,
    0, 0, 22, 23, 0, 0, 0, 0,
    52, 0, 1, 0, 7, 0,
};

int mJoystickWeaponSelectMapInfo[54] = {
    0, 14, 1, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 4, 66, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 11, 12, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 0,
};

int mJoystickDirInput[28] = {
    0, 0, 0, 0, 0, 0, 1, 0,
    0, 0, 0, 0, 0, 1, 0, 0,
    0, 0, 0, 0, 3, 0, 128, 0,
    0, 0, 0, 2,
};

int mJoystickDirInputToVirtualStickMaps[56] = {
    0, 0, 15, 13, 1, 1, 1, 1,
    0, 0, 6, 5, 1, 1, 1, 1,
    0, 0, 1, 1, 1, 1, 1, 1,
    0, 0, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 0, 0, 0, 0,
    0, 0, 32, 32, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

int mJoystickMap_DirInputMapType_To_RotationMode[27] = {
    0, -1, 5, 1, -1, 3, 2, -1,
    1, 3, -1, 1, 4, 5, 2, 4,
    -1, 3, 5, -1, 1, 6, -1, 1,
    -1, -1, 0,
};

int mJoystickCamtrollerModeMaps[57] = {
    0, 0, 0, 0, 0, 1, 1, 3,
    3, 7, 4, 6, 1, 6, 2, 1,
    5, 2, 3, 1, 2, 7, 7, 6,
    0, 2, 5, 2, 8, 4, 2, 9,
    4, 2, 10, 4, 2, 11, 4, 7,
    13, 6, 7, 12, 6, 5, 14, 6,
    5, 15, 6, 5, 16, 6, 5, 17,
    6,
};
