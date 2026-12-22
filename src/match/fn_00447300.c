// MATCH: exact
// Oracle function at virtual address 0x00447300.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7344;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00447300(int param_1, int param_2)
{
    int iVar1;

    iVar1 = param_1 * 0x1e + 0x41;
    if (DAT_0069c998 == param_1) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    if (param_1 >= 0) {
        FUN_00409ad0(0x1d, iVar1, 0x15e, 0x1e, 0x400);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14, 0x1d,
            iVar1 + 5, 9);
        FUN_004091c0((&DAT_0069eb33)[param_1 * 0xe78], 0xcd, iVar1, 0x80, 0x1e, DAT_006f7344);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(0x19, iVar1, 0x15e, 0x1e);
    }
}
