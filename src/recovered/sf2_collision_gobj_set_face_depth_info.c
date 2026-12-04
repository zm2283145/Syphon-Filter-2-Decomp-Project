/* CollisionGobjSetFaceDepthInfo: SF3 port (relocation-masked match); the name is
 * an SF3 guess from its callers and the depth it stores. */
void CollisionGobjSetFaceDepthInfo(uint8_t *gobj, uint8_t *face)
{
    extern int32_t iCollisionGobjFaceScreenDepth(uint8_t *gobj, uint8_t *face);
    uint8_t *info = *(uint8_t **)(*(uint8_t **)(gobj + 12) + 352);

#ifdef SF_PS1_MATCHING
    {
        /* Retail keeps the incoming face in a1 until the two info loads finish. */
        register uint8_t *incoming __asm__("$5") = face;
        __asm__ __volatile__("" : "=r"(incoming) : "0"(incoming), "r"(info));
        face = incoming;
    }
#endif
    if (face != 0) {
        EGSMiscMemcpy(info + 312, face, 10);
        *(int16_t *)(info + 2) = iCollisionGobjFaceScreenDepth(gobj, face);
    } else {
        *(int32_t *)(info + 332) = 0;
        *(int16_t *)(info + 2) = 0;
    }
}
