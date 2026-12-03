/* Particle effect textures and level-generated hitpoints.
 * Retail .data 0x80114C98-0x80114DD8. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

short particleEffectTexture[116] = {
    -32768, 64, 1544, 780, 3, 8, -32752, 64, 776, 12, 259, 8,
    -32768, 2112, 1540, 268, 513, 8, 16, 0, 776, 1822, 258, 16,
    4112, 2064, 1540, 12, 513, 8, 16, 0, 768, 6, 259, 8,
    -32752, 0, 516, 1800, 257, 64, 4096, 0, 1284, 5, 769, 8,
    4096, 32, 1032, 8, 513, 8, 16, 0, 512, 6, 2, 8,
    -32768, 0, 1544, 18, 3, 24, 16, 64, 1544, 786, 3, 6,
    0, 4128, 2312, 18, 3, 12, 16, 0, 776, 6, 257, 6,
    0, 0, 1540, 6, 3, 32, 0, 32, 1544, 18, 3, 24,
    0, 32, 2056, 32, 258, 16, 0, 32, 2052, 16, 769, 8,
    0, 0, 0, 0, 0, 0, 0, 0,
};

short levelGenHitpoints[44] = {
    100, 100, 100, 100, 100, 100, 100, 150, 150, 150, 150, 150,
    150, 150, 200, 200, 200, 200, 200, 200, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
