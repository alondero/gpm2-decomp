// MATCH: exact
// Oracle function at virtual address 0x0045c0a0.

extern int DAT_00638ba8;
extern short DAT_0066d16a;
extern char DAT_006907e0[];
extern short DAT_0069cefa;
extern char DAT_0069def2[];
extern char DAT_0069df02[];
extern char DAT_0069df06[];
extern char DAT_0069eb35[];
extern char DAT_0069eb3b[];
extern char DAT_0069eb3c[];
extern char DAT_0069eb44[];
extern char DAT_0069eb48[];
extern char DAT_0069ec06[];
extern char DAT_0069f050[];
extern char DAT_0069f052[];
extern char DAT_0069f053[];
extern char DAT_0069f054[];
extern char DAT_0069f055[];
extern char DAT_0069f056[];
extern char DAT_0069f057[];
extern char DAT_0069f058[];
extern char DAT_0069f16c[];
extern char DAT_0069f62a[];
extern char DAT_0069f62c[];
extern unsigned char DAT_006ac4d3;
extern unsigned char DAT_006adb1e;
extern char DAT_006adb2c[];
extern char DAT_006adb34[];
extern char DAT_006b4780[];
extern char DAT_00715f80[];
extern unsigned char DAT_00715f83;
extern unsigned char DAT_00715f84;
extern unsigned char DAT_00715f85;
extern unsigned char DAT_00715f86;
extern unsigned char DAT_00715f87;
extern unsigned char DAT_00715f8b;
extern unsigned char DAT_00715f8c;
extern unsigned char DAT_00715f8d;
extern unsigned char DAT_00715f8e;
extern unsigned char DAT_00715f91;
extern unsigned char DAT_00715f92;
struct block_144 { char bytes[144]; };
extern int FUN_004417d0();
extern int FUN_00456dc0();
extern int FUN_00457d80();
extern int FUN_0046d020();
extern int FUN_0049d640();
extern int FUN_004ce400();
extern int FUN_004d1cb0();
extern int FUN_004d1d60();
extern int FUN_004e26c0();
extern int FUN_004e2760();
extern int FUN_005235a0();

void FUN_0045c0a0(int param_1)
{
    int local_d0_i;
    int local_c8_h;
    int local_cc_g;
    char local_c4_h[4];
    int local_c0_h;
    int local_bc_f;
    int local_b8_h;
    int local_b4_h;
    int local_b0_h;
    int local_d4_j;
    int local_d8;
    int local_ac_g;
    char local_a8_h[132];
    int local_dc_j;
    int local_e4_m;
    int local_24_b;
    char local_20_b[8];
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_e0_m;
    int local_4_l;

    local_10_f = 0;
    local_8 = DAT_00715f8e * 0xa;
    local_8 += DAT_00715f8d * 7;
    local_8 += DAT_00715f8b * 5;
    local_8 += DAT_00715f91 * 3;
    local_8 += DAT_00715f8c;
    local_8 += DAT_00715f92;
    for (local_dc_j = 0; local_dc_j < 0xd; local_dc_j++) {
        for (local_e4_m = 0; local_e4_m < 3; local_e4_m++) {
            *(struct block_144 *)local_a8_h = *(struct block_144 *)(DAT_006b4780 + local_dc_j * 0x1b0 + local_e4_m * 0x90);
            local_d4_j = (int)(DAT_006b4780 + local_dc_j * 0x1b0 + local_e4_m * 0x90);
            for (local_d8 = 0; local_d8 < 0x13; local_d8++) {
                local_b8_h = FUN_00456dc0(local_dc_j, local_e4_m, local_d8, 0, 2);
                if (((unsigned char (*)[16])(DAT_0069f16c + local_dc_j * 0xe78 + local_b8_h))[local_d8][0] != local_b8_h) {
                    for (local_c8_h = 0; *(unsigned char *)(DAT_00715f80 + local_d8) > local_c8_h; local_c8_h++) {
                        if (((unsigned char (*)[16])(DAT_0069f16c + local_dc_j * 0xe78 + local_c8_h))[local_d8][0] != local_c8_h) {
                            break;
                        }
                    }
                    FUN_00456dc0(local_dc_j, local_e4_m, local_d8, local_c8_h, 1);
                }
            }
            local_d0_i = (int)(DAT_006907e0 + local_dc_j * 0x24 + local_e4_m * 0xc);
            local_c_g = FUN_004417d0(local_dc_j, local_e4_m) - 1;
            *(int *)(local_d4_j + 0x84) = 0;
            local_24_b = 0;
            local_18_b = *(short *)(DAT_0069def2 + (*(unsigned char *)(DAT_0069eb35 + local_dc_j * 0xe78) << 5));
            if (local_18_b < 0x2c6) {
                local_18_b += (0x2c6 - local_18_b) / 3;
            }
            local_c0_h = local_18_b * 0xa / 0x23;
            local_c0_h = local_c0_h * 0x5d;
            local_c0_h -= *(unsigned char *)(DAT_0069eb44 + local_dc_j * 0xe78) * 0xf;
            local_c0_h -= *(unsigned char *)(DAT_0069eb3c + local_dc_j * 0xe78) * 0x14;
            local_c0_h -= *(unsigned char *)(DAT_0069eb48 + local_dc_j * 0xe78) * 0xa;
            if (*(char *)(DAT_0069df02 + (*(unsigned char *)(DAT_0069eb35 + local_dc_j * 0xe78) << 5)) != *(unsigned char *)(DAT_0069eb48 + local_dc_j * 0xe78)) {
                local_c0_h -= 0x14;
            }
            if (*(unsigned char *)(DAT_0069eb3b + local_dc_j * 0xe78) == 1 && *(unsigned char *)(DAT_0069ec06 + local_dc_j * 0xe78) == 0) {
                local_c0_h -= 0xfa;
            }
            if ((DAT_0069cefa + 0x64 + 0) < *(short *)(local_d4_j + 0x74) && (local_c0_h -= (*(short *)(local_d4_j + 0x74) - (DAT_0069cefa + 0x64)) * 0xc) < 0) {
                local_c0_h = 0x2328;
            }
            local_c0_h -= (DAT_00715f86 - *(unsigned char *)(local_d4_j + 6)) * 0x1e;
            local_c0_h -= (DAT_00715f85 - *(unsigned char *)(local_d4_j + 5)) * 0x46;
            if ((*(unsigned short *)(local_d4_j + 0x14) & 4) != 0) {
                local_c0_h += *(unsigned char *)(DAT_0069f052 + local_dc_j * 0xe78) * 0xa + 0x1f4;
            }
            if (*(unsigned char *)(DAT_0069eb3b + local_dc_j * 0xe78) == 1) {
                *(char *)(local_d4_j + 0x8d) = 0;
                if (param_1 != 0 && local_c_g != -1) {
                    local_c8_h = *(char *)(DAT_006adb2c + local_c_g * 0xae);
                    for (local_d8 = 0; local_d8 < 4; local_d8++) {
                        local_b0_h = FUN_004d1cb0(DAT_006ac4d3, local_c8_h, local_d8);
                        if (*(unsigned char *)(local_d8 + local_d4_j + 0x89) > local_b0_h) {
                            *(char *)(local_d4_j + 0x8d) = (*(unsigned char *)(local_d8 + local_d4_j + 0x89) - (unsigned char)local_b0_h) + *(unsigned char *)(local_d4_j + 0x8d);
                            *(int *)(local_d4_j + 0x84) |= 0x800;
                        }
                        else {
                            if (*(unsigned char *)(local_d8 + local_d4_j + 0x89) < local_b0_h) {
                                *(char *)(local_d4_j + 0x8d) = (local_b0_h - *(unsigned char *)(local_d8 + local_d4_j + 0x89)) + *(unsigned char *)(local_d4_j + 0x8d);
                                *(int *)(local_d4_j + 0x84) |= 0x800;
                            }
                        }
                    }
                }
                local_c0_h -= *(unsigned char *)(local_d4_j + 0x8d) * 0x64;
            }
            if (*(unsigned char *)(DAT_0069eb3b + local_dc_j * 0xe78) == 1) {
                for (local_d8 = 0; local_d8 < 0x13; local_d8++) {
                    if (*(unsigned char *)(local_d8 + local_d4_j + 0x56) == 0 && FUN_004ce400(local_dc_j, local_e4_m, local_d8) != 0) {
                        local_c0_h -= 0x3c;
                    }
                }
                if (*(unsigned short *)(DAT_0069f62a + local_dc_j * 0xe78) < 0x12c) {
                    local_c0_h -= (0x12c - *(unsigned short *)(DAT_0069f62a + local_dc_j * 0xe78)) / 2;
                }
                if (*(unsigned short *)(DAT_0069f62c + local_dc_j * 0xe78) < 0x64) {
                    local_c0_h -= (0x64 - *(unsigned short *)(DAT_0069f62c + local_dc_j * 0xe78)) * 3 / 2;
                }
            }
            local_4_l = *(short *)(DAT_0069df06 + (*(unsigned char *)(DAT_0069eb35 + local_dc_j * 0xe78) << 5));
            local_4_l -= (DAT_00715f86 - *(unsigned char *)(local_d4_j + 6)) * 0x32;
            if ((*(unsigned short *)(local_d4_j + 0x14) & 4) != 0) {
                local_4_l += *(unsigned char *)(DAT_0069f052 + local_dc_j * 0xe78) * 5 + 0x1f4;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 0x20) != 0 && (*(unsigned short *)(local_d4_j + 0x14) & 0x40) == 0) {
                local_4_l += *(unsigned char *)(DAT_0069f055 + local_dc_j * 0xe78) + 0x32;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 0x40) != 0) {
                local_4_l += *(unsigned char *)(DAT_0069f056 + local_dc_j * 0xe78) * 0x19 / 0xa + 0x7d;
            }
            local_b4_h = 0;
            local_ac_g = 0;
            local_b4_h += ((DAT_00715f87 - *(unsigned char *)(local_d4_j + 8)) + 1) * 0xf;
            local_b4_h += ((DAT_00715f83 - *(unsigned char *)(local_d4_j + 3)) + 1) * 0x1e;
            local_b4_h += ((DAT_00715f84 - *(unsigned char *)(local_d4_j + 4)) + 1) * 0x3c;
            if (*(unsigned char *)(DAT_0069eb3b + local_dc_j * 0xe78) == 1 && param_1 != 0 && local_c_g >= 0 && *(char *)(DAT_006adb34 + local_c_g * 0xae) < 2) {
                local_b4_h += 0x1f4;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 8) != 0) {
                local_b4_h -= *(unsigned char *)(DAT_0069f053 + local_dc_j * 0xe78) * 0xa;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 0x80) != 0) {
                local_b4_h -= *(unsigned char *)(DAT_0069f057 + local_dc_j * 0xe78) * 0x19;
            }
            local_14_b = 0;
            local_bc_f = 0;
            local_14_b += *(unsigned char *)(local_d4_j + 0xe) * 0xa;
            local_14_b += *(unsigned char *)(local_d4_j + 0xd) * 7;
            local_14_b += *(unsigned char *)(local_d4_j + 0xb) * 5;
            local_14_b += *(unsigned char *)(local_d4_j + 0x11) * 3;
            local_14_b += *(unsigned char *)(local_d4_j + 0xc);
            local_14_b += *(unsigned char *)(local_d4_j + 0x12);
            local_14_b -= (5 - *(unsigned char *)(local_d4_j + 0xf)) * 5;
            local_bc_f += *(unsigned char *)(local_d4_j + 0xe) * 0xa;
            local_bc_f += *(unsigned char *)(local_d4_j + 0xd) * 7;
            local_bc_f += *(unsigned char *)(local_d4_j + 0xb) * 5;
            local_bc_f += *(unsigned char *)(local_d4_j + 0x11) * 3;
            local_bc_f += *(unsigned char *)(local_d4_j + 0xc);
            local_bc_f += *(unsigned char *)(local_d4_j + 0x12);
            if (*(short *)(local_d4_j + 0x7a) != DAT_006adb1e) {
                local_14_b -= 0x32;
                local_bc_f -= 0x32;
                *(int *)(local_d4_j + 0x84) |= 1;
            }
            local_e0_m = local_14_b * -0x3e8 / local_8 + 0x3e8;
            if (local_e0_m > 0) {
                local_b4_h += local_e0_m;
            }
            local_e0_m = local_bc_f * -0x3e8 / local_8 + 0x3e8;
            if (local_e0_m > 0) {
                local_ac_g += local_e0_m;
            }
            local_c8_h = *(short *)(local_d4_j + 0x1a);
            if (FUN_004d1d60(DAT_0066d16a) == FUN_00457d80(local_c8_h)) {
            }
            else {
                local_c0_h -= 0x2bc;
            }
            if (local_c8_h < -0x5a) {
                local_c8_h = 0xb4;
            }
            if (local_c8_h < 0) {
                local_c8_h = 0;
            }
            if (local_c8_h < 0xa) {
                *(int *)(local_d4_j + 0x84) |= 4;
            }
            else {
                if (local_c8_h < 0x5a) {
                    local_c8_h = (0x5a - local_c8_h) / 7;
                    local_b4_h += local_c8_h * 0xaa / 0x50;
                    local_4_l += local_c8_h * 0xaa / 0x50;
                }
                else {
                    if (local_c8_h > 0xaa) {
                        *(int *)(local_d4_j + 0x84) |= 8;
                    }
                    else {
                        if (local_c8_h > 0x5a) {
                            local_c8_h = (local_c8_h - 0x5a) / 7;
                            local_b4_h -= local_c8_h * 0xaa / 0x50;
                            local_4_l -= local_c8_h * 0xaa / 0x50;
                        }
                    }
                }
            }
            if (*(unsigned char *)(DAT_0069eb3b + local_dc_j * 0xe78) == 1) {
                local_cc_g = FUN_004e26c0(local_dc_j, local_e4_m);
                local_c8_h = *(short *)(local_d4_j + 0x2c);
                if (local_cc_g > local_c8_h) {
                    local_b4_h += (local_cc_g - local_c8_h) * 0x3e8 / 0x12c;
                }
                else {
                    local_b4_h += (local_c8_h - local_cc_g) * 0x3e8 / 0x12c;
                }
                if (*(short *)(local_d4_j + 0x76) > 0) {
                    local_cc_g = *(short *)(local_d4_j + 0x72) - FUN_0046d020(local_dc_j, local_e4_m);
                    if (local_cc_g > 0) {
                        local_b4_h += local_cc_g * 0x1f4 / 0x1e;
                    }
                    else {
                        if (local_cc_g < 0) {
                            local_b4_h += -(local_cc_g * 0x1f4 / 0x1e);
                        }
                    }
                }
                *(int *)local_c4_h = FUN_0049d640(0, *(short *)(local_d4_j + 0x16), *(short *)(local_d4_j + 0x18));
                local_b4_h -= *(short *)((local_c4_h + 2)) * 0x2d;
                local_c0_h += *(short *)local_c4_h * 0x3c;
                local_c8_h = FUN_004e2760(local_dc_j, local_e4_m);
                if (local_c8_h > 0) {
                    local_c0_h -= local_c8_h * 0x3e8;
                }
                if (*(short *)(local_d4_j + 0x74) > 0x29e) {
                    local_c0_h -= (*(short *)(local_d4_j + 0x74) - 0x29e) * 0x14;
                }
                else {
                    if (*(short *)(local_d4_j + 0x74) < 0x29e) {
                        local_c0_h += (0x29e - *(short *)(local_d4_j + 0x74)) * 0xa;
                    }
                }
                if (*(short *)(local_d4_j + 0x7a) != DAT_006adb1e) {
                    local_c0_h -= 0x3e8;
                }
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 0x10) != 0) {
                local_b4_h -= *(unsigned char *)(DAT_0069f054 + local_dc_j * 0xe78) * 0x32;
                local_ac_g -= *(unsigned char *)(DAT_0069f054 + local_dc_j * 0xe78) * 0x32;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 1) != 0) {
                local_b4_h -= *(unsigned char *)(DAT_0069f050 + local_dc_j * 0xe78) * 0x32 + 0x64;
            }
            if ((*(unsigned short *)(local_d4_j + 0x14) & 0x100) != 0) {
                local_b4_h -= *(unsigned char *)(DAT_0069f058 + local_dc_j * 0xe78) * 0x32 + 0x12c;
            }
            if (local_b4_h < 0) {
                local_b4_h = 0;
            }
            *(struct block_144 *)(DAT_006b4780 + local_dc_j * 0x1b0 + local_e4_m * 0x90) = *(struct block_144 *)local_a8_h;
            *(short *)(local_d4_j + 0x82) = local_c0_h;
            *(short *)(local_d4_j + 0x7c) = local_b4_h;
            *(short *)(local_d4_j + 0x7e) = local_ac_g;
            if (local_4_l < 0x384) {
                local_4_l = 0x384 - (0x384 - local_4_l) / 4;
            }
            *(short *)(local_d4_j + 0x80) = local_4_l;
        }
    }
    if (DAT_00638ba8 != 0) {
        FUN_005235a0();
    }
}
