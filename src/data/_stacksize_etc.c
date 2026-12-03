/* MAIN .data 0x8011E014-0x8011E044 (48 bytes), 4 object(s).
 * SF3 counterpart span 0x80120CE8-0x80120D18 (same size and pointer layout); object extents follow the SF3 split.
 * Names come from the prototype SYPHON.MAP where it has the object; D_/jtbl_<address> are placeholders.
 * Element types are storage widths; the original declarations are not reconstructed. */

unsigned int _stacksize = 0x00008000;
unsigned int _ramsize[9] = {
    0x00800000, 0x1F801070, 0x1F801100, 0x00000010, 0x00000020, 0x00000040,
    0x00000001, 0x00000000, 0x00000000,
};
unsigned int gMyGP = 0x00000000;
unsigned int gTheirGP = 0x00000000;
