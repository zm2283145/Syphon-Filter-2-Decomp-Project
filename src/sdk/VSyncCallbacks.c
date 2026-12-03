/* Sony PsyQ runtime library routine VSyncCallbacks (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void VSyncCallbacks(void)
{
    /* sf_lib_callback_table: authored name; the SYPHON.MAP has no symbol at this libetc table pointer. */
    extern SfAddress *sf_lib_callback_table;
    ((void (*)(void))(uintptr_t)sf_lib_callback_table[5])();
}

