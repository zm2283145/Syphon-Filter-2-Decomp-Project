/* Sony PsyQ runtime library routine rsin (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
int32_t rsin(int32_t a)
{
    extern int32_t sin_1(int32_t a);
    if (a < 0) {
        return -sin_1(-a & 0xFFF);
    }
    return sin_1(a & 0xFFF);
}

