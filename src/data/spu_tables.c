/* LIBSPU voice centre notes and envelope flag (Sony PsyQ runtime library data).
 * Retail .data 0x8011E410-0x8011E444. Symbol names and sizes come from
 * the prototype SYPHON.MAP and are confirmed by the unchanged prototype bytes at these
 * retail addresses. Element types are authored from the byte layout. */

short _spu_voice_centerNote[24] = {
    -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384,
    -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384, -16384,
};

int _spu_env[1] = {
    0,
};
