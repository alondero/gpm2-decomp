// MATCH: exact
// Oracle function at virtual address 0x00495850.

extern int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern char DAT_0069f050[];
extern char DAT_006b4794[];
extern int FUN_004a1f20();

int FUN_00495850(int param_1, int param_2)
{
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_4_l = *(unsigned short *)(DAT_006b4794 + param_1 * 0x1b0 + param_2 * 0x90);
    local_c_g = 0;
    local_8 = 0;
    for (; local_c_g < 9; local_c_g++) {
        if ((local_4_l & 1 << (char)local_c_g) != 0) {
            switch (local_c_g) {
            case 2:
                local_8 += *(unsigned char *)(DAT_0069f050 + local_c_g + param_1 * 0xe78) / 0xa + 4;
                break;
            case 5:
                if ((local_4_l & 0x40) == 0) {
                    local_8 += *(unsigned char *)(DAT_0069f050 + local_c_g + param_1 * 0xe78) / 0xa;
                }
                break;
            case 6:
                local_8 += *(unsigned char *)(DAT_0069f050 + local_c_g + param_1 * 0xe78) / 0xa + 2;
                break;
            case 1:
                local_10_f = FUN_004a1f20(local_10_f, param_1);
                if (DAT_0066dc37 == 5 && *(short *)(local_10_f * 0x606 + DAT_00638ba8 + 0x1a) == 1) {
                    local_8 += *(unsigned char *)(DAT_0069f050 + local_c_g + param_1 * 0xe78) / 0xa;
                }
                break;
            }
        }
    }
    return local_8;
}
