// MATCH: exact
// Oracle function at virtual address 0x0050f5f0.

extern int DAT_00638ba8;
extern char DAT_00651254[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_00651258[];
extern char DAT_00651256[];
extern short DAT_0066d26a;
extern int DAT_0067dbd0;
extern short DAT_006811a0;
extern char DAT_0069cbb0[];
extern unsigned char DAT_006ac4cc;
extern unsigned char DAT_006ac4cd;
extern unsigned short DAT_006ac4ce;
extern int FUN_00522c70();
extern int FUN_00522ca0();
extern int rand();

void FUN_0050f5f0(int param_1)
{
    int local_200_o;
    int local_ac_g;
    int local_1fc;
    int local_1f8_d;
    char local_148_m[4];
    int local_1f4_d;
    int local_1ec_b;
    char local_1e8_c[4];
    char local_1e4_d[152];
    int local_14c_l;
    int local_1f0_e;
    char local_144_m[152];
    int local_a8_h;
    int local_a4_h;
    int local_a0_h;
    char local_9c_p[4];
    char local_98_a[152];

    local_14c_l = 0;
    if (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 4) >> 1 <= DAT_006811a0) {
        local_200_o = DAT_006811a0 - (*(short *)(param_1 * 0x606 + DAT_00638ba8 + 4) >> 1);
    }
    else {
        local_200_o = 1;
    }
    local_ac_g = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x1e) - *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x21);
    local_a4_h = DAT_006ac4ce + (DAT_006ac4cc * 0x3c + DAT_006ac4cd) * 0x3e8;
    local_a0_h = (local_200_o + 0) * DAT_0067dbd0;
    local_a0_h += local_ac_g * local_a4_h;
    for (local_1f8_d = 0; DAT_0066d26a > local_1f8_d; local_1f8_d++) {
        if (*(unsigned char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x514) < 8) {
            local_1fc = *(short *)(DAT_0065125c + local_1f8_d * 0xe) + ((*(short *)(DAT_00651256 + local_1f8_d * 0xe) * 0x3c + *(short *)(DAT_00651258 + local_1f8_d * 0xe)) * 0x3c + *(short *)(DAT_0065125a + local_1f8_d * 0xe)) * 0x3e8;
            local_1fc += *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4e8) + (*(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4e4) * 0x3c + *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4e6)) * 0x3e8;
            local_1fc += (DAT_006811a0 - (*(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 4) >> 1)) * DAT_0067dbd0;
            local_1fc += local_ac_g * local_a4_h;
            local_1fc += rand() * 0xa / 0x7fff;
            *(char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x21) = *(unsigned char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x21) + local_ac_g;
            if (*(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 6) == 0x87 && (*(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 8) == 0x86 || *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 8) == 0x85)) {
                (*(char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x21))--;
            }
            *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4f0) = (unsigned int)local_1fc % 0x3e8;
            *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ee) = (unsigned int)((unsigned int)local_1fc / 0x3e8) % 0x3c;
            *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ec) = (unsigned int)((unsigned int)local_1fc / 0xea60) % 0x3c;
            *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ea) = (unsigned int)((unsigned int)local_1fc / 0x36ee80) % 0x3c;
        }
        else {
            if (*(unsigned char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0) {
            }
        }
    }
    for (local_1f0_e = 0; local_1f0_e < 0x27; local_1f0_e++) {
        *(int *)(local_1e8_c + local_1f0_e * 4) = local_1f0_e;
        if (!(*(unsigned char *)(local_1f0_e * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(local_1f0_e * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0)) {
            *(int *)(local_148_m + local_1f0_e * 4) = -3;
            *(int *)(local_9c_p + local_1f0_e * 4) = -3;
        }
        else {
            local_14c_l++;
            *(int *)(local_148_m + local_1f0_e * 4) = *(short *)(DAT_0065125a + ((&local_1f0_e)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651256 + local_1f0_e * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + local_1f0_e * 0xe) / 0x64 + *(short *)(DAT_00651258 + local_1f0_e * 0xe) * 0x1770;
            *(int *)(local_9c_p + local_1f0_e * 4) = *(short *)(DAT_00651254 + local_1f0_e * 0xe);
        }
    }
    for (local_1f0_e = 0; local_1f0_e < 0x26; local_1f0_e++) {
        for (local_1f4_d = 0; local_1f4_d < 0x26; local_1f4_d++) {
            if (*(int *)(local_98_a + local_1f4_d * 4) > *(int *)(local_9c_p + local_1f4_d * 4)) {
                local_1ec_b = *(int *)(local_144_m + local_1f4_d * 4);
                *(int *)(local_144_m + local_1f4_d * 4) = *(int *)(local_148_m + local_1f4_d * 4);
                *(int *)(local_148_m + local_1f4_d * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + local_1f4_d * 4);
                *(int *)(local_98_a + local_1f4_d * 4) = *(int *)(local_9c_p + local_1f4_d * 4);
                *(int *)(local_9c_p + local_1f4_d * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + local_1f4_d * 4);
                *(int *)(local_1e4_d + local_1f4_d * 4) = *(int *)(local_1e8_c + local_1f4_d * 4);
                *(int *)(local_1e8_c + local_1f4_d * 4) = local_a8_h;
                continue;
            }
            if (*(int *)(local_98_a + local_1f4_d * 4) == *(int *)(local_9c_p + local_1f4_d * 4) && *(int *)(local_144_m + local_1f4_d * 4) < *(int *)(local_148_m + local_1f4_d * 4)) {
                local_1ec_b = *(int *)(local_144_m + local_1f4_d * 4);
                *(int *)(local_144_m + local_1f4_d * 4) = *(int *)(local_148_m + local_1f4_d * 4);
                *(int *)(local_148_m + local_1f4_d * 4) = local_1ec_b;
                local_a8_h = *(int *)(local_98_a + local_1f4_d * 4);
                *(int *)(local_98_a + local_1f4_d * 4) = *(int *)(local_9c_p + local_1f4_d * 4);
                *(int *)(local_9c_p + local_1f4_d * 4) = local_a8_h;
                local_a8_h = *(int *)(local_1e4_d + local_1f4_d * 4);
                *(int *)(local_1e4_d + local_1f4_d * 4) = *(int *)(local_1e8_c + local_1f4_d * 4);
                *(int *)(local_1e8_c + local_1f4_d * 4) = local_a8_h;
                continue;
            }
        }
    }
    FUN_00522c70((int)DAT_0069cbb0);
    for (local_1f0_e = 0; local_1f0_e < local_14c_l; local_1f0_e++) {
        local_1f8_d = *(int *)(local_1e8_c + local_1f0_e * 4);
        FUN_00522ca0((int)DAT_0069cbb0, local_1f8_d, *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x4f0), *(unsigned char *)(local_1f8_d * 0x606 + DAT_00638ba8 + 0x21));
    }
}
