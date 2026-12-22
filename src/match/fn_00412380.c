// MATCH: exact
// Oracle function at virtual address 0x00412380.

extern int DAT_006b7600;
extern int DAT_006b7604;
extern int DAT_006b7608;
extern int DAT_006b760c;

int FUN_00412380(int screen, int param_2, int param_3, int width, int height, int flags)
{
    int local_18_b;
    int local_14_b;
    int local_10_f;
    unsigned char local_c_g;
    int local_8;
    int local_4_l;
    int i;
    int local_1c;

    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        local_4_l = DAT_006b7600;
        local_8 = DAT_006b7608 + local_4_l;
        local_10_f = DAT_006b7604;
        local_14_b = DAT_006b760c + local_10_f;
    }
    screen += param_3;
    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        for (i = 0; (i + 0) < height; i++) {
            local_1c = param_3;
            while ((local_1c + 0) < width) {
                local_c_g = *(char *)(param_2);
                param_2++;
                if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                    local_18_b = local_c_g & 0x3f;
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if (local_c_g != 0) {
                        while (local_18_b-- != 0) {
                            if (local_1c >= local_4_l && local_1c <= local_8 && i >= local_10_f && i <= local_14_b) {
                                *(char *)(screen) = (char)local_c_g;
                                screen++;
                            }
                            else {
                                screen++;
                            }
                            local_1c++;
                        }
                    }
                    else {
                        local_1c += local_18_b;
                        screen += local_18_b;
                    }
                }
                else {
                    if (local_1c >= local_4_l && local_1c <= local_8 && i >= local_10_f && i <= local_14_b && local_c_g != 0) {
                        *(char *)(screen) = (char)local_c_g;
                        screen++;
                    }
                    else {
                        screen++;
                    }
                    local_1c++;
                }
            }
            screen -= width - param_3;
            screen += 0x280;
        }
    }
    else {
        if ((flags & 0x20) == 0) {
            for (i = 0; (i + 0) < height; i++) {
                local_1c = param_3;
                while ((local_1c + 0) < width) {
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(param_2);
                        param_2++;
                        local_1c += local_18_b;
                        while (local_18_b-- != 0) {
                            *(char *)(screen) = (char)local_c_g;
                            screen++;
                        }
                    }
                    else {
                        *(char *)(screen) = (char)local_c_g;
                        screen++;
                        local_1c++;
                    }
                }
                screen -= width - param_3;
                screen += 0x280;
            }
        }
        else {
            for (i = 0; (i + 0) < height; i++) {
                local_1c = param_3;
                while ((local_1c + 0) < width) {
                    local_c_g = *(char *)(param_2);
                    param_2++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(param_2);
                        param_2++;
                        local_1c += local_18_b;
                        if (local_c_g != 0) {
                            while (local_18_b-- != 0) {
                                *(char *)(screen) = (char)local_c_g;
                                screen++;
                            }
                        }
                        else {
                            screen += local_18_b;
                        }
                    }
                    else {
                        if (local_c_g != 0) {
                            *(char *)(screen) = (char)local_c_g;
                            screen++;
                        }
                        else {
                            screen++;
                        }
                        local_1c++;
                    }
                }
                screen -= width - param_3;
                screen += 0x280;
            }
        }
    }
    return 1;
}
