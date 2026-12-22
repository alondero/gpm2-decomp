// MATCH: exact
// Oracle function at virtual address 0x00441290.

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e8eec;
extern unsigned int _DAT_00697430;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00441290(int param_1, int param_2)
{
    int iVar3;
    int iVar4;

    iVar3 = DAT_006e8eec + 0x14;
    iVar4 = param_1 * 0x12 + 100;
    if (param_2 != 0) {
        FUN_00409ad0(iVar3, iVar4, 100, 0x10, 0x700);
    }
    if (_DAT_00697430 == param_1) {
        DAT_006dd4f8 = 0xdc;
    }
    else {
        DAT_006dd4f8 = 0xb;
    }
    FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14, iVar3 + 3,
        iVar4, 0);
    FUN_00405530(DAT_006e57a4, iVar4 + 0x10, DAT_006e57ac, iVar4 + 0x10, 0xe);
    if (param_2 != 0) {
        FUN_0044d6a0(iVar3, iVar4, 100, 0x10);
    }
}
