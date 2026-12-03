/* Sony PsyQ runtime library routine CdReady (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdReady(int32_t mode, uint8_t *result)
{
    extern int32_t CD_ready(int32_t mode, uint8_t *result);
    return CD_ready(mode, result);
}

