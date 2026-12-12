/* US MOVIE contains later variants of the PsyQ card setup routines.
 * Names and boundaries follow the January SYPHON.MAP exports. */
void InitCARD(int32_t mode)
{
    extern void ChangeClearPAD(int32_t);
    extern int32_t VSync(int32_t);
    extern int32_t EnterCriticalSection(void);
    extern int32_t ReadInitPadFlag(void);
    extern void InitCARD2(int32_t);
    extern void _copy_memcard_patch(void);
    extern void _patch_card(void);
    extern void _patch_card2(void);
    extern void _patch_card_info(void);
    extern void ExitCriticalSection(void);
    int32_t entered;

    ChangeClearPAD(0);
    VSync(0);
    entered = EnterCriticalSection();
    if (!ReadInitPadFlag())
        mode = 0;
    InitCARD2(mode);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    _patch_card_info();
    if (entered == 1)
        ExitCriticalSection();
}

int32_t StartCARD(void)
{
    extern int32_t EnterCriticalSection(void);
    extern void StartCARD2(void);
    extern void ChangeClearPAD(int32_t);
    extern void ExitCriticalSection(void);
    int32_t entered = EnterCriticalSection();

    StartCARD2();
    ChangeClearPAD(0);
    if (entered == 1)
        ExitCriticalSection();
    return 0;
}
