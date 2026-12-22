// MATCH: exact
// Oracle function at virtual address 0x00419950.

extern char DAT_0069defe[];
extern char DAT_0069eb30[];
extern char DAT_0069eb35[];
extern char DAT_0069eb3b[];
extern char DAT_0069eb58[];
extern char DAT_0069f2a2[];
extern char DAT_0069f2a5[];
extern char DAT_0069f2a6[];
extern char DAT_0069f2a8[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb24[];
extern char DAT_006adb29[];
extern char DAT_006adb2b[];
extern char DAT_006adb31[];
extern char DAT_006adb38[];
extern char DAT_006adb3c[];
extern char DAT_006adb4c[];
extern char DAT_006adb50[];
extern char DAT_006adb85[];
extern char DAT_006adb89[];
extern int DAT_006b7430;
extern int DAT_006b7434;
extern short DAT_006dc7e0;
extern int FUN_00426f00();
extern int FUN_0042ae40();
extern int FUN_0042b1d0();

int FUN_00419950(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7)
{
    int local_2c_a;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_28_c;
    int local_4_l;

    if (FUN_0042ae40(param_1, param_7) != 0 && (local_14_b = FUN_0042b1d0(DAT_006dc7e0, param_7)) != 0 && local_14_b < param_4) {
        return 0x4b;
    }
    local_4_l = (int)(DAT_0069eb30 + ((&param_2)[0] + 0) + param_1 * 0xe78 + 0x809);
    local_8 = *(int *)(DAT_006adb24 + param_2 * 0xae);
    local_20_b = *(unsigned char *)(DAT_006adb29 + param_2 * 0xae);
    local_1c_a = *(unsigned char *)(DAT_006adb21 + param_2 * 0xae);
    local_2c_a = *(int *)(DAT_006adb38 + param_2 * 0xae);
    local_10_f = *(int *)(DAT_006adb3c + param_2 * 0xae);
    local_28_c = *(unsigned char *)(DAT_0069f2a5 + local_1c_a * 0xe78);
    if (*(unsigned char *)(local_4_l) >= 5) {
        if ((local_1c_a + 0) == param_1 && local_20_b == 0) {
            return 0x47;
        }
        else {
            return -1;
        }
    }
    (*(char *)(local_4_l))++;
    if (*(unsigned char *)(DAT_006adb50 + param_2 * 0xae) != 0) {
        if (*(int *)(DAT_006adb4c + param_2 * 0xae) * 0xb / 0xa < param_3) {
            return 0x12;
        }
        else {
            return 0;
        }
    }
    if (param_4 > 0x30) {
        return 0x10;
    }
    if ((local_1c_a + 0) == param_1) {
        if (local_8 < param_3) {
            local_18_b = (*(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) - *(unsigned char *)(DAT_0069f2a8 + local_1c_a * 0xe78)) + 1;
            if (local_18_b > 0 && (local_18_b * 5 + 0x64) * local_8 / 0x64 > param_3) {
                return 2;
            }
            if (local_20_b > param_4) {
                return 0xd;
            }
            if (local_20_b < param_4) {
                local_c_g = local_8 + local_8 * 5 / 0x64;
                local_c_g += (param_4 >> 4) * local_8 * 5 / 0x64;
                if ((param_3 + 0) < local_c_g) {
                    return 9;
                }
            }
            if (local_2c_a > param_5) {
                return 6;
            }
            if (local_10_f > param_6) {
                return 6;
            }
            return 0;
        }
        else {
            if (*(unsigned char *)(DAT_006adb21 + param_2 * 0xae) == local_1c_a) {
                if (local_8 > param_3) {
                    if (param_3 * 0x64 / 0x5a >= local_8) {
                        return 9;
                    }
                    if (param_3 * 0x64 / 0x4b >= local_8) {
                        return 0xa;
                    }
                    if (local_28_c < 2) {
                        return 0xb;
                    }
                }
                else {
                    if (local_8 == param_3) {
                        return 0xe;
                    }
                }
            }
            else {
                if (param_3 * 0x64 / 0x5a >= local_8) {
                    return 2;
                }
                if (param_3 * 0x64 / 0x4b >= local_8) {
                    return 3;
                }
                if (local_28_c < 2) {
                    return 4;
                }
            }
            return 1;
        }
    }
    if ((0x78 - (5 - *(char *)(DAT_006adb2b + param_2 * 0xae)) * 5) * local_8 / 0x64 > param_3) {
        return 1;
    }
    if ((0x6e - (5 - *(char *)(DAT_006adb31 + param_2 * 0xae)) * 2) * local_8 / 0x64 > param_3) {
        return 1;
    }
    if (param_4 < 0x10 && *(unsigned char *)(DAT_006adb85 + param_2 * 0xae) > 0x10) {
        return 5;
    }
    switch (local_28_c) {
    case 0:
        local_18_b = 0x32;
        break;
    case 1:
        local_18_b = 0x64;
        break;
    case 2:
        local_18_b = 0x69;
        break;
    case 3:
        local_18_b = 0x6e;
        break;
    case 4:
        local_18_b = 0x7d;
        break;
    }
    if (*(unsigned char *)(DAT_006adb22 + param_2 * 0xae) == 2) {
        local_18_b -= 5;
    }
    if (*(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) < *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78)) {
        local_24_b = *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78) - *(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78);
        local_18_b += local_24_b * 0xa;
        if (*(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78) - *(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) >= 7 - *(char *)(DAT_006adb31 + param_2 * 0xae)) {
            return 0x11;
        }
    }
    local_24_b = local_18_b > 0 ? local_18_b : 0;
    if (*(unsigned char *)(DAT_0069eb58 + param_1 * 0xe78) == *(unsigned char *)(DAT_006adb89 + param_2 * 0xae)) {
        local_18_b -= 5;
    }
    if (*(short *)(DAT_0069defe + (*(unsigned char *)(DAT_0069eb35 + param_1 * 0xe78) << 5)) == *(unsigned char *)(DAT_006adb89 + param_2 * 0xae)) {
        local_18_b -= 5;
    }
    local_18_b = local_18_b > 0 ? local_18_b : 0;
    if (local_8 * local_18_b / 0x64 > param_3 && local_28_c > 2) {
        return 9;
    }
    if (local_8 * local_24_b / 0x64 > param_3) {
        return 3;
    }
    if (local_28_c > 2 && param_4 < 0x10) {
        if (*(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) < *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78) && param_4 < 0x1f) {
            return 0xd;
        }
        else {
            return 0xc;
        }
    }
    if (*(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) < 3 && local_2c_a > param_5 && local_10_f > param_6) {
        FUN_00426f00();
        if (DAT_006b7430 * 0x4b / 0x64 > param_5 || DAT_006b7434 * 0x4b / 0x64 > param_6) {
            return 6;
        }
    }
    if (*(unsigned char *)(DAT_006adb21 + param_2 * 0xae) >= 0xd) {
    }
    else {
        if ((*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + param_2 * 0xae) * 0xe78) == 1 || *(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + param_2 * 0xae) * 0xe78) == 0) && *(unsigned char *)(DAT_006adb22 + param_2 * 0xae) < 2 && param_7 == 2) {
            return 7;
        }
    }
    if (param_7 == 1 && *(unsigned char *)(DAT_006adb22 + param_2 * 0xae) == 0 && *(unsigned char *)(DAT_0069f2a6 + local_1c_a * 0xe78) < *(unsigned char *)(DAT_0069f2a6 + param_1 * 0xe78)) {
        return 8;
    }
    if (*(unsigned char *)(DAT_0069f2a2 + DAT_006dc7e0 * 0xe78) > 5) {
        return 0xf;
    }
    return 0;
}
