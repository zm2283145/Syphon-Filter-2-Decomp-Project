/* Sony PsyQ runtime library routine CdMix (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdMix(void *vol)
{
    extern void CD_vol(void *vol);
    CD_vol(vol);
    return 1;
}

