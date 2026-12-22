// MATCH: exact
// Oracle function at virtual address 0x004d39c0.

extern unsigned int DAT_0069c998;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004d39c0(void)
{
    unsigned int local_8;

    if (DAT_0069c998 != 0) {
        local_8 = 0xb;
        DAT_0069c998 = 0;
    }
    else {
        local_8 = 0xf;
        DAT_0069c998 = 1;
    }
    FUN_00405530(0x222, 0x136, 0x227, 0x136, local_8);
    FUN_0044d6a0(0x222, 0x136, 5, 1);
}
