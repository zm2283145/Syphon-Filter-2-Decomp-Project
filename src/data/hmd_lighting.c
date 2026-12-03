/* HMD bounds, NPC lighting, display-list attributes and image colours.
 * Retail .data 0x8010C1E4-0x8010C3A4. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

int hmdMin[4] = {
    -48, -100, -32, 0,
};

int hmdMax[4] = {
    48, 100, 128, 0,
};

int gFoo[4] = {
    0, -4095, 0, 0,
};

int gNPCGouraudLight[4] = {
    2400, 0, 2400, 0,
};

int gDLA_none[45] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0,
};

short gDLA_npc_gun_flash[90] = {
    3840, 0, 0, 3200, 2880, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 1280, 0, 0, 1120, 960, 0,
    0, 0, 0, 0, 0, 0, 1600, 0, 0, 1440, 1280, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    3840, 0, 0, 3200, 2880, 0, 3520, 0, 0, 3040, 2720, 0,
    0, 0, 0, 0, 0, 0, 2560, 0, 0, 2240, 1920, 0,
    0, 0, 0, 0, 0, 0, 2560, 0, 0, 2240, 1920, 0,
    1600, 0, 0, 1440, 1280, 0,
};

short gImageColors[12] = {
    521, 8237, 6661, 8290, 26631, 8341, -23296, 8363, -9216, 8342, -184, 8192,
};
