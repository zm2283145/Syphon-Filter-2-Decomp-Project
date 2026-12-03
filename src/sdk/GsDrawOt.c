/* Sony PsyQ runtime library routine GsDrawOt (SDK range, see docs/SDK_LIBRARIES.md).
 * Reconstructed C by main-b, verified and published by the data agent. */
void GsDrawOt(uint8_t *ot)
{
    extern void DrawOTag(SfAddress p);
    DrawOTag(*(SfAddress *)(ot + 0x10));
}


