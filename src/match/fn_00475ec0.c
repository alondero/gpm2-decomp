// MATCH: exact
// Oracle function at virtual address 0x00475ec0.

extern char DAT_0069eea0;
extern short DAT_006dc7e0;
int FUN_0044d670(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00475ec0(int param_1, int param_2, int param_3)
{
    unsigned int iVar1;
    int kk;
    kk = 0x82;

    iVar1 = param_2 * 0x14 + 0x82;
    FUN_0049d850(kk, iVar1, 100, 0x10);
    FUN_0049d850(kk + 0xa0, iVar1, 0x28, 0x10);
    FUN_00476150(kk, iVar1, 100, 0x10,
        (int)*(short *)(&DAT_0069eea0 + (DAT_006dc7e0 * 0xe78 + param_1 * 2) + param_2 * 0x18),
        100, 0);
    if ((param_3 & 2) != 0) {
        FUN_0044d670(kk, iVar1, kk + 0xc8, iVar1 + 0x10);
    }
}
