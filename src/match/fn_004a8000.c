// MATCH: exact
// Oracle function at virtual address 0x004a8000.

extern int DAT_0069c994;
extern int DAT_00713cf0;
extern unsigned char DAT_00718794;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_004a8000(void)
{
    FUN_0049d850(DAT_0069c994, 100, 0x46, 0x3c);
    FUN_004091c0(DAT_00718794, DAT_0069c994, 100, 0x46, 0x3c, DAT_00713cf0);
    DAT_00718794++;

    if (DAT_00718794 == 6) {
        DAT_00718794 = 0;
    }
    FUN_0044d6a0(DAT_0069c994, 100, 0x46, 0x3c);
}
