// MATCH: exact
// Oracle function at virtual address 0x00510680.

extern int DAT_00638ba8;
extern unsigned char DAT_00645dda;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern short DAT_0064745c;
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern int DAT_0067dbd0;
extern char DAT_0069cbb0[];
extern int FUN_004a0930();
extern int FUN_00522da0();

void FUN_00510680(void)
{
    int local_208;
    int local_204_l;
    int local_200_l;
    int local_1fc_l;
    int local_1f8_a;
    char local_1f4_a[4];
    char local_1f0[152];
    int local_158_k;
    char local_154[4];
    char local_150_l[152];
    int local_b8_h;
    int local_b4_h;
    int local_b0_h;
    int local_ac_g;
    int local_a8_h;
    int local_a4_h;
    char local_a0_h[4];
    char local_9c_p[152];
    int local_4_l;

    local_200_l = 0;
    local_a4_h = 0;
    local_158_k = 0;
    for (local_200_l = 0; local_200_l < 0x27; local_200_l++) {
        *(int *)(local_1f4_a + local_200_l * 4) = local_200_l;
        if (!(*(unsigned char *)(local_200_l * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(local_200_l * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0)) {
            *(int *)(local_154 + local_200_l * 4) = -3;
            *(int *)(local_a0_h + local_200_l * 4) = -3;
        }
        else {
            local_158_k++;
            *(int *)(local_154 + local_200_l * 4) = *(short *)(DAT_00651258 + ((&local_200_l)[0] + 0) * 0xe) * 0x1770 + *(short *)(DAT_0065125a + local_200_l * 0xe) * 0x64 + *(short *)(DAT_00651256 + local_200_l * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[local_200_l][0] / 0x64;
            *(int *)(local_a0_h + local_200_l * 4) = *(short *)(DAT_00651254 + local_200_l * 0xe);
        }
    }
    for (local_200_l = 0; local_200_l < 0x26; local_200_l++) {
        for (local_208 = 0; local_208 < 0x26; local_208++) {
            if (*(int *)(local_9c_p + local_208 * 4) > *(int *)(local_a0_h + local_208 * 4)) {
                local_1fc_l = *(int *)(local_150_l + local_208 * 4);
                *(int *)(local_150_l + local_208 * 4) = *(int *)(local_154 + local_208 * 4);
                *(int *)(local_154 + local_208 * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + local_208 * 4);
                *(int *)(local_9c_p + local_208 * 4) = *(int *)(local_a0_h + local_208 * 4);
                *(int *)(local_a0_h + local_208 * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + local_208 * 4);
                *(int *)(local_1f0 + local_208 * 4) = *(int *)(local_1f4_a + local_208 * 4);
                *(int *)(local_1f4_a + local_208 * 4) = local_b0_h;
                continue;
            }
            if (*(int *)(local_9c_p + local_208 * 4) == *(int *)(local_a0_h + local_208 * 4) && *(int *)(local_150_l + local_208 * 4) < *(int *)(local_154 + local_208 * 4)) {
                local_1fc_l = *(int *)(local_150_l + local_208 * 4);
                *(int *)(local_150_l + local_208 * 4) = *(int *)(local_154 + local_208 * 4);
                *(int *)(local_154 + local_208 * 4) = local_1fc_l;
                local_b0_h = *(int *)(local_9c_p + local_208 * 4);
                *(int *)(local_9c_p + local_208 * 4) = *(int *)(local_a0_h + local_208 * 4);
                *(int *)(local_a0_h + local_208 * 4) = local_b0_h;
                local_b0_h = *(int *)(local_1f0 + local_208 * 4);
                *(int *)(local_1f0 + local_208 * 4) = *(int *)(local_1f4_a + local_208 * 4);
                *(int *)(local_1f4_a + local_208 * 4) = local_b0_h;
                continue;
            }
        }
    }
    local_a8_h = *(short *)(DAT_00651258 + ((&DAT_0064745c)[0] + 0) * 0xe) * 0x1770 + *(short *)(DAT_0065125a + DAT_0064745c * 0xe) * 0x64 + *(short *)(DAT_00651256 + DAT_0064745c * 0xe) * 0x57e40 + ((short (*)[7])DAT_0065125c)[DAT_0064745c][0] / 0x64;
    DAT_00645dda = (char)local_158_k;
    for (local_204_l = 0; local_204_l < 0x27; local_204_l++) {
        *(short *)(local_204_l * 0x606 + DAT_00638ba8 + 0xc) = 0x1a;
    }
    for (local_204_l = 0; DAT_00645dda > local_204_l; local_204_l++) {
        local_b8_h = *(int *)(local_1f4_a + local_204_l * 4);
        *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0xc) = local_204_l;
        *(short *)(DAT_00651250 + local_b8_h * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x22);
        *(short *)(DAT_00651252 + local_b8_h * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x24);
        if (*(short *)(DAT_00651254 + DAT_0064745c * 0xe) - 1 <= *(short *)(DAT_00651254 + local_b8_h * 0xe) && local_204_l != 0) {
            local_b4_h = FUN_004a0930(local_b8_h, DAT_0064745c) * DAT_0067dbd0;
            *(unsigned int *)&local_b4_h >>= 1;
            local_1f8_a = (unsigned int)local_b4_h / 0x8ca0;
            local_b4_h -= local_1f8_a * 0x8ca0;
            local_4_l = (unsigned int)local_b4_h / 0x258;
            local_b4_h -= local_4_l * 0x258;
            local_ac_g = local_b4_h;
            *(short *)(DAT_0065125c + local_b8_h * 0xe) = *(short *)(DAT_0065125c + DAT_0064745c * 0xe);
            *(short *)(DAT_0065125a + local_b8_h * 0xe) = *(short *)(DAT_0065125a + DAT_0064745c * 0xe);
            *(short *)(DAT_00651258 + local_b8_h * 0xe) = *(short *)(DAT_00651258 + DAT_0064745c * 0xe);
            *(short *)(DAT_00651256 + local_b8_h * 0xe) = *(short *)(DAT_00651256 + DAT_0064745c * 0xe);
            *(short *)(DAT_0065125c + local_b8_h * 0xe) = *(short *)(DAT_0065125c + local_b8_h * 0xe) + local_ac_g;
            if (*(short *)(DAT_0065125c + local_b8_h * 0xe) >= 0x3e8) {
                *(short *)(DAT_0065125c + local_b8_h * 0xe) = *(short *)(DAT_0065125c + local_b8_h * 0xe) - 0x3e8;
                (*(short *)(DAT_0065125a + local_b8_h * 0xe))++;
            }
            *(short *)(DAT_0065125a + local_b8_h * 0xe) = *(short *)(DAT_0065125a + local_b8_h * 0xe) + local_4_l;
            if (*(short *)(DAT_0065125a + local_b8_h * 0xe) >= 0x3c) {
                *(short *)(DAT_0065125a + local_b8_h * 0xe) = *(short *)(DAT_0065125a + local_b8_h * 0xe) - 0x3c;
                (*(short *)(DAT_00651258 + local_b8_h * 0xe))++;
            }
            *(short *)(DAT_00651258 + local_b8_h * 0xe) = *(short *)(DAT_00651258 + local_b8_h * 0xe) + local_1f8_a;
            if (*(short *)(DAT_00651258 + local_b8_h * 0xe) >= 0x3c) {
                *(short *)(DAT_00651258 + local_b8_h * 0xe) = *(short *)(DAT_00651258 + local_b8_h * 0xe) - 0x3c;
                (*(short *)(DAT_00651256 + local_b8_h * 0xe))++;
            }
            *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ea) = *(short *)(DAT_00651256 + local_b8_h * 0xe);
            *(short *)(DAT_0066dc46 + local_204_l * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ea);
            *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ec) = *(short *)(DAT_00651258 + local_b8_h * 0xe);
            *(short *)(DAT_0066dc48 + local_204_l * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ec);
            *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ee) = *(short *)(DAT_0065125a + local_b8_h * 0xe);
            *(short *)(DAT_0066dc4a + local_204_l * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ee);
            *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4f0) = *(short *)(DAT_0065125c + local_b8_h * 0xe);
            *(short *)(DAT_0066dc4c + local_204_l * 0xe) = *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4f0);
        }
        FUN_00522da0((int)DAT_0069cbb0, local_b8_h, *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x4f0), *(unsigned char *)(local_b8_h * 0x606 + DAT_00638ba8 + 0x21));
    }
}
