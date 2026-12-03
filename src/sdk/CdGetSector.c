/* Sony PsyQ runtime library routine CdGetSector (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t CdGetSector(void *madr, int32_t size)
{
    extern int32_t CD_getsector(void *madr, int32_t size);
    return CD_getsector(madr, size) == 0;
}

