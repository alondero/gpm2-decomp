// MATCH: exact
// Oracle function at virtual address 0x004c1e10.

extern unsigned char DAT_0069cf0c;
extern short DAT_0069eb24;
extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f050[];
extern char DAT_0069f05a[];
extern char DAT_0069f05e[];
extern char DAT_0069f062[];
extern char DAT_0069f0c6[];
extern char DAT_0069f0ca[];
extern char DAT_0069f0ce[];
extern char DAT_006b3d40[];
struct block_8 { char bytes[8]; };
extern int FUN_00441650();
extern struct block_8 FUN_004c2d30();
extern int FUN_004d14f0();
extern int FUN_004de2e0();
extern int rand();

void FUN_004c1e10(int param_1)
{
    int local_ec;
    int local_e4_i;
    int local_e0_i;
    int local_e8_i;
    char local_dc_g[8];
    int local_c_g;
    int local_d4_i;
    int local_d0_i;
    int local_cc_g;
    int local_c8_i;
    int local_c4_i;
    int local_c0_i;
    int local_bc_g;
    int local_b8_i;
    int local_b4_i;
    int local_b0_i;
    int local_ac_h;
    int local_a8_i;
    int local_a4_i;
    int local_a0_i;
    int local_9c;
    int local_98_b;
    int local_94_b;
    int local_90_b;
    int local_8c_a;
    int local_88_b;
    int local_84_b;
    int local_80_b;
    int local_7c_a;
    int local_78_b;
    int local_74_b;
    int local_70_b;
    int local_6c_a;
    int local_68_b;
    int local_64_b;
    int local_60_c;
    int local_5c;
    int local_58_b;
    int local_54_c;
    int local_50_c;
    char local_4c_a[40];
    int local_24_c;
    int local_20_c;
    int local_1c;
    int local_18_c;
    int local_14_c;
    int local_10_g;
    int local_8;
    int local_4_l;

    local_70_b = 0x3e8;
    local_6c_a = 0x3e8;
    local_68_b = 0x6d6;
    local_64_b = 0x177;
    local_60_c = 0x1f4;
    local_5c = 0x2ee;
    local_58_b = 0x2ee;
    local_54_c = 0x258;
    local_50_c = 0x384;
    local_a4_i = 0x384;
    local_a0_i = 0x384;
    local_9c = 0x384;
    local_98_b = 0x96;
    local_94_b = 0x46;
    local_90_b = 0x50;
    local_8c_a = 0x50;
    local_88_b = 0x46;
    local_84_b = 0x64;
    local_d0_i = 0xa;
    local_cc_g = 0xa;
    local_c8_i = 0xa;
    local_c4_i = 0xa;
    local_c0_i = 0xa;
    local_bc_g = 0xa;
    local_b8_i = 0xa;
    local_b4_i = 0xa;
    local_b0_i = 0xa;
    local_ac_h = 0xa;
    local_a8_i = 0xa;
    local_4_l = 0;
    local_24_c = 0;
    for (local_d4_i = 0; local_d4_i < 9; local_d4_i++) {
        *(int *)(local_4c_a + local_d4_i * 4) = *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa;
        if (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) < 0x64) {
            *(struct block_8 *)local_dc_g = FUN_004c2d30(param_1, local_d4_i);
            local_7c_a = *(short *)local_dc_g;
            local_10_g = local_7c_a;
            local_18_c = *(short *)((local_dc_g + 4));
            local_78_b = local_18_c;
            local_20_c = *(short *)((local_dc_g + 2));
            local_8 = local_20_c;
            if (DAT_0069cf0c - 1 == DAT_0069eb24) {
                local_18_c <<= 2;
                local_7c_a <<= 2;
                local_20_c <<= 2;
            }
            if (FUN_004d14f0(param_1) != 0) {
                local_18_c = local_18_c * 0x69;
                local_7c_a = local_7c_a * 0x69;
                local_20_c = local_20_c * 0x69;
                local_18_c = (unsigned int)local_18_c / 0x64;
                local_7c_a = (unsigned int)local_7c_a / 0x64;
                local_20_c = (unsigned int)local_20_c / 0x64;
            }
            local_14_c = *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa * *(int *)((char *)&local_a4_i + local_d4_i * 4) + *(int *)((char *)&local_70_b + local_d4_i * 4);
            *(unsigned int *)&local_14_c >>= 2;
            local_74_b = *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78);
            while (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa * 0xa + 0xa > local_74_b) {
                local_80_b = *(int *)((char *)&local_d0_i + local_74_b / 0xa * 4);
                local_74_b += local_80_b;
                local_24_c++;
                if (local_24_c > 0xa) {
                    break;
                }
            }
            if (local_24_c != 0) {
                local_14_c = local_14_c * local_24_c;
            }
            *(int *)(DAT_0069f0c6 + local_d4_i * 0xc + param_1 * 0xe78) = local_14_c;
            *(int *)(DAT_0069f0ca + local_d4_i * 0xc + param_1 * 0xe78) = local_14_c;
            *(int *)(DAT_0069f0ce + local_d4_i * 0xc + param_1 * 0xe78) = local_14_c;
            if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c) {
                *(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) += local_7c_a;
            }
            if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c) {
                    *(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) += local_18_c;
                }
                if ((unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) >= (unsigned int)local_14_c >> 1) {
                    if ((unsigned int)*(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) < (unsigned int)local_14_c >> 2) {
                        *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) += local_20_c;
                    }
                    if (((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c || (unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c) && (unsigned int)*(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) >= (unsigned int)(local_14_c * 0x5a) / 0x190) {
                        *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) = (unsigned int)(local_14_c * 0x5a) / 0x190;
                    }
                }
            }
            local_c_g = 0;
            if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) >= local_14_c) {
                local_c_g |= 1;
            }
            else {
                local_c_g |= 2;
            }
            if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) >= (unsigned int)local_14_c >> 1) {
                if ((unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) >= local_14_c) {
                    local_c_g |= 4;
                }
                else {
                    if ((unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) > 0) {
                        local_c_g |= 8;
                    }
                    else {
                        local_c_g |= 0x10;
                    }
                }
            }
            if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) >= local_14_c && (unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) >= local_14_c && (unsigned int)*(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) >= (unsigned int)local_14_c >> 2) {
                *(char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) = *(unsigned char *)((char *)&local_d0_i + *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa * 4) + *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78);
                if (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa != *(int *)(local_4c_a + local_d4_i * 4)) {
                    local_c_g |= 0x20;
                    *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) = 0;
                    *(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) = *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78);
                    *(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) = *(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78);
                    if (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) >= 0x64) {
                        *(short *)(DAT_0069eea0 + local_d4_i * 2 + param_1 * 0xe78) = 0;
                        *(short *)(DAT_0069eeb8 + local_d4_i * 2 + param_1 * 0xe78) = 0;
                        *(short *)(DAT_0069eed0 + local_d4_i * 2 + param_1 * 0xe78) = 0;
                    }
                }
                else {
                    local_c_g |= 0x40;
                }
            }
            else {
                if ((unsigned int)*(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) > 0) {
                    local_c_g |= 0x40;
                }
            }
            local_1c = 0;
            if ((~local_c_g & 0x20) != 0) {
                local_e0_i = 0;
                local_e8_i = 0;
                local_ec = 0;
                local_e4_i = local_c_g;
                if ((unsigned int)*(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c) {
                    if (local_7c_a == 0) {
                        local_c_g |= 0x80;
                    }
                    else {
                        local_e0_i = (unsigned int)(local_14_c - *(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78)) / local_10_g;
                    }
                }
                if ((unsigned int)*(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78) < local_14_c) {
                    if (local_18_c == 0) {
                        local_c_g |= 0x100;
                    }
                    else {
                        local_e8_i = (unsigned int)(local_14_c - *(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78)) / local_78_b;
                    }
                }
                if ((unsigned int)*(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78) < (unsigned int)local_14_c >> 2) {
                    if (local_20_c == 0) {
                        local_c_g |= 0x200;
                    }
                    else {
                        local_ec = (unsigned int)(((unsigned int)local_14_c >> 2) - *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78)) / local_8;
                    }
                }
                if (local_c_g == local_e4_i) {
                    local_1c = (local_e8_i >> 1 > local_e0_i >> 1 ? local_e8_i >> 1 : local_e0_i >> 1) + (local_e8_i >> 1 > local_ec ? local_e8_i >> 1 : local_ec) + (local_e0_i >> 1);
                    switch (*(char *)(DAT_006b3d40 + FUN_00441650(param_1) * 0x4c)) {
                    case 0:
                    case 1:
                        local_1c = -3;
                        break;
                    case 2:
                    case 3:
                        if (DAT_0069eb24 < 6) {
                            local_1c = -2;
                        }
                        else {
                            local_1c = -1;
                        }
                        break;
                    case 4:
                    case 5:
                        local_1c += rand() * 0xa / 0x7fff - rand() * 5 / 0x7fff;
                        break;
                    case 6:
                    case 7:
                        local_1c += rand() * 6 / 0x7fff - rand() * 3 / 0x7fff;
                        break;
                    }
                }
            }
            if (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) > 0x64) {
                *(char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) = 0x64;
            }
            if (*(short *)(DAT_0069eea0 + local_d4_i * 2 + param_1 * 0xe78) != 0 || *(short *)(DAT_0069eeb8 + local_d4_i * 2 + param_1 * 0xe78) != 0 || *(short *)(DAT_0069eed0 + local_d4_i * 2 + param_1 * 0xe78) != 0) {
                FUN_004de2e0(param_1, 0, 1, 0, local_d4_i, local_c_g, local_1c, *(int *)(DAT_0069f05a + local_d4_i * 0xc + param_1 * 0xe78), *(int *)(DAT_0069f05e + local_d4_i * 0xc + param_1 * 0xe78), *(int *)(DAT_0069f062 + local_d4_i * 0xc + param_1 * 0xe78), local_14_c, *(int *)((char *)&local_d0_i + *(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) / 0xa * 4), -1);
            }
        }
        if (*(unsigned char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) > 0x64) {
            *(char *)(DAT_0069f050 + local_d4_i + param_1 * 0xe78) = 0x64;
        }
    }
}
