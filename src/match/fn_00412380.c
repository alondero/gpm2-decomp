// MATCH: exact
// Oracle function at virtual address 0x00412380.

extern int picture_area;
extern int DAT_006b7604;
extern int DAT_006b7608;
extern int DAT_006b760c;

int unpack_pcx(int screen, int data, int screen_width, int width, int height, int flags)
{
    int local_18_b;
    int local_14_b;
    int local_10_f;
    unsigned char local_c_g;
    int local_8;
    int local_4_l;
    int i;
    int screen_width_2;

    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        local_4_l = picture_area;
        local_8 = DAT_006b7608 + local_4_l;
        local_10_f = DAT_006b7604;
        local_14_b = DAT_006b760c + local_10_f;
    }
    screen += screen_width;
    if ((*(int *)((char *)&flags + 1) & 2) != 0) {
        for (i = 0; (i + 0) < height; i++) {
            screen_width_2 = screen_width;
            while ((screen_width_2 + 0) < width) {
                local_c_g = *(char *)(data);
                data++;
                if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                    local_18_b = local_c_g & 0x3f;
                    local_c_g = *(char *)(data);
                    data++;
                    if (local_c_g != 0) {
                        while (local_18_b-- != 0) {
                            if (screen_width_2 >= local_4_l && screen_width_2 <= local_8 && i >= local_10_f && i <= local_14_b) {
                                *(char *)(screen) = (char)local_c_g;
                                screen++;
                            }
                            else {
                                screen++;
                            }
                            screen_width_2++;
                        }
                    }
                    else {
                        screen_width_2 += local_18_b;
                        screen += local_18_b;
                    }
                }
                else {
                    if (screen_width_2 >= local_4_l && screen_width_2 <= local_8 && i >= local_10_f && i <= local_14_b && local_c_g != 0) {
                        *(char *)(screen) = (char)local_c_g;
                        screen++;
                    }
                    else {
                        screen++;
                    }
                    screen_width_2++;
                }
            }
            screen -= width - screen_width;
            screen += 0x280;
        }
    }
    else {
        if ((flags & 0x20) == 0) {
            for (i = 0; (i + 0) < height; i++) {
                screen_width_2 = screen_width;
                while ((screen_width_2 + 0) < width) {
                    local_c_g = *(char *)(data);
                    data++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(data);
                        data++;
                        screen_width_2 += local_18_b;
                        while (local_18_b-- != 0) {
                            *(char *)(screen) = (char)local_c_g;
                            screen++;
                        }
                    }
                    else {
                        *(char *)(screen) = (char)local_c_g;
                        screen++;
                        screen_width_2++;
                    }
                }
                screen -= width - screen_width;
                screen += 0x280;
            }
        }
        else {
            for (i = 0; (i + 0) < height; i++) {
                screen_width_2 = screen_width;
                while ((screen_width_2 + 0) < width) {
                    local_c_g = *(char *)(data);
                    data++;
                    if ((unsigned char)(local_c_g & 0xc0) == 0xc0) {
                        local_18_b = local_c_g & 0x3f;
                        local_c_g = *(char *)(data);
                        data++;
                        screen_width_2 += local_18_b;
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
                        screen_width_2++;
                    }
                }
                screen -= width - screen_width;
                screen += 0x280;
            }
        }
    }
    return 1;
}
