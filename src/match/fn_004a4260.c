// MATCH: exact
// Oracle function at virtual address 0x004a4260.

extern char DAT_006dd4f8;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_004a4260(int param_1, unsigned int param_2, unsigned char param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7)
{
    DAT_006dd4f8 = param_3;
    param_5 = FUN_004039a0(param_1, param_5, param_6, param_7) + 3;
    DAT_006dd4f8 = param_4;
    FUN_004039a0(param_2, param_5, param_6, param_7);
    return;
}
