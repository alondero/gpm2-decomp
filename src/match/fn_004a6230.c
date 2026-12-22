// MATCH: exact
// Oracle function at virtual address 0x004a6230.

extern unsigned char DAT_0069c874;
int FUN_004039a0();
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_004a6450(char param_1, char *param_2, char *param_3, unsigned int param_4);

void FUN_004a6230(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4,
    unsigned int param_5)
{
    unsigned char local_7c [120];

    FUN_004a6450(DAT_0069c874, local_7c, param_1, param_2);
    FUN_004039a0(local_7c, param_3 - FUN_00407d40(local_7c, param_5), param_4, param_5);
    return;
}
