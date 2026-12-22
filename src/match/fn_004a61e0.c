// MATCH: exact
// Oracle function at virtual address 0x004a61e0.

extern char DAT_0069c874;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004a6450(char param_1, char *param_2, char *param_3, unsigned int param_4);

void FUN_004a61e0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5)
{
    unsigned char local_7c [120];

    FUN_004a6450(DAT_0069c874, local_7c, param_1, param_2);
    FUN_004039a0(local_7c, param_3, param_4, param_5);
    return;
}
