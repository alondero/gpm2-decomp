// MATCH: exact
// Oracle function at virtual address 0x004f4bd0.

extern char DAT_0058ab10[];
extern char DAT_0058ab30[];
extern char DAT_0058abc0[];
extern char DAT_0058abcc[];
extern char DAT_0058abd0[];
extern char DAT_00590112[];
extern char DAT_00590116[];
extern int DAT_005b0210;
extern int DAT_005b0214;
extern int DAT_005b0218;
extern int DAT_005b021c;
extern int DAT_006be6fc;
extern int DAT_006e932c;
extern int DAT_0071b33c;
extern int FUN_004f50e0();
extern int FUN_004f89e0();
extern int FUN_0050a740();
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetVersion(void);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int FUN_004f4bd0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0xf0;
    _f.local_c = 0xf0;
    _f.local_8 = -0x80000000;
    _f.local_10 = -0x80000000;
    _f.local_28 = -0x80000000;
    _f.local_24 = -0x80000000;
    _f.local_20 = 0xf0;
    _f.local_1c = 0xf0;
    if (*(int *)(DAT_0058abcc + param_1 * 0x555a) == 0) {
        _f.local_4 = FUN_004f89e0(param_2);
        if (_f.local_4 != -1) {
            _f.local_18 = (int)(DAT_0058ab30 + _f.local_4 * 0x14 + 4);
            _f.local_2c = GetVersion();
            if ((unsigned char)_f.local_2c >= 4 || (unsigned char)(((unsigned short)_f.local_2c >> 8) & 0xff) == 0x5f) {
                *(int *)(_f.local_18 + 8) += GetSystemMetrics(7) * 2;
                *(int *)(_f.local_18 + 0xc) += GetSystemMetrics(8) * 2;
            }
            else {
                *(int *)(_f.local_18 + 8) -= GetSystemMetrics(7);
                *(int *)(_f.local_18 + 0xc) -= GetSystemMetrics(8);
            }
            _f.local_2c = (unsigned int)(_f.local_2c & 0xffff) >> 8 & 0xff;
        }
        else {
            _f.local_18 = (int)&_f.local_28;
            if (param_3 != 0) {
                *(int *)(_f.local_18) = *(int *)(param_3);
                *(int *)(_f.local_18 + 4) = *(int *)(param_3 + 4);
                *(int *)(_f.local_18 + 8) = *(int *)(param_3 + 8);
                *(int *)(_f.local_18 + 0xc) = *(int *)(param_3 + 0xc);
            }
            if (FUN_0050a740() == 0) {
                *(int *)(_f.local_18 + 8) -= 4;
                *(int *)(_f.local_18 + 0xc) -= 2;
            }
        }
        _f.local_8 = *(int *)(_f.local_18);
        _f.local_10 = *(int *)(_f.local_18 + 4);
        _f.local_4 = *(int *)(_f.local_18 + 8);
        _f.local_c = *(int *)(_f.local_18 + 0xc);
        DAT_005b0210 = _f.local_8;
        DAT_005b0214 = _f.local_10;
        DAT_005b0218 = _f.local_4;
        DAT_005b021c = _f.local_c;
        if ((param_4 & 0x10) != 0) {
            _f.local_4 += GetSystemMetrics(5) * 2;
            _f.local_c += GetSystemMetrics(6);
        }
        else {
            _f.local_4 += GetSystemMetrics(7) * 2;
            _f.local_c += GetSystemMetrics(8) * 2;
            _f.local_c -= GetSystemMetrics(6);
        }
        _f.local_c += GetSystemMetrics(4);
        if ((param_4 & 0x20) != 0 && param_3 != 0) {
            if ((param_4 & 0x10) != 0) {
                *(int *)(param_3 + 8) += GetSystemMetrics(5) * 2;
                *(int *)(param_3 + 0xc) += GetSystemMetrics(6);
            }
            else {
                *(int *)(param_3 + 8) += GetSystemMetrics(7) * 2;
                *(int *)(param_3 + 0xc) += GetSystemMetrics(8) * 2;
                *(int *)(param_3 + 0xc) -= GetSystemMetrics(6);
            }
            *(int *)(param_3 + 0xc) += GetSystemMetrics(4);
            *(int *)(DAT_00590112 + param_1 * 0x555a) = *(int *)(param_3 + 8);
            *(int *)(DAT_00590116 + param_1 * 0x555a) = *(int *)(param_3 + 0xc);
        }
        else {
            *(int *)(DAT_00590112 + param_1 * 0x555a) = 0x27e;
            *(int *)(DAT_00590116 + param_1 * 0x555a) = 0x1cc;
        }
        _f.local_14 = 0xcf0000;
        if ((param_4 & 0x10) != 0) {
            _f.local_14 &= -0x50001;
        }
        if ((param_4 & 0x40) != 0) {
            _f.local_14 &= -0x80001;
        }
        if ((param_4 & 0x80) != 0) {
            _f.local_14 &= -0x20001;
        }
        *(int *)(DAT_0058abcc + param_1 * 0x555a) = CreateWindowExA(0, "ChildClass", param_5, _f.local_14, _f.local_8, _f.local_10, _f.local_4, _f.local_c, DAT_006e932c, 0, DAT_006be6fc, 0);
        *(int *)(DAT_0058abd0 + param_1 * 0x555a) = DAT_0071b33c;
        *(int *)(DAT_0058ab10 + param_1 * 4) = param_6;
    }
    if (*(int *)(DAT_0058abcc + param_1 * 0x555a) != 0) {
        *(int *)(DAT_0058abc0 + param_1 * 0x555a) = param_2;
        ShowWindow(*(int *)(DAT_0058abcc + param_1 * 0x555a), 1);
        FUN_004f50e0(param_1);
    }
    return *(int *)(DAT_0058abcc + param_1 * 0x555a);
}
