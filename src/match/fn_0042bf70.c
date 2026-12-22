// MATCH: exact
// Oracle function at virtual address 0x0042bf70.

extern char DAT_006b2250[];
extern char DAT_006b2254[];
extern char DAT_006b3690[];
extern char DAT_006b3940[];
extern char DAT_006b9560[];
extern short DAT_006dc7e0;
extern char DAT_006e89ef;
extern unsigned char DAT_00715f8f;
extern char DAT_00715fc0[];
extern char DAT_00716050[];
extern char DAT_007160f0[];
extern char DAT_007162f8[];
extern char DAT_00716308[];
extern char DAT_0071cd30[];
extern char DAT_0071cd88[];
extern char DAT_0071ce00[];
extern char DAT_0071d168[];
extern char DAT_0071d940[];
extern char DAT_0071ddf8[];
extern char DAT_0071dea0[];
extern char DAT_0071df40[];
extern char DAT_0071dfc0[];
extern char DAT_0071e058[];
extern char DAT_0071e110[];
extern char DAT_0071e1a0[];
extern char DAT_0071e380[];
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int FUN_00403340();
extern int FUN_00411d80();
extern int FUN_0042cbc0();
extern int FUN_0042cbf0();
extern int FUN_0042cc20();
extern int FUN_0043a250();
extern int FUN_0043ae60();
extern int FUN_0043b340();
extern int FUN_00477ad0();
extern int FUN_00537cf0();
extern int strcpy();
extern int strlen();

void FUN_0042bf70(void)
{
    int local_128_l;
    int local_124_l;
    int local_120;
    int local_11c_k;
    int local_118_l;
    int local_114_p;
    int local_110_p;
    int local_10c_k;
    int local_108_p;
    int local_104_p;
    int local_100_p;
    int local_fc_b;
    int local_f8_g;
    int local_f4_g;
    int local_f0_h;
    int local_ec_b;
    int local_e8_g;
    int local_e4_h;
    int local_e0_h;
    int local_dc_f;
    int local_d8_h;
    int local_d4_h;
    int local_d0_h;
    int local_cc_f;
    int local_c8_h;
    char local_c4_h[32];
    int local_a4_h;
    int local_a0_h;
    int local_9c_p;
    int local_98_a;
    int local_94_a;
    int local_90_a;
    int local_8c_p;
    int local_88_a;
    int local_84_a;
    int local_80_a;
    int local_7c_p;
    int local_78_a;
    int local_74_a;
    int local_70_a;
    int local_6c_p;
    char local_68_a[32];
    char local_48_b[4];
    char local_44_b[4];
    int local_40_b;
    char local_3c_p[8];
    int local_34_b;
    char local_30_b[8];
    char local_28_b[4];
    char local_24_b[4];
    char local_20_b[4];
    char local_1c_a[4];
    char local_18_b[4];
    char local_14_b[4];
    char local_10_f[4];
    char local_c_g[4];
    char local_8[4];
    char local_4_l[4];

    local_11c_k = 0xa;
    local_118_l = 5;
    local_114_p = 5;
    local_110_p = 5;
    local_10c_k = 0xa;
    local_108_p = 0xa;
    local_104_p = 5;
    local_100_p = 5;
    local_fc_b = 5;
    local_f8_g = 0xa;
    local_f4_g = 0xa;
    local_f0_h = 0xa;
    local_ec_b = 1;
    local_e8_g = 1;
    local_e4_h = 1;
    local_e0_h = 1;
    local_dc_f = 1;
    local_d8_h = 1;
    local_d4_h = 1;
    local_d0_h = 1;
    local_cc_f = 1;
    local_c8_h = 1;
    memset(local_c4_h, 0, 0x20);
    local_98_a = 1;
    local_94_a = 2;
    local_90_a = 2;
    local_8c_p = 2;
    local_88_a = 1;
    local_84_a = 4;
    local_80_a = 2;
    local_7c_p = 3;
    local_78_a = 4;
    local_74_a = 3;
    local_70_a = 2;
    local_6c_p = 3;
    memset(local_68_a, 0, 0x20);
    *(char *)local_48_b = 0x80;
    *(char *)((local_48_b + 1)) = 0x80;
    *(char *)((local_48_b + 2)) = 0x80;
    *(char *)((local_48_b + 3)) = 0x80;
    *(char *)local_44_b = 0x80;
    *(char *)((local_44_b + 1)) = 0;
    *(char *)local_3c_p = 0x81;
    *(char *)((local_3c_p + 1)) = 0;
    *(int *)((local_3c_p + 2)) = 0;
    *(char *)((local_3c_p + 6)) = 0x80;
    *(char *)((local_3c_p + 7)) = 0;
    local_34_b = 0;
    *(char *)local_30_b = 0x80;
    *(char *)((local_30_b + 1)) = 0x81;
    *(char *)((local_30_b + 2)) = 0;
    memset(((local_30_b + 3)), 0, 3);
    *(char *)((local_30_b + 6)) = 0x80;
    *(char *)((local_30_b + 7)) = 0x80;
    *(char *)local_28_b = 0;
    memset(((local_28_b + 1)), 0, 3);
    *(char *)local_24_b = 0x80;
    *(char *)((local_24_b + 1)) = 0x80;
    *(char *)((local_24_b + 2)) = 0x81;
    *(char *)((local_24_b + 3)) = 0;
    *(short *)local_20_b = 0;
    *(char *)((local_20_b + 2)) = 0x80;
    *(char *)((local_20_b + 3)) = 0x80;
    *(char *)local_1c_a = 0x80;
    *(char *)((local_1c_a + 1)) = 0;
    *(short *)((local_1c_a + 2)) = 0;
    *(char *)local_18_b = 0x80;
    *(char *)((local_18_b + 1)) = 0x80;
    *(char *)((local_18_b + 2)) = 0x80;
    *(char *)((local_18_b + 3)) = 0x81;
    *(char *)local_14_b = 0;
    *(char *)((local_14_b + 1)) = 0;
    *(char *)((local_14_b + 2)) = 0x80;
    *(char *)((local_14_b + 3)) = 0x80;
    *(char *)local_10_f = 0x80;
    *(char *)((local_10_f + 1)) = 0x80;
    *(char *)((local_10_f + 2)) = 0;
    *(char *)((local_10_f + 3)) = 0;
    *(char *)local_c_g = 0x80;
    *(char *)((local_c_g + 1)) = 0x80;
    *(char *)((local_c_g + 2)) = 0x80;
    *(char *)((local_c_g + 3)) = 0x80;
    *(char *)local_8 = 0x81;
    *(char *)((local_8 + 1)) = 0;
    *(char *)((local_8 + 2)) = 0x80;
    *(char *)((local_8 + 3)) = 0x80;
    *(char *)local_4_l = 0x80;
    *(char *)((local_4_l + 1)) = 0x80;
    *(char *)((local_4_l + 2)) = 0x80;
    *(char *)((local_4_l + 3)) = 0;
    DAT_006dc7e0 = 0;
    FUN_00403340((int)DAT_007162f8, (int)DAT_006b9560, 0x10e0);
    FUN_0043b340();
    FUN_0043ae60();
    for (local_124_l = 0; local_124_l < 0x32; local_124_l++) {
        FUN_00477ad0((int)(DAT_006b3940 + local_124_l * 0x14), (int)(DAT_006b3940 + local_124_l * 0x14));
    }
    for (local_124_l = 0; local_124_l < 0x1a; local_124_l++) {
        FUN_00477ad0(*(int *)(DAT_0071e380 + local_124_l * 4), *(int *)(DAT_0071e380 + local_124_l * 4));
    }
    for (local_124_l = 0; local_124_l < 0xd; local_124_l++) {
        FUN_00477ad0(*(int *)(DAT_0071d168 + local_124_l * 4), *(int *)(DAT_0071d168 + local_124_l * 4));
        FUN_00477ad0((int)(DAT_006b3690 + local_124_l * 0x14), (int)(DAT_006b3690 + local_124_l * 0x14));
    }
    for (local_124_l = 0; local_124_l < 5; local_124_l++) {
        strcpy(*(int *)(DAT_00715fc0 + local_124_l * 4), (int)local_48_b);
        *(char *)(*(int *)(DAT_00715fc0 + local_124_l * 4) + local_124_l + 1) = 0;
        strcpy(*(int *)(DAT_0071cd88 + local_124_l * 4), *(int *)(DAT_00715fc0 + local_124_l * 4));
    }
    for (local_124_l = 0; local_124_l < 0xa; local_124_l++) {
        strcpy(*(int *)(DAT_00716050 + local_124_l * 4), (int)(local_3c_p + local_124_l * 6));
        strcpy(*(int *)(DAT_0071cd30 + local_124_l * 4), *(int *)(DAT_00716050 + local_124_l * 4));
        strcpy(*(int *)(DAT_0071ce00 + local_124_l * 4), *(int *)(DAT_00716050 + local_124_l * 4));
        strcpy(*(int *)(DAT_007160f0 + local_124_l * 4), *(int *)(DAT_00716050 + local_124_l * 4));
        for (local_128_l = 0; strlen(*(int *)(DAT_00716050 + local_124_l * 4)) > local_128_l; local_128_l++) {
            *(char *)(*(int *)(DAT_007160f0 + local_124_l * 4) + local_128_l) = *(char *)(*(int *)(DAT_007160f0 + local_124_l * 4) + local_128_l) + 2;
        }
    }
    FUN_00537cf0();
    for (local_128_l = 0; local_128_l < 0x13; local_128_l++) {
        local_40_b = 3;
        local_a4_h = 2;
        switch (local_128_l) {
        case 0:
            local_a0_h = 0x1f4;
            local_9c_p = 0xc8;
            local_120 = 0x3e8;
            local_40_b = 4;
            break;
        case 1:
            local_a0_h = 0xfa;
            local_9c_p = 0x32;
            local_120 = 0x32;
            local_40_b = 2;
            break;
        case 2:
            local_a0_h = 0x1388;
            local_9c_p = 0x3e8;
            local_120 = 0x3e8;
            break;
        case 3:
            local_a0_h = 0x3e8;
            local_9c_p = 0x1f4;
            local_120 = 0xfa;
            break;
        case 4:
            local_a0_h = 0x1f4;
            local_9c_p = 0x96;
            local_120 = 0x64;
            break;
        case 5:
            local_a0_h = 0x3e8;
            local_9c_p = 0x9c4;
            local_120 = 0x7d0;
            local_40_b = 4;
            break;
        case 6:
            local_a0_h = 0x2ee;
            local_9c_p = 0x64;
            local_120 = 0x64;
            local_40_b = 4;
            break;
        case 8:
            local_a0_h = 0xfa;
            local_9c_p = 0x64;
            local_120 = 0xfa;
            local_40_b = 4;
            break;
        case 7:
            local_a0_h = 0x1f4;
            local_9c_p = 0x64;
            local_120 = 0x3e8;
            break;
        case 9:
            local_a0_h = 0x1f4;
            local_9c_p = 0xfa;
            local_120 = 0xc8;
            break;
        case 0xa:
            local_a0_h = 0xbb8;
            local_9c_p = -0x64;
            local_120 = 0;
            break;
        case 0xb:
            local_a0_h = 0x1f4;
            local_9c_p = 0xa0;
            local_120 = 0;
            break;
        case 0xc:
            local_a0_h = 0xfa;
            local_9c_p = 0x32;
            local_120 = 0x64;
            break;
        case 0xd:
        case 0xe:
            local_a0_h = 0x157c;
            local_9c_p = 0x7d0;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0xf:
            local_a0_h = 0xfa;
            local_9c_p = 0xfa;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x10:
            local_a0_h = 0;
            local_9c_p = 0x4e20;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x11:
            local_a0_h = 0;
            local_9c_p = 0x5dc;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x12:
            local_a0_h = 0x1388;
            local_9c_p = 0x1f4;
            local_120 = 0;
            local_a4_h = 1;
            break;
        }
        *(int *)(DAT_006b2250 + local_128_l * 0x60) = local_a0_h;
        for (local_124_l = 1; local_124_l < 0xf; local_124_l++) {
            *(int *)(DAT_006b2250 + ((local_128_l << 4) + local_124_l) * 6) = *(int *)(DAT_006b2250 + ((local_128_l << 4) + local_124_l - 1) * 6) + local_9c_p;
            if (local_124_l % local_40_b == 0) {
                *(int *)(DAT_006b2250 + ((local_128_l << 4) + local_124_l) * 6) += local_120;
            }
        }
        *(int *)(DAT_006b2250 + ((local_128_l * 0x10 + 0xf) * 3) * 2) = *(int *)(DAT_006b2250 + ((local_128_l * 0x10 + 0xe) * 3) * 2) * local_a4_h;
    }
    *(int *)(DAT_006b2250 + (DAT_00715f8f + 0xef) * 6) = 0;
    FUN_0043a250();
    for (local_124_l = 0; local_124_l < 0x10; local_124_l++) {
        if (*(char *)(*(int *)(DAT_0071d940 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0xb0) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0xb0) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071ddf8 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0xd0) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0xd0) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071dea0 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0xe0) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0xe0) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071e058 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0x110) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0x110) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071dfc0 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0x100) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0x100) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071df40 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0xf0) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0xf0) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071e1a0 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0x120) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0x120) * 6) = -1;
        }
        if (*(char *)(*(int *)(DAT_0071e110 + local_124_l * 4)) == 0x2d) {
            *(short *)(DAT_006b2254 + (local_124_l + 0xa0) * 6) = 0xffff;
            *(int *)(DAT_006b2250 + (local_124_l + 0xa0) * 6) = -1;
        }
    }
    FUN_0042cc20();
    FUN_00411d80((int)DAT_00716308, 0x104);
    DAT_006e89ef = 0xb;
    FUN_0042cbc0();
    FUN_0042cbf0();
}
