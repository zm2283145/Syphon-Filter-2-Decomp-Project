#include "sf/recovered.h"

/* EGSAnimHMDLinkModel: SYPHON.MAP name. Finds tmd in the zero-terminated masterAnimTMDs list (at most maxMasterAnims
 * entries) and links the matching masterAnims entry into the anim (+16); returns 0, or 15 when it is not found. */
int EGSAnimHMDLinkModel(char *anim, int tmd)
{
    struct anim_hmd { int pad[4]; int model; };
    extern short maxMasterAnims;
    extern int *masterAnims;
    extern int *masterAnimTMDs;
    int i;
    short count = maxMasterAnims;
    for (i = 0; i < count; i++) {
        if (masterAnimTMDs[i] == 0)
            break;
        if (masterAnimTMDs[i] == tmd) {
            ((struct anim_hmd *)anim)->model = masterAnims[i];
            return 0;
        }
    }
    return 15;
}