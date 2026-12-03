/* Sony PsyQ runtime library routine ReadInitPadFlag (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t ReadInitPadFlag(void)
{
    extern int32_t padIntFunc[];
    return padIntFunc[8];
}

