/* Sony PsyQ runtime library routine CdSync (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdSync(int32_t mode, uint8_t *result)
{
    extern int32_t CD_sync(int32_t mode, uint8_t *result);
    return CD_sync(mode, result);
}

