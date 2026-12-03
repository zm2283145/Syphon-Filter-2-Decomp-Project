/* Sony PsyQ runtime library routine CdDataCallback (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void CdDataCallback(SfAddress func)
{
    extern void DMACallback(int32_t dma, SfAddress func);
    DMACallback(3, func);
}

