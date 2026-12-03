/* Sony PsyQ runtime library routine DsDataCallback (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void DsDataCallback(SfAddress func)
{
    extern void DMACallback(int32_t dma, SfAddress func);
    DMACallback(3, func);
}

