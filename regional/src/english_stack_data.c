/* English PAL variant of src/data/_stacksize_etc.c.
 * The counter registers moved into the CD data range. US address labels are retained for comparison. */

unsigned int _stacksize = 0x00008000;
unsigned int _ramsize = 0x00800000;
unsigned int gMyGP = 0x00000000;
unsigned int gTheirGP = 0x00000000;
