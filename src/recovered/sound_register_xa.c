#include "sf/recovered.h"

/* iSndRegisterXA: SYPHON.MAP name by position (between SysSoundStartSystem and SysSoundSetStereoFlag) with the same SF2 references; .rdata at 0x8010D724 holds the SCENES format string and the TRASH.XA name (static const union copied into the name buffer, word-aligned). */

/* iSndRegisterXA: SYPHON.MAP name by position (between SysSoundStartSystem and SysSoundSetStereoFlag) with the same SF2
 * references (gCurrentDisc, mXADisc, sprintf, gMultiPlayerFlag, mXAScenesCDLoc, EGSFileSearchCD, snd_CDPosToLong,
 * gXAScenes1/gXAScenes2, mXAScenes, mXATrash, gXATrash, snd_RegisterXABlockWithLoc). Registers the disc's SCENES<n>.XA
 * file and, once, TRASH.XA with the 989snd XA player. */
extern int8_t gCurrentDisc;
extern int32_t mXADisc;
extern int32_t mXAScenesCDLoc;
extern uint8_t *mXAScenes;
extern uint8_t *mXATrash;
extern uint8_t gXAScenes1[];
extern uint8_t gXAScenes2[];
extern uint8_t gXATrash[];

typedef union SfXaName {
    char s[12];
    int32_t align;
} SfXaName;

void iSndRegisterXA(void)
{
    char name[32];
    SfCdFileInfo file;
    int32_t disc = gCurrentDisc;

    if (mXADisc == disc && !gMultiPlayerFlag) {
        return;
    }
    mXADisc = disc;
    sprintf(name, "\\SCENES%d.XA;1", disc + 1);
    if (mXAScenesCDLoc == -1) {
        if (EGSFileSearchCD(&file, name)) {
            mXAScenesCDLoc = snd_CDPosToLong(file.location.byte);
        }
    }
    if (mXAScenesCDLoc != -1) {
        mXAScenes = gCurrentDisc ? gXAScenes2 : gXAScenes1;
        mXADisc = gCurrentDisc;
        snd_RegisterXABlockWithLoc(mXAScenes, mXAScenesCDLoc);
    }
    if (mXATrash == 0) {
        static const SfXaName trash = { "\\TRASH.XA;1" };

        *(SfXaName *)name = trash;
        if (EGSFileSearchCD(&file, name)) {
            mXATrash = gXATrash;
            snd_RegisterXABlockWithLoc(mXATrash, snd_CDPosToLong(file.location.byte));
        }
    }
}