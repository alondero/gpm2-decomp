// MATCH: exact
// Oracle function at virtual address 0x00407610.

extern char DAT_006dd4f8;
extern short DAT_00716250;
int FUN_00403830(long param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_00407610(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4)
{
    int uVar1;
    char local_8[2];

    local_8[0] = 0x24;
    local_8[1] = 0;
    uVar1 = DAT_006dd4f8;
    if (DAT_00716250 == 1) {
        local_8[0] = 0x7b;
    }
    else if (DAT_00716250 == 2) {
        local_8[0] = 0x7c;
    }
    param_2 = FUN_004039a0(local_8, param_2, param_3, param_4) + 5;
    DAT_006dd4f8 = uVar1;
    FUN_00403830(param_1, param_2, param_3, param_4);
    return;
}
