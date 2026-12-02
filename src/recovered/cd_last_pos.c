#include "sf/recovered.h"

uint8_t *CdLastPos(void)
{
    extern uint8_t sf_cd_last_pos_8011d1d4[];
    return sf_cd_last_pos_8011d1d4;
}
