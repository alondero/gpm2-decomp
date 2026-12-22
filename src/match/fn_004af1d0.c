// MATCH: exact
// Oracle function at virtual address 0x004af1d0.

extern char DAT_0054ccb0[];
extern int DAT_0057b2e6;
extern int DAT_0057b2ea;
extern int DAT_0057b2ee;
extern int DAT_00589fa8;
extern char DAT_0061b270[];
extern short DAT_0061b33c;
extern char DAT_0069d240[];
extern char DAT_0069dc50[];
extern char DAT_0069def0[];
extern char DAT_0069e0f0[];
extern char DAT_0069e890[];
extern char DAT_0069eb30[];
extern char DAT_006ac4e0[];
extern char DAT_006aceb0[];
extern char DAT_006ad150[];
extern char DAT_006adb20[];
extern char DAT_006b10e0[];
extern char DAT_006b1620[];
extern char DAT_006b30e0[];
extern char DAT_006b37d0[];
extern char DAT_006b3d30[];
extern char DAT_006b60d0[];
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00716250[];
extern char DAT_007191b8[];
extern char DAT_007191c8[];
extern char DAT_0071d168[];
extern int FUN_00430c60();
extern int FUN_0044c070();
extern int FUN_0044d760();
extern int FUN_004ada40();
extern int FUN_005032e0();
extern int FUN_00506c40();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcmp();
extern int strcpy();
extern int strncmp();

int FUN_004af1d0(int param_1)
{
    int local_2a0_b;
    int local_29c_i;
    int local_298_j;
    int local_294;
    int local_290_k;
    int local_28c_i;
    int local_288;
    int local_284_k;
    int local_280_k;
    short local_27c_i;
    char local_278_k[16];
    char local_268_k[280];
    short local_150_l;
    char local_14c_j[252];
    char local_50_b[16];
    short local_40_b;
    short local_3c_p;
    int local_38_b;
    char local_34_b[52];

    local_3c_p = 0xe;
    _lread(param_1, (int)local_14c_j, local_3c_p);
    if (strncmp((int)local_14c_j, (int)DAT_007191b8, 5) != 0) {
        LoadStringA(DAT_006f7348, 0x17b4, (int)DAT_006e8a00, 0xff);
        local_280_k = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x17b3, (int)DAT_006dace0, 0xff);
        local_284_k = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, local_284_k, local_280_k, 0);
        return 0;
    }
    else {
        strcpy((int)DAT_0061b270, (int)local_14c_j);
        _lread(param_1, (int)&local_27c_i, 2);
        _lread(param_1, (int)&local_150_l, 2);
        _lread(param_1, (int)&local_27c_i, 2);
        local_40_b = local_27c_i;
        _lread(param_1, (int)&local_3c_p, 2);
        if (local_27c_i != 0) {
            DAT_0061b33c = 1;
            LoadStringA(DAT_006f7348, 0x3b1b, (int)DAT_006e8a00, 0xff);
            local_288 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b16, (int)DAT_006dace0, 0xff);
            local_28c_i = (int)DAT_006dace0;
            sprintf((int)local_14c_j, local_28c_i, local_3c_p, local_288);
            if (((&DAT_0057b2ee)[0] + 0) == local_27c_i && (DAT_0057b2ea + 0) == local_3c_p) {
                LoadStringA(DAT_006f7348, 0x3b1e, (int)DAT_006dace0, 0xff);
                local_290_k = (int)DAT_006dace0;
                strcat((int)local_14c_j, local_290_k);
            }
            else {
                LoadStringA(DAT_006f7348, 0x3b1f, (int)DAT_006dace0, 0xff);
                local_294 = (int)DAT_006dace0;
                strcat((int)local_14c_j, local_294);
                LoadStringA(DAT_006f7348, 0x3b17, (int)DAT_006e8a00, 0xff);
                local_298_j = (int)DAT_006e8a00;
                FUN_0044d760(DAT_006e932c, (int)local_14c_j, local_298_j, 0);
                return 0;
            }
        }
        memcpy((int)local_268_k, (int)DAT_0054ccb0, 0x118);
        for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
            *(int *)(local_278_k + local_27c_i * 4) = 0;
        }
        for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
            _lread(param_1, (int)local_34_b, 0x14);
            *(int *)(local_50_b + local_27c_i * 4) = -1;
            for (local_38_b = 0; DAT_0057b2ea > local_38_b; local_38_b++) {
                if (strcmp((int)local_34_b, (int)(DAT_0054ccb0 + local_38_b * 0x46)) == 0) {
                    *(int *)(local_50_b + local_27c_i * 4) = local_38_b;
                    *(int *)(local_278_k + local_38_b * 4) = 1;
                }
            }
        }
        if (DAT_0057b2e6 == 0 && DAT_0057b2ea >= 3) {
            if (local_150_l == 0) {
                for (local_27c_i = 0; local_27c_i < 4; local_27c_i++) {
                    *(int *)(local_50_b + local_27c_i * 4) = -1;
                    *(int *)(local_278_k + local_27c_i * 4) = 0;
                }
            }
            for (local_27c_i = 0; ((&DAT_0057b2ea)[0] + 0) > local_27c_i; local_27c_i++) {
                if (*(int *)(local_50_b + local_27c_i * 4) == -1) {
                    for (local_38_b = 0; DAT_0057b2ea > local_38_b; local_38_b++) {
                        if (*(int *)(local_278_k + local_38_b * 4) == 0) {
                            *(int *)(local_50_b + local_27c_i * 4) = local_38_b;
                            *(int *)(local_278_k + local_38_b * 4) = 1;
                            break;
                        }
                    }
                }
            }
        }
        DAT_0061b33c = 0;
        if (DAT_0057b2ee != 0 && local_40_b == 0) {
            LoadStringA(DAT_006f7348, 0x3b17, (int)DAT_006e8a00, 0xff);
            local_29c_i = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b1c, (int)DAT_006dace0, 0xff);
            local_2a0_b = (int)DAT_006dace0;
            if (FUN_0044d760(DAT_006e932c, local_2a0_b, local_29c_i, 4) == 7) {
                return 0;
            }
            FUN_00506c40(0x73, 0, 0xfe, 0, (int)&local_40_b, 2);
        }
        _lread(param_1, (int)DAT_0069eb30, 0xca90);
        _lread(param_1, (int)DAT_006adb20, 0x3504);
        _lread(param_1, (int)DAT_00716250, 0xc);
        _lread(param_1, (int)DAT_006b37d0, 0x2c);
        _lread(param_1, (int)DAT_0069e0f0, 0x118);
        _lread(param_1, (int)DAT_006b1620, 0x67b);
        _lread(param_1, (int)DAT_006b10e0, 0x294);
        _lread(param_1, (int)DAT_006aceb0, 0x294);
        _lread(param_1, (int)DAT_0069dc50, 0x294);
        _lread(param_1, (int)DAT_006b30e0, 0x294);
        _lread(param_1, (int)DAT_0069e890, 0x140);
        _lread(param_1, (int)DAT_006b60d0, 0x140);
        FUN_004ada40(param_1, (int)DAT_0071d168, 0x10);
        _lread(param_1, (int)DAT_006b3d30, 0x980);
        _lread(param_1, (int)DAT_006ac4e0, 0x980);
        _lread(param_1, (int)DAT_006ad150, 0x980);
        _lread(param_1, (int)DAT_0069d240, 0x9c0);
        _lread(param_1, (int)DAT_006adb20, 0x3504);
        _lread(param_1, (int)DAT_0069def0, 0x200);
        if (strcmp((int)DAT_0061b270, (int)DAT_007191c8) != 0) {
            FUN_00430c60();
        }
        if (DAT_0057b2ee == 2 && DAT_0057b2e6 == 0) {
            for (local_27c_i = 0; ((&DAT_0057b2ea)[0] + 0) > local_27c_i; local_27c_i++) {
                if (*(int *)(local_50_b + local_27c_i * 4) != local_27c_i) {
                    for (local_38_b = 0; DAT_0057b2ea > local_38_b; local_38_b++) {
                        if (*(int *)(local_50_b + local_38_b * 4) == local_27c_i) {
                            FUN_005032e0(local_38_b, local_27c_i);
                            local_3c_p = *(int *)(local_50_b + local_27c_i * 4);
                            *(int *)(local_50_b + local_27c_i * 4) = *(int *)(local_50_b + local_38_b * 4);
                            *(int *)(local_50_b + local_38_b * 4) = local_3c_p;
                            local_38_b = DAT_0057b2ea;
                        }
                    }
                }
            }
            if (DAT_00589fa8 != 0) {
                FUN_0044c070();
            }
        }
        return 1;
    }
}
