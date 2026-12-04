#include "sf/recovered.h"

/* EGSDisplayGMDFindAndApply - name from the SF3 match, AUTHORED (SF3 routine between EGSAnimHMDLinkModel and EGSDisplayGetGMDTextureInfo with
 * no SF2 map counterpart). Looks an entry up with iEGSDisplayGMDFind (SF2 0x80018118) and, when found, applies
 * it with iEGSDisplayGMDApply (SF2 0x800182E0, SF3 guessed name); returns 1 when the apply step succeeded. */

int EGSDisplayGMDFindAndApply(void *a, void *b, uint8_t c)
{
    extern uint8_t iEGSDisplayGMDFind(void *a, void *b, uint8_t c, uint8_t *out);
    extern uint8_t iEGSDisplayGMDApply(void *a, void *b, uint8_t c, uint8_t v);
    uint8_t v;
    int result = 0;

    if (iEGSDisplayGMDFind(a, b, c, &v))
        result = iEGSDisplayGMDApply(a, b, c, v) != 0;
    return result;
}

