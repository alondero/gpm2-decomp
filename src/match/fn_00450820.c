// MATCH: exact
// Oracle function at virtual address 0x00450820.

extern unsigned char DAT_006b4748;
extern unsigned int DAT_006f7350;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);

void FUN_00450820(void)
{
    int local_8;

    local_8 = 0;
    while ((local_8 < 10 && ((unsigned char)(&DAT_006b4748)[local_8] != 0xfa))) {
        FUN_004091c0((unsigned int)(unsigned char)(&DAT_006b4748)[local_8] * 2 + 1, local_8 * 0x14, 0x15, 0x14, 0x14,
            DAT_006f7350);
        local_8 = local_8 + 1;
    }
}
