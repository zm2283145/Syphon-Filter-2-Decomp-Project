#include "sf/recovered.h"

/* OBJ_RAIN.BNR: position-independent DLF.RFF object-behaviour module.
 * Built with maspsx_adapter --pic-local-jumps (and --pic-local-calls where an
 * in-module JAL becomes BAL as in retail). Routine names are AUTHORED from the
 * module offset: SYPHON.MAP has only the _obj_rain_* section symbols. */

/* AUTHORED name: OBJ_RAIN.BNR +0x0394 (no SYPHON.MAP symbol). Frees the weather particle group; bal caller +0x94. */
void OBJ_RAIN_0394(void)
{
    extern int32_t D_8011F804;
    extern uint8_t D_8011F828;
    extern void ParticleGroupFree(int32_t group);
    D_8011F828 = 0;
    if (D_8011F804 != 0) {
        ParticleGroupFree(D_8011F804);
        D_8011F804 = 0;
    }
}
