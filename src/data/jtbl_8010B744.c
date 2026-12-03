/* MAIN .rdata 0x8010B744-0x8010B7F8 (180 bytes): 1 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800F0720[];
extern char L_800F072C[];
extern char L_800F0738[];
extern char L_800F0764[];
extern char L_800F07BC[];
extern char L_800F08DC[];
extern char L_800F09DC[];
extern char L_800F09F0[];
extern char L_800F09FC[];
extern char L_800F0B04[];
extern char L_800F0B24[];
extern char L_800F0BB0[];
extern char L_800F0BE4[];

/* referenced by the switch at 0x800F0708 (in or after GsSetProjection) */
const unsigned int jtbl_8010B744[45] = {
    (unsigned int)L_800F0738, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F09F0, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0B04,
    (unsigned int)L_800F0764, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F0720, (unsigned int)L_800F0764, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F072C, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BB0, (unsigned int)L_800F08DC,
    (unsigned int)L_800F09DC, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4, (unsigned int)L_800F0B24,
    (unsigned int)L_800F0BE4, (unsigned int)L_800F07BC, (unsigned int)L_800F0BE4, (unsigned int)L_800F0BE4,
    (unsigned int)L_800F09FC,
};
