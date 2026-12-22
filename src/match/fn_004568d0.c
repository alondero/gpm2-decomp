// MATCH: exact
// Oracle function at virtual address 0x004568d0.

extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern char DAT_006b6668;

int FUN_004568d0(int param_1)
{
    int iVar1;

    iVar1 = (unsigned char)(&DAT_006b6668)[(short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94];
    iVar1 = iVar1 + 1;
    iVar1 = iVar1 * param_1;
    iVar1 = iVar1 / 100;
    return iVar1;
}
