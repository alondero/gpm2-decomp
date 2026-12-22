// MATCH: exact
// Oracle function at virtual address 0x004952d0.

extern int DAT_00638ba8;
extern char DAT_00645fca;
extern unsigned char DAT_0066dc37;
extern short DAT_0069cefa;
extern char DAT_006adb2e[];

void FUN_004952d0(int param_1)
{
    char local_90_a;
    int local_8c_p;
    int local_88_a;
    int local_84_a;
    int local_80_a;
    int local_7c_p;
    int local_78_a;
    int local_74_a;
    int local_70_a;
    int local_6c_p;
    int local_68_a;
    int local_64_a;
    int local_60_b;
    int local_5c_p;
    int local_58_a;
    int local_54_b;
    int local_50_b;
    int local_4c_p;
    int local_48_b;
    int local_44_b;
    int local_40_b;
    int local_3c_p;
    int local_38_b;
    int local_34_b;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_90_a = *(char *)(*(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x511) * 3 + param_1 * 0x606 + DAT_00638ba8 + 0x519);
    local_14_b = 0;
    local_8c_p = 0x32;
    local_88_a = 0x19;
    local_84_a = 1;
    local_80_a = 5;
    local_7c_p = 8;
    local_78_a = 0;
    local_74_a = 0;
    local_70_a = 6;
    local_6c_p = 8;
    local_68_a = 0xc;
    local_64_a = 1;
    local_60_b = 1;
    local_5c_p = 7;
    local_58_a = 0xa;
    local_54_b = 0xf;
    local_50_b = 2;
    local_4c_p = 2;
    local_48_b = 8;
    local_44_b = 0xc;
    local_40_b = 0x12;
    local_3c_p = 3;
    local_38_b = 3;
    local_34_b = 9;
    local_30_b = 0xf;
    local_2c_p = 0x15;
    local_28_b = 4;
    local_24_b = 4;
    local_20_b = 0xa;
    local_1c_a = 0x12;
    local_18_b = 0x19;
    local_10_f = 0;
    if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x22) == -1) {
    }
    else {
        local_4_l = *(char *)(DAT_006adb2e + *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x22) * 0xae);
        local_c_g = *(unsigned char *)(*(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x511) * 3 + param_1 * 0x606 + DAT_00638ba8 + 0x517);
        if (DAT_00645fca >= 2) {
            local_10_f += DAT_00645fca * 0x7530 + 0xfa0;
            if (DAT_00645fca > local_4_l) {
                local_14_b -= (DAT_00645fca - local_4_l) * 0x19;
                if (local_c_g != 6) {
                    local_14_b -= (DAT_00645fca - local_4_l) * 0xc8;
                }
            }
            local_10_f += *(int *)((char *)&local_8c_p + (local_c_g - 6) * 0x14 + DAT_00645fca * 4) * 0x2710;
        }
        else {
            local_10_f += *(int *)((char *)&local_8c_p + (local_c_g - 6) * 0x14 + DAT_00645fca * 4) * 0x1f4;
        }
        local_8 = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x576) - DAT_0069cefa;
        local_8 += *(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x7e) * 2;
        if (*(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x7e) > 7) {
            local_8 += (*(char *)(param_1 * 0x606 + DAT_00638ba8 + 0x7e) - 7) * 0x64;
        }
        if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1a) < 5 && DAT_0066dc37 == 5) {
            local_10_f += (5 - *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1a)) * 0x1770;
        }
        local_10_f += local_8 * 0x16;
        local_14_b -= local_10_f / 0x64;
        if (DAT_00645fca >= 2) {
        }
        else {
            if (local_90_a < 0xb) {
                local_14_b -= 0x7d0;
            }
            else {
                if (local_90_a < 0x1b) {
                    local_14_b -= 0x3e8;
                }
                else {
                    if (local_90_a < 0x25) {
                        local_14_b -= 0x1f4;
                    }
                    else {
                        if (local_90_a < 0x38) {
                            local_14_b -= 0x12c;
                        }
                        else {
                            if (local_90_a < 0x62) {
                            }
                            else {
                                local_14_b -= 0x1f4;
                            }
                        }
                    }
                }
            }
        }
        *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x532) = local_14_b;
    }
}
