// MATCH: exact
// Oracle function at virtual address 0x005197b0.

extern int DAT_00638ba8;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_00651256[];
extern char DAT_0065125c[];
extern short DAT_0066d252;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db2b;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_006b1ca0[];
extern short DAT_006b1fac;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c200[];
extern char DAT_0071c208[];
extern char DAT_0071c22c[];
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_00407d40();
extern int FUN_004087b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_005197b0(void)
{
    int local_270_m;
    int local_26c_l;
    int local_268_m;
    int local_264_m;
    int local_260_m;
    int local_25c_l;
    int local_258_m;
    int local_254_m;
    int local_250_m;
    int local_24c_l;
    int local_248_m;
    int local_244_m;
    int local_240_m;
    int local_23c_l;
    int local_238_m;
    int local_230_l;
    char local_22c_k[4];
    char local_228_l[152];
    int local_190_l;
    int local_234_m;
    int local_18c_k;
    char local_188_l[4];
    char local_184_l[152];
    int local_ec_c;
    int local_e8_h;
    int local_e4_i;
    int local_e0_i;
    int local_dc_g;
    int local_d8_i;
    char local_d4_i[52];
    char local_9c_p[152];
    int local_a0_i;
    int local_4_l;

    local_190_l = 0;
    for (local_234_m = 0; local_234_m < 0x27; local_234_m++) {
        *(int *)(local_22c_k + local_234_m * 4) = local_234_m;
        if (!((local_240_m = *(unsigned char *)(local_234_m * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(local_234_m * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0) != 0)) {
            *(int *)(local_188_l + local_234_m * 4) = -3;
            *(int *)((char *)&local_a0_i + local_234_m * 4) = -3;
        }
        else {
            local_190_l++;
            *(int *)(local_188_l + local_234_m * 4) = (int)((unsigned int)*(short *)(DAT_0065125a + ((&local_234_m)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651256 + local_234_m * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + local_234_m * 0xe) / 0x64) + *(short *)(DAT_00651258 + local_234_m * 0xe) * 0x1770;
            *(int *)((char *)&local_a0_i + local_234_m * 4) = *(short *)(DAT_00651254 + local_234_m * 0xe);
        }
    }
    for (local_234_m = 0; local_234_m < 0x26; local_234_m++) {
        for (local_23c_l = 0; local_23c_l < 0x26; local_23c_l++) {
            if (*(int *)(local_9c_p + local_23c_l * 4) > *(int *)((char *)&local_a0_i + local_23c_l * 4)) {
                local_230_l = *(int *)(local_184_l + local_23c_l * 4);
                *(int *)(local_184_l + local_23c_l * 4) = *(int *)(local_188_l + local_23c_l * 4);
                *(int *)(local_188_l + local_23c_l * 4) = local_230_l;
                local_e8_h = *(int *)(local_9c_p + local_23c_l * 4);
                *(int *)(local_9c_p + local_23c_l * 4) = *(int *)((char *)&local_a0_i + local_23c_l * 4);
                *(int *)((char *)&local_a0_i + local_23c_l * 4) = local_e8_h;
                local_e8_h = *(int *)(local_228_l + local_23c_l * 4);
                *(int *)(local_228_l + local_23c_l * 4) = *(int *)(local_22c_k + local_23c_l * 4);
                *(int *)(local_22c_k + local_23c_l * 4) = local_e8_h;
                continue;
            }
            if (*(int *)(local_9c_p + local_23c_l * 4) == *(int *)((char *)&local_a0_i + local_23c_l * 4) && *(int *)(local_184_l + local_23c_l * 4) < *(int *)(local_188_l + local_23c_l * 4)) {
                local_230_l = *(int *)(local_184_l + local_23c_l * 4);
                *(int *)(local_184_l + local_23c_l * 4) = *(int *)(local_188_l + local_23c_l * 4);
                *(int *)(local_188_l + local_23c_l * 4) = local_230_l;
                local_e8_h = *(int *)(local_9c_p + local_23c_l * 4);
                *(int *)(local_9c_p + local_23c_l * 4) = *(int *)((char *)&local_a0_i + local_23c_l * 4);
                *(int *)((char *)&local_a0_i + local_23c_l * 4) = local_e8_h;
                local_e8_h = *(int *)(local_228_l + local_23c_l * 4);
                *(int *)(local_228_l + local_23c_l * 4) = *(int *)(local_22c_k + local_23c_l * 4);
                *(int *)(local_22c_k + local_23c_l * 4) = local_e8_h;
                continue;
            }
        }
    }
    DAT_006dd4f8 = 0xa;
    LoadStringA(DAT_006f7348, 0x2322, (int)DAT_006dace0, 0xff);
    local_244_m = (int)DAT_006dace0;
    FUN_00403d00(local_244_m, 0x140, 0x3f, 9);
    DAT_006dd4f8 = 0xe0;
    LoadStringA(DAT_006f7348, 0x2322, (int)DAT_006dace0, 0xff);
    local_248_m = (int)DAT_006dace0;
    FUN_00403d00(local_248_m, 0x140, 0x3d, 9);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
    local_24c_l = (int)DAT_006dace0;
    FUN_004039a0(local_24c_l, 7, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
    local_250_m = (int)DAT_006dace0;
    FUN_004039a0(local_250_m, 0x145, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
    local_254_m = (int)DAT_006dace0;
    FUN_004039a0(local_254_m, 0x8e, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
    local_258_m = (int)DAT_006dace0;
    FUN_004039a0(local_258_m, 0x1cc, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
    local_25c_l = (int)DAT_006dace0;
    FUN_004039a0(local_25c_l, 0xe4, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
    local_260_m = (int)DAT_006dace0;
    FUN_004039a0(local_260_m, 0x223, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
    local_264_m = (int)DAT_006dace0;
    FUN_004039a0(local_264_m, 0x125, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
    local_268_m = (int)DAT_006dace0;
    FUN_004039a0(local_268_m, 0x263, 0x88, 0);
    if (DAT_0067db2b == 0) {
        local_190_l = DAT_006b1fac;
        for (local_234_m = 0; local_234_m < local_190_l; local_234_m++) {
            *(int *)(local_22c_k + local_234_m * 4) = *(short *)(DAT_006b1ca0 + local_234_m * 0x1a);
        }
    }
    DAT_006dd4f8 = 0xb;
    for (local_234_m = 0; local_234_m < local_190_l; local_234_m++) {
        if (local_234_m >= 0xd) {
            local_ec_c = 0x145;
        }
        else {
            local_ec_c = 7;
        }
        if (local_234_m >= 0xd) {
            local_26c_l = local_234_m - 0xd << 4;
        }
        else {
            local_26c_l = local_234_m << 4;
        }
        local_18c_k = local_26c_l + 0x98;
        local_238_m = *(int *)(local_22c_k + local_234_m * 4);
        DAT_006dd4f8 = 0xb;
        if (*(unsigned char *)(DAT_0069eb3b + *(short *)(DAT_00651252 + local_238_m * 0xe) * 0xe78) == 1) {
            DAT_006dd4f8 = 0xdc;
        }
        sprintf((int)local_d4_i, (int)DAT_0071c200, local_234_m + 1);
        FUN_004039a0((int)local_d4_i, local_ec_c, local_18c_k, 0);
        FUN_004039a0(FUN_004087b0(*(short *)(DAT_00651250 + local_238_m * 0xe)), local_ec_c + 0x16, local_18c_k, 0);
        FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(DAT_00651252 + local_238_m * 0xe) * 0xe78) * 0x14), local_ec_c + 0x87, local_18c_k, 0);
        if (local_234_m == 0) {
            sprintf((int)local_d4_i, (int)DAT_0071c208, *(short *)(DAT_00651256 + local_238_m * 0xe), *(short *)(DAT_00651258 + local_238_m * 0xe), *(short *)(DAT_0065125a + local_238_m * 0xe), *(short *)(DAT_0065125c + local_238_m * 0xe));
            local_d8_i = *(short *)(DAT_0065125a + ((&local_238_m)[0] + 0) * 0xe) * 0x64 + *(short *)(DAT_00651258 + ((&local_238_m)[0] + 0) * 0xe) * 0x1770 + *(short *)(DAT_00651256 + local_238_m * 0xe) * 0x57e40 + *(short *)(DAT_0065125c + local_238_m * 0xe) / 0x64;
        }
        else {
            if (*(int *)((char *)&local_a0_i + local_234_m * 4) != local_a0_i) {
                local_e8_h = *(int *)((char *)&local_a0_i + local_234_m * 4) - local_a0_i;
                LoadStringA(DAT_006f7348, 0x12e0, (int)DAT_006dace0, 0xff);
                local_270_m = (int)DAT_006dace0;
                sprintf((int)local_d4_i, local_270_m, local_e8_h);
            }
            else {
                local_4_l = *(int *)(local_188_l + local_234_m * 4);
                local_4_l -= local_d8_i;
                local_230_l = local_4_l / 0x57e40;
                local_e8_h = local_230_l;
                local_4_l -= local_230_l * 0x57e40;
                local_230_l = local_4_l / 0x1770;
                local_dc_g = local_230_l;
                local_4_l -= local_230_l * 0x1770;
                local_230_l = local_4_l / 0x64;
                local_e0_i = local_230_l;
                local_4_l -= local_230_l * 0x64;
                local_e4_i = local_4_l;
                sprintf((int)local_d4_i, "+%d:%.2d:%.2d", local_dc_g, local_e0_i, local_e4_i);
            }
        }
        FUN_004039a0((int)local_d4_i, local_ec_c + 0xdf, local_18c_k, 0);
        local_e8_h = *(short *)(DAT_00651254 + local_238_m * 0xe);
        if (DAT_0066dc37 == 5 && DAT_0066d252 < local_e8_h) {
            local_e8_h = DAT_0066d252;
        }
        if (DAT_0066dc37 == 5 && local_e8_h != 0) {
            local_e8_h--;
        }
        sprintf((int)local_d4_i, (int)DAT_0071c22c, local_e8_h);
        FUN_004039a0((int)local_d4_i, local_ec_c + 0x12e - FUN_00407d40((int)local_d4_i, 0), local_18c_k, 0);
    }
}
