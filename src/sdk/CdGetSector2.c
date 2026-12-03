/* Sony PsyQ runtime library routine CdGetSector2 (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdGetSector2(void *madr, int32_t size)
{
    extern int32_t CD_getsector2(void *madr, int32_t size);
    return CD_getsector2(madr, size) == 0;
}

