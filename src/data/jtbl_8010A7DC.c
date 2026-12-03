/* MAIN .rdata 0x8010A7DC-0x8010A7F0 (20 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_80066668[];
extern char L_80066690[];
extern char L_800666D8[];
extern char L_80066720[];
extern char L_8006676C[];

/* referenced by the switch at 0x80066650 (in or after movementGobjIsStopMovingAndRotating) */
const unsigned int jtbl_8010A7DC[5] = {
    (unsigned int)L_80066668, (unsigned int)L_80066690, (unsigned int)L_800666D8, (unsigned int)L_80066720,
    (unsigned int)L_8006676C,
};
