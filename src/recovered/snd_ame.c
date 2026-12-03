#include "sf/recovered.h"

/* 989 Studios sound driver (989snd), AME (interactive music) hooks.
   Names from SYPHON.MAP; sf_ame_word_8011F394 has no map name (authored).
   gLockMasterTick and g_sndproc_AMEFunction live outside this module's small
   data, so the retail code reaches them with absolute addresses. */

void snd_AMEFunctionsNeeded(void)
{
    extern uint32_t gLockMasterTick[2];
    extern SfAddress g_sndproc_AMEFunction[2];
    extern uint32_t sf_ame_word_8011F394;
    extern uint8_t snd_AMEFunction[];
    gLockMasterTick[0] = 1;
    g_sndproc_AMEFunction[0] = (SfAddress)(uintptr_t)snd_AMEFunction;
    sf_ame_word_8011F394 = 0;
    ((void (*)(uint32_t, uint32_t))(uintptr_t)snd_AMEFunction)(0, 0);
    gLockMasterTick[0] = 0;
}
