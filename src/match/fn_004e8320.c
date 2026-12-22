// MATCH: exact
// Oracle function at virtual address 0x004e8320.

extern unsigned char DAT_005b4300;
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_004e5b00(unsigned int param_1, unsigned int param_2, int param_3, unsigned int param_4);

void FUN_004e8320(void)
{
    int local_8;

    for (local_8 = 0; local_8 < 0xd; local_8 = local_8 + 1) {
        FUN_004e59b0(0x23, local_8, 0);
        FUN_004e59b0(0x24, local_8, 0);
        FUN_004e5b00(&DAT_005b4300, 0x13, local_8, 0);
    }
}
