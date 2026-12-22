// MATCH: exact
// Oracle function at virtual address 0x004a1450.

extern short DAT_00638cf0;
extern short DAT_0066d40a;
extern short DAT_0067db2c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006dd4f8;
extern char DAT_00718a48;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004a1580(void);
int sprintf();

void FUN_004a1450(void)
{
    int iVar1;
    char local_60 [92];

    iVar1 = FUN_004417d0((int)DAT_00638cf0, (int)DAT_0067db2c) - 1;
    if (DAT_0066d40a == 0) {
    }
    else {
        FUN_00427b70(0x1a, 6, 0x82, 0xe, 0xe);
        FUN_00427b70(0xa6, 6, 0x7f, 0xe, 0xb9);
        DAT_006dd4f8 = 0xdc;
        sprintf(local_60, &DAT_00718a48, FUN_004087b0(iVar1));
        FUN_004039a0(local_60, 0x1c, 5, 0);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_00638cf0 * 0xe78] * 0x14, 0xa8, 5, 0);
        FUN_004a1580();
    }
}
