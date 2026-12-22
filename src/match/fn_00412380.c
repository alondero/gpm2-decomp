// MATCH: exact
// Oracle function at virtual address 0x00412380.

extern int DAT_006b7600;
extern int DAT_006b7604;
extern int DAT_006b7608;
extern int DAT_006b760c;

int FUN_00412380(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
    int local_18_b;
    int local_14_b;
    int local_10_f;
    unsigned char local_c_g;
    int local_8;
    int local_4_l;
    int local_20_c;
    int local_1c;

    if ((*(int *)((char *)&param_6 + 1) & 2) != 0) {
        local_4_l = DAT_006b7600;
        local_8 = DAT_006b7608 + local_4_l;
        local_10_f = DAT_006b7604;
        local_14_b = DAT_006b760c + local_10_f;
    }
    param_1 += param_3;
    if ((*(int *)((char *)&param_6 + 1) & 2) != 0) {
        for (local_20_c = 0; (local_20_c + 0) < param_5; local_20_c++) {
            local_1c = param_3;
            while ((local_1c + 0) < param_4) {
                local_c_g = *(char *)(param_2);
                param_2++;
                if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                    local_18_b = local_c_g & 0x3f;
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if (local_c_g != 0) {
                        while (local_18_b-- != 0) {
                            if (local_1c >= local_4_l && local_1c <= local_8 && local_20_c >= local_10_f && local_20_c <= local_14_b) {
                                *(char *)(param_1) = (char)local_c_g;
                                param_1++;
                            }
                            else {
                                param_1++;
                            }
                            local_1c++;
                        }
                    }
                    else {
                        local_1c += local_18_b;
                        param_1 += local_18_b;
                    }
                }
                else {
                    if (local_1c >= local_4_l && local_1c <= local_8 && local_20_c >= local_10_f && local_20_c <= local_14_b && local_c_g != 0) {
                        *(char *)(param_1) = (char)local_c_g;
                        param_1++;
                    }
                    else {
                        param_1++;
                    }
                    local_1c++;
                }
            }
            param_1 -= param_4 - param_3;
            param_1 += 0x280;
        }
    }
    else {
        if ((param_6 & 0x20) == 0) {
            for (local_20_c = 0; (local_20_c + 0) < param_5; local_20_c++) {
                local_1c = param_3;
                while ((local_1c + 0) < param_4) {
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(param_2);
                        param_2++;
                        local_1c += local_18_b;
                        while (local_18_b-- != 0) {
                            *(char *)(param_1) = (char)local_c_g;
                            param_1++;
                        }
                    }
                    else {
                        *(char *)(param_1) = (char)local_c_g;
                        param_1++;
                        local_1c++;
                    }
                }
                param_1 -= param_4 - param_3;
                param_1 += 0x280;
            }
        }
        else {
            for (local_20_c = 0; (local_20_c + 0) < param_5; local_20_c++) {
                local_1c = param_3;
                while ((local_1c + 0) < param_4) {
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(param_2);
                        param_2++;
                        local_1c += local_18_b;
                        if (local_c_g != 0) {
                            while (local_18_b-- != 0) {
                                *(char *)(param_1) = (char)local_c_g;
                                param_1++;
                            }
                        }
                        else {
                            param_1 += local_18_b;
                        }
                    }
                    else {
                        if (local_c_g != 0) {
                            *(char *)(param_1) = (char)local_c_g;
                            param_1++;
                        }
                        else {
                            param_1++;
                        }
                        local_1c++;
                    }
                }
                param_1 -= param_4 - param_3;
                param_1 += 0x280;
            }
        }
    }
    return 1;
}
