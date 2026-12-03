/* System state stack and overlay word. Retail .data 0x8010C5E4-0x8010C61C.
 * Names and sizes from the prototype SYPHON.MAP (zero-initialized in .data). */

int mSystemStateStack[10] = {
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0,
};

int tcOverlay[4] = {
    0, 0, 0, 0,
};
