/* NPC action step tables.
 * Retail .data 0x80114EE0-0x80115044. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

short kneelStandShoot[26] = {
    1, 20, 0, 6, 1, 9, 30, 63, 6, 0, 2, 20,
    0, 6, 1, 9, 30, 63, 6, 0, 0, 0, 0, 6,
    0, 0,
};

short kneelRollShootRoll[40] = {
    1, 20, 0, 6, 1, 9, 2, 0, 6, 0, 3, 32766,
    0, 7, 1, 9, 40, 63, 6, 0, 4, 32766, 0, 7,
    1, 16, 32766, 0, 7, 0, 9, 30, 63, 6, 0, 0,
    0, 0, 6, 0,
};

short strafeOutStrafeBack[26] = {
    5, 32766, 0, 6, 0, 9, 40, 63, 6, 0, 6, 32766,
    0, 6, 0, 9, 30, 63, 6, 0, 0, 0, 0, 6,
    0, 0,
};

short goToSafePointAndBack[20] = {
    7, 32766, 0, 6, 0, 9, 60, 63, 6, 0, 8, 32766,
    0, 6, 0, 0, 0, 0, 6, 0,
};

short look[10] = {
    11, 120, 31, 6, 0, 0, 0, 0, 6, 0,
};

short openDoor[20] = {
    2, 20, 0, 6, 1, 13, 20, 0, 6, 1, 14, 1,
    0, 6, 1, 0, 0, 0, 6, 0,
};

short flipSwitch[16] = {
    2, 20, 0, 6, 1, 12, 20, 0, 6, 1, 0, 0,
    0, 6, 0, 0,
};

short grenade[20] = {
    17, 5, 0, 6, 1, 10, 32767, 0, 6, 1, 17, 5,
    0, 6, 1, 0, 0, 0, 6, 0,
};
