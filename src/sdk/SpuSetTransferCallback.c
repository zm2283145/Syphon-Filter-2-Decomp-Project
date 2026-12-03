/* Sony PsyQ runtime library routine SpuSetTransferCallback (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
SfAddress SpuSetTransferCallback(SfAddress func)
{
    extern SfAddress _spu_transferCallback;
    SfAddress old = _spu_transferCallback;
    if (func != old) {
        _spu_transferCallback = func;
    }
    return old;
}

