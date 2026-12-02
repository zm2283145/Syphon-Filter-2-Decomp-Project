#include "sf/recovered.h"

void SYSMovementInit(void)
{
    extern uint32_t sf_main_word_8011f160;
    extern uint32_t sf_main_word_8011f728;
    sf_main_word_8011f160 = 0;
    sf_main_word_8011f728 = 0;
}
