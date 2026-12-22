// MATCH: exact
// Oracle function at virtual address 0x004d3950.

extern unsigned int DAT_0069c998;
extern char s_INCORRECT_PASSWORD_0071a290[];
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);

void FUN_004d3950(void)
{
    unsigned int local_8;

    if (DAT_0069c998 != 0) {
        local_8 = 10;
        DAT_0069c998 = 0;
    }
    else {
        local_8 = 0xe0;
        DAT_0069c998 = 1;
    }
    FUN_0040d810(s_INCORRECT_PASSWORD_0071a290, 0x140, 0x104, local_8, 0, 0xc);
}
