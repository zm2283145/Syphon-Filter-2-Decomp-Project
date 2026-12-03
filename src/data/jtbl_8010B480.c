/* MAIN .rdata 0x8010B480-0x8010B49C (28 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800AFFA8[];
extern char L_800AFFB8[];
extern char L_800AFFE8[];
extern char L_800B0040[];
extern char L_800B00A4[];
extern char L_800B01C8[];

/* referenced by the switch at 0x800AFF90 (in or after ssSectorOp) */
const unsigned int jtbl_8010B480[7] = {
    (unsigned int)L_800AFFA8, (unsigned int)L_800B01C8, (unsigned int)L_800B01C8, (unsigned int)L_800B00A4,
    (unsigned int)L_800AFFE8, (unsigned int)L_800B0040, (unsigned int)L_800AFFB8,
};
