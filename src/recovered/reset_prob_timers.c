#include "sf/recovered.h"

void ResetProbTimers(void *state)
{
    extern uint32_t sf_prob_timer_word_8011f604;
    uint32_t last = sf_prob_timer_word_8011f604;
    uint8_t *p = (uint8_t *)state;
    *(uint16_t *)(p + 0x3E) = 0;
    *(uint32_t *)(p + 0xDC) = 0;
    *(uint32_t *)(p + 0xE0) = 0x80000000;
    *(uint32_t *)(p + 0xE4) = last;
}
