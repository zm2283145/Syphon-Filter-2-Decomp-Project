/* iChangeMpPlayer adds 28 to this view to access entry 5's label. */
_Static_assert(3 * sizeof(TitleMpPlayerEntry) + __builtin_offsetof(TitleMpPlayerEntry, setting) == 40,
               "player settings view");
_Static_assert(5 * sizeof(TitleMpPlayerEntry) + __builtin_offsetof(TitleMpPlayerEntry, label) == 40 + 28,
               "player name slot");
__asm__(".globl playerSettingsView\n"
        ".set playerSettingsView, mMpPlayerEntries + 40\n"
        ".size playerSettingsView, 4");
