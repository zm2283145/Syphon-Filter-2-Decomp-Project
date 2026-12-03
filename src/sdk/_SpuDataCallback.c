/* Sony PsyQ runtime library routine _SpuDataCallback (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void _SpuDataCallback(SfAddress func)
{
    extern void DMACallback(int32_t dma, SfAddress func);
    DMACallback(4, func);
}

