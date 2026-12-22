// MATCH: exact
// Oracle function at virtual address 0x00534030.

extern int DAT_005424ec;
extern char DAT_005487e0[];
extern char DAT_005487f4[];
extern char DAT_00548900[];
extern int DAT_005498a0;
extern int DAT_005498a4;
extern int DAT_005498b0;
extern int DAT_005498b4;
extern int DAT_005498b8;
extern int DAT_005498c0;
extern int DAT_005498c4;
extern int DAT_005498c8;
extern int DAT_005498cc;
extern int DAT_005498d8;
extern int DAT_005498dc;
extern int DAT_005498e4;
extern int DAT_0054a890;
extern char DAT_0054a8a0[];
extern int DAT_0054b950;
extern int DAT_0054b9c2;
extern int DAT_0054ba50;
extern int DAT_0054cb00;
extern int DAT_0054cb5c;
extern char DAT_0054cb88[];
extern char DAT_0054cb90[];
extern int DAT_0054cc10;
extern int DAT_0054cc14;
extern char DAT_0054cc30;
extern int DAT_0054cca4;
extern int DAT_0054cca8;
extern char DAT_0054ccac[];
extern char DAT_0054ccb0[];
extern char DAT_0054ccc4[];
extern char DAT_0054ccf0[];
extern char DAT_0054ccf2[];
extern char DAT_0054ccf4[];
extern int DAT_0054ce74;
extern int DAT_0054ce7c;
extern char DAT_0054ce80[];
extern int DAT_0054df30;
extern int DAT_0057b2e6;
extern int DAT_0069c940;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern unsigned char DAT_0071c800;
extern char DAT_0071c810[];
extern int DAT_0071c8c0;
extern int DAT_0071c8cc;
extern int DAT_0071c8d8;
extern int DAT_0071c8dc;
extern int DAT_0071c8e4;
extern int FUN_00505030();
extern int FUN_00534c60();
extern int FUN_00534cb0();
extern int FUN_00534e40();
extern int FUN_005352d0();
extern int FUN_00535bb0();
extern int FUN_00535ee0();
extern int FUN_00535f40();
extern int FUN_00535fb0();
extern int FUN_00536700();
extern int FUN_00536b90();
extern int FUN_00537620();
extern int FUN_00537770();
extern int FUN_00537960();
extern int FUN_00537a20();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
extern int __stdcall DdeCmpStringHandles(int, int);
extern int __stdcall DdeCreateDataHandle(int, int, int, int, int, int, int);
extern int __stdcall DdeGetData(int, int, int, int);
extern int __stdcall DdePostAdvise(int, int, int);
extern int __stdcall DdeQueryStringA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall PostMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall lstrcmpA(int, int);
extern int memcpy();
extern int strcpy();
__declspec(dllimport) int wsprintfA();

int __stdcall FUN_00534030(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8)
{
#pragma pack(push, 1)
    struct {
        int local_248;
        int local_244;
        int local_240;
        int local_23c;
        char local_238[11];
        int local_22d;
        char pad_1[9];
        int local_220;
        char local_21c[200];
        char local_154[200];
        int local_8c;
        int local_88;
        char local_84[128];
        int local_4;
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_1) {
    case 0x8080:
        DAT_005498b4 = 0;
        if (param_6 != 0) {
            DAT_005498b0 = 0;
        }
        else {
            DAT_005498b0 = 1;
        }
        break;
    case 0x20b0:
        if (DdeCmpStringHandles(param_5, DAT_0054a890) == 0) {
            DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054ba50);
            return 0;
        }
        return 1;
    case 0x4010:
        if (param_2 != 1) {
            return 0;
        }
        _f.local_4 = DdeGetData(param_6, 0, 0, 0);
        if (DdeCmpStringHandles(param_5, DAT_0054ba50) == 0) {
            switch (DAT_005498c4) {
            case 4:
                DdeGetData(param_6, (int)DAT_0054ccb0, DAT_0071c8c0 << 2, 0);
                if (*(char *)DAT_0054ccb0 == 0) {
                    LoadStringA(DAT_006f7348, 0x3b52, (int)DAT_006dace0, 0xff);
                    _f.local_244 = (int)DAT_006dace0;
                    strcpy((int)_f.local_154, _f.local_244);
                    LoadStringA(DAT_006f7348, 0x3b53, (int)DAT_006dace0, 0xff);
                    _f.local_248 = (int)DAT_006dace0;
                    strcpy((int)_f.local_21c, _f.local_248);
                    DAT_005498c8 = FUN_00505030((int)_f.local_154, (int)_f.local_21c);
                    DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054ba50, 1, 0x8048, -1, 0);
                    DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054df30, 1, 0x8048, -1, 0);
                    FUN_005352d0(0, 0, 0, 0);
                    DAT_0071c8d8 = 0;
                    DAT_0054cc30 = 0;
                    FUN_00537960();
                    EndDialog(DAT_005498c0, 0);
                    return 0x8000;
                }
                FUN_00536700(DAT_005498c0);
                DAT_0054cb5c = FUN_00535f40((int)DAT_0054cb90);
                DAT_0057b2e6 = *(unsigned char *)(DAT_0054ccf0 + FUN_00535f40((int)DAT_0054cb90) * 0x46);
                DAT_0069c940 = FUN_00535fb0(DAT_0054cb5c);
                DAT_0054b9c2 = DAT_0069c940;
                break;
            }
        }
        else {
            if (DdeCmpStringHandles(param_5, DAT_0054df30) == 0) {
                switch (DAT_005498c4) {
                case 4:
                    DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054df30, 1, 0x8048, -1, 0);
                    EndDialog(DAT_005498c0, 0);
                    break;
                }
            }
            else {
                if (FUN_00534c60((int)&_f.local_88, _f.local_4) == 0) {
                    DdeGetData(param_6, _f.local_88, _f.local_4, 0);
                    PostMessageA(DAT_005424ec, 0x466, _f.local_4, _f.local_88);
                    FUN_00534e40((int)&_f.local_88);
                    FUN_00537620(param_6);
                }
            }
        }
        return 0x8000;
    case 0x80c2:
        switch (DAT_005498c4) {
        case 7:
            DAT_005498b8 = 1;
            break;
        default:
            FUN_00537770(param_3);
            break;
        }
        break;
    case 0x1062:
        if (DAT_005498a0 == 0) {
            return 0;
        }
        *(int *)DAT_0054ccac = FUN_00535bb0();
        *(char *)(DAT_0054ccf0 + *(int *)DAT_0054ccac * 0x46) = *(char *)DAT_0054ccac;
        if (*(int *)DAT_0054ccac == 4) {
            return 0;
        }
        DdeQueryStringA(DAT_0071c8dc, param_5, (int)_f.local_84, 0x80, 0);
        if (lstrcmpA((int)_f.local_84, "Grand Prix Manager 2") != 0) {
            return 0;
        }
        DdeQueryStringA(DAT_0071c8dc, param_4, (int)_f.local_84, 0x80, 0);
        if (lstrcmpA((int)_f.local_84, (int)DAT_0054ce80) != 0) {
            return 0;
        }
        return 1;
    case 0x8072:
        DAT_0071c8e4 = param_3;
        return 0;
    case 0x4090:
        if (param_2 != 1) {
            return 0;
        }
        if (DdeCmpStringHandles(param_5, DAT_0054cca8) == 0) {
            DdeGetData(param_6, (int)&_f.local_220, 2, 0);
            FUN_00534cb0(_f.local_220);
            return 0x8000;
        }
        _f.local_4 = DdeGetData(param_6, 0, 0, 0);
        if (FUN_00534c60((int)&_f.local_88, _f.local_4) == 0) {
            DdeGetData(param_6, _f.local_88, _f.local_4, 0);
            if (DdeCmpStringHandles(param_5, DAT_0054cc14) == 0) {
                *(int *)DAT_0054ccac = FUN_00535bb0();
                strcpy((int)(DAT_0054ccb0 + *(int *)DAT_0054ccac * 0x46), _f.local_88);
                *(int *)(DAT_0054ccc4 + *(int *)DAT_0054ccac * 0x46) = param_3;
                DAT_0054cb00 = FUN_00537a20();
                strcpy((int)(DAT_0054ccb0 + *(int *)DAT_0054ccac * 0x46 + 0x18), (int)(DAT_0071c810 + DAT_0054cb00 * 0xa));
                FUN_00536b90(DAT_0054ce74);
                FUN_00536700(DAT_0054ce74);
                DAT_0071c8cc++;
                PostMessageA(DAT_005424ec, 0x464, 0, param_3);
            }
            else {
                if (DdeCmpStringHandles(param_5, DAT_0054b950) == 0) {
                    DAT_0054cb5c = FUN_00535ee0(param_3);
                    wsprintfA((int)(DAT_0054ccb0 + DAT_0054cb5c * 0x46 + 0x18), _f.local_88);
                    FUN_00536b90(DAT_0054ce74);
                    FUN_00536700(DAT_0054ce74);
                    DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054ba50);
                }
                else {
                    if (DdeCmpStringHandles(param_5, DAT_0054cc10) == 0) {
                        DAT_0054cb5c = FUN_00535f40(_f.local_88);
                        *(short *)(DAT_0054ccf2 + DAT_0054cb5c * 0x46) = *(int *)(_f.local_88 + 0x36);
                        *(short *)(DAT_0054ccf4 + DAT_0054cb5c * 0x46) = *(int *)(_f.local_88 + 0x32);
                    }
                    else {
                        if (DdeCmpStringHandles(param_5, DAT_0054ce7c) == 0) {
                            if (DAT_005498c4 == 2) {
                                return 0;
                            }
                        }
                        else {
                            if (DdeCmpStringHandles(param_5, DAT_005498dc) == 0) {
                                DAT_0054cb5c = FUN_00535f40(_f.local_88);
                                memcpy((int)DAT_005487e0, (int)DAT_0054ccb0, 0x118);
                                *(int *)DAT_0054cb88 = 0;
                                for (_f.local_8c = 0; _f.local_8c < 4; _f.local_8c++) {
                                    *(int *)(DAT_0054ccc4 + _f.local_8c * 0x46) = 0;
                                    *(char *)(DAT_0054ccb0 + _f.local_8c * 0x46) = 0;
                                    if (_f.local_8c == DAT_0054cb5c) {
                                        continue;
                                    }
                                    strcpy((int)(DAT_0054ccb0 + *(int *)DAT_0054cb88 * 0x46), (int)(DAT_005487e0 + _f.local_8c * 0x46));
                                    *(int *)(DAT_0054ccc4 + *(int *)DAT_0054cb88 * 0x46) = *(int *)(DAT_005487f4 + _f.local_8c * 0x46);
                                    strcpy((int)(DAT_0054ccb0 + *(int *)DAT_0054cb88 * 0x46 + 0x18), (int)(DAT_005487e0 + _f.local_8c * 0x46 + 0x18));
                                    *(char *)(DAT_0054ccf0 + *(int *)DAT_0054cb88 * 0x46) = *(char *)DAT_0054cb88;
                                    (*(int *)DAT_0054cb88)++;
                                }
                                DAT_0071c8cc--;
                                FUN_00536b90(DAT_0054ce74);
                                FUN_00536700(DAT_0054ce74);
                                DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054ba50);
                            }
                            else {
                                PostMessageA(DAT_005424ec, 0x466, _f.local_4, _f.local_88);
                                DdeGetData(param_6, (int)_f.local_238, 0x16, 0);
                                _f.local_23c = _f.local_22d;
                                FUN_00534cb0(_f.local_23c);
                                FUN_00537620(param_6);
                            }
                        }
                    }
                }
            }
            FUN_00534e40((int)&_f.local_88);
            return 0x8000;
        }
        break;
    case 0x1030:
        return 1;
    case 0x2022:
        if (DdeCmpStringHandles(param_5, DAT_0054cca4) == 0) {
            if (param_3 == 0) {
                break;
            }
            if (*(int *)(DAT_0054ccc4 + *(int *)(DAT_0054a8a0 + DAT_005498d8 * 4) * 0x46) == param_3) {
                _f.local_8c = DAT_005498d8;
                if (DAT_0071c800 != 0 && *(int *)(DAT_00548900 + _f.local_8c * 4) != 0) {
                    _f.local_240 = *(int *)(DAT_00548900 + _f.local_8c * 4);
                    DAT_0071c800 = 0;
                    return _f.local_240;
                }
            }
        }
        else {
            if (DdeCmpStringHandles(param_5, DAT_0054ba50) == 0) {
                DAT_005498a4 = DdeCreateDataHandle(DAT_0071c8dc, (int)DAT_0054ccb0, 0x118, 0, DAT_0054ba50, 1, 0);
                return DAT_005498a4;
            }
            else {
                if (DdeCmpStringHandles(param_5, DAT_0054df30) == 0) {
                    DAT_005498a4 = DdeCreateDataHandle(DAT_0071c8dc, DAT_005498cc, 4, 0, DAT_0054df30, 1, 0);
                    return DAT_005498a4;
                }
            }
        }
        break;
    case 0x8040:
        return 1;
    }
    return 0;
}
