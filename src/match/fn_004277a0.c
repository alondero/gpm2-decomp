// MATCH: exact
// Oracle function at virtual address 0x004277a0.

extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb28;
extern unsigned char DAT_006adb29;

void FUN_004277a0(int param_1, int param_2)
{
    unsigned char uVar1;

    uVar1 = (&DAT_006adb21)[param_1 * 0xae];
    (&DAT_006adb21)[param_1 * 0xae] = (&DAT_006adb21)[param_2 * 0xae];
    (&DAT_006adb21)[param_2 * 0xae] = uVar1;
    uVar1 = (&DAT_006adb22)[param_1 * 0xae];
    (&DAT_006adb22)[param_1 * 0xae] = (&DAT_006adb22)[param_2 * 0xae];
    (&DAT_006adb22)[param_2 * 0xae] = uVar1;
    (&DAT_006adb28)[param_2 * 0xae] = 1;
    (&DAT_006adb29)[param_2 * 0xae] = (&DAT_006adb28)[param_2 * 0xae];
}
