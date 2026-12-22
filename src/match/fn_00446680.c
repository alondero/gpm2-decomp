// MATCH: exact
// Oracle function at virtual address 0x00446680.

extern unsigned char DAT_0069c8b8;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned int DAT_006be744;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f734c;
extern unsigned char *PTR_s_Flavio_Briatore_0071d168;
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446680(unsigned int param_1, int param_2)
{
    unsigned int local_8;

    if (param_2 != 0) {
        FUN_00409ad0(DAT_006e8eec + 0x14, param_1 * 0x10 - -0x20 + DAT_006be744, DAT_006f734c - 0x28, 0x10,
            0x700);
    }
    if (DAT_0069c8b8 == param_1) {
        local_8 = 0xdc;
    }
    else {
        local_8 = 0xb;
    }
    FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[param_1 * 0xe78] * 0x14, 0x14,
        param_1 * 0x10 + 0x20, 0, local_8);
    FUN_00406de0((&PTR_s_Flavio_Briatore_0071d168)[(unsigned char)(&DAT_0069eb31)[param_1 * 0xe78]], 0x96,
        param_1 * 0x10 + 0x20, 0, local_8);
    if (param_1 != 0xc) {
        FUN_00405530(DAT_006e57a4, param_1 * 0x10 + DAT_006be744 + 0x2e, DAT_006e57ac,
            param_1 * 0x10 + DAT_006be744 + 0x2e, 0xe);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(DAT_006e8eec + 0x14, param_1 * 0x10 - -0x20 + DAT_006be744, DAT_006f734c - 0x24, 0x10)
            ;
    }
}
