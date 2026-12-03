/* MAIN .rdata 0x8010B52C-0x8010B5CC (160 bytes): 2 switch jump table(s).
 * Each table is referenced by a lui/lw pair followed by jr in the code; the owning routines are
 * not matched yet, so the tables are reproduced here as tables of code addresses.
 * Placeholder names: jtbl_<address> for the tables, L_<address> for code labels. */

extern char L_800BDBC0[];
extern char L_800BDBE8[];
extern char L_800BDC10[];
extern char L_800BDC38[];
extern char L_800BDC60[];
extern char L_800BDC88[];
extern char L_800BDCA8[];
extern char L_800BDEA4[];
extern char L_800BDEBC[];
extern char L_800BDED4[];
extern char L_800BDEEC[];
extern char L_800BDF58[];
extern char L_800BDF70[];
extern char L_800BDF84[];

/* referenced by the switch at 0x800BDBA8 (in or after iFriendlyGobjHandleEdges12) */
const unsigned int jtbl_8010B52C[20] = {
    (unsigned int)L_800BDBC0, (unsigned int)L_800BDBE8, (unsigned int)L_800BDC10, (unsigned int)L_800BDC38,
    (unsigned int)L_800BDC88, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8,
    (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8,
    (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8,
    (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDCA8, (unsigned int)L_800BDC60,
};

/* referenced by the switch at 0x800BDE8C (in or after FriendlyGobjEdgeProcess) */
const unsigned int jtbl_8010B57C[20] = {
    (unsigned int)L_800BDEA4, (unsigned int)L_800BDEBC, (unsigned int)L_800BDED4, (unsigned int)L_800BDEEC,
    (unsigned int)L_800BDF70, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84,
    (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84,
    (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84,
    (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF84, (unsigned int)L_800BDF58,
};
