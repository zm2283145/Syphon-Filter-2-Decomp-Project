/* Sony PsyQ runtime library routine GsSetProjection (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void GsSetProjection(int32_t h)
{
    extern void SetGeomScreen(int32_t h);
    SetGeomScreen(h);
}

