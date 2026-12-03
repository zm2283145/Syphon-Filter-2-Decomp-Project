/* Sound reverb RAM use and video counter (library data).
 * Retail .data 0x8011D0AC-0x8011D13C. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

short gRevRamUse[36] = {
    0, 0, 9920, 0, 8000, 0, 18496, 0, 28672, 0, -20992, 0,
    -2368, 0, -32704, 1, -32704, 1, 15360, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};

short Vcount[36] = {
    0, 0, 4372, 8064, 0, 0, 0, 0, 4340, 8064, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 4224, 8064, 0, 0, 0, 0, 29520, 12, 0, 69,
};
