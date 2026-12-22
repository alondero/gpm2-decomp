// MATCH: exact
// Oracle function at virtual address 0x00505ac0.

extern char DAT_00505fb0[];
extern int DAT_0053e888;
extern int DAT_00542390;
extern int DAT_005423ac;
extern int DAT_0057b2d2;
extern int DAT_0057b2d6;
extern int DAT_0057b2da;
extern int DAT_0057b2de;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern char DAT_0071ba58[];
extern char DAT_0071ba60[];
extern int FUN_00506540();
extern int FUN_0050a790();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetTextExtentPoint32A(int, int, int, int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
extern int sprintf();
extern int strlen();

int __stdcall FUN_00505ac0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_1b8;
        int local_1b4;
        int local_1b0;
        char pad_1[4];
        int local_1a8;
        int local_1a4;
        int local_1a0;
        char pad_2[4];
        int local_198;
        char pad_3[52];
        int local_160;
        int local_15c;
        char local_158[16];
        int local_148;
        int local_144;
        char local_140;
        char pad_4[3];
        char local_13c[64];
        char local_fc[252];
    } _f;
#pragma pack(pop)

    _f.local_140 = 0x41;
    switch ((unsigned int)param_2) {
    case 0x112:
        switch (param_3) {
        case 1:
            _f.local_15c = (int)DAT_00505fb0;
            DialogBoxParamA(DAT_006f7348, 0x89, DAT_0057b2d2, _f.local_15c, 0);
            break;
        }
        break;
    case 0xf:
        _f.local_144 = BeginPaint(param_1, (int)_f.local_13c);
        EndPaint(param_1, (int)_f.local_13c);
        break;
    case 1:
        _f.local_144 = GetDC(param_1);
        GetTextMetricsA(_f.local_144, (int)&_f.local_198);
        GetClientRect(param_1, (int)_f.local_158);
        DAT_005423ac = CreateWindowExA(0, (int)DAT_0071ba58, 0, 0x50600000, 0, 0, 0, 0, param_1, 0, GetWindowLongA(param_1, -6), 0);
        DAT_0057b2d6 = DAT_005423ac;
        DAT_0053e888 = FUN_0050a790(param_1);
        DAT_0057b2da = DAT_0053e888;
        LoadStringA(DAT_006f7348, 0x3e80, (int)DAT_006dace0, 0xff);
        _f.local_1b4 = (int)DAT_006dace0;
        sprintf((int)_f.local_fc, _f.local_1b4);
        GetTextExtentPoint32A(_f.local_144, (int)_f.local_fc, strlen((int)_f.local_fc), (int)&_f.local_1a0);
        _f.local_160 = _f.local_1a0;
        DAT_00542390 = CreateWindowExA(0, (int)DAT_0071ba60, (int)_f.local_fc, 0x50000001, 0, 0, 0, 0, param_1, 0, GetWindowLongA(param_1, -6), 0);
        DAT_0057b2de = DAT_00542390;
        ReleaseDC(param_1, _f.local_144);
        SetFocus(DAT_0053e888);
        return 0;
    case 5:
        if (param_3 == 0 || param_3 == 2) {
            _f.local_144 = GetDC(param_1);
            GetTextMetricsA(_f.local_144, (int)&_f.local_198);
            _f.local_1a4 = param_4 & 0xffff;
            _f.local_1a8 = (unsigned int)param_4 >> 0x10 & 0xffff;
            SetWindowPos(DAT_005423ac, 0, 5, 5, _f.local_1a4 - 0xa, _f.local_1a8 - (_f.local_198 * 2 + 0x18) - _f.local_198, 4);
            SetWindowPos(DAT_0053e888, 0, 5, _f.local_1a8 - (_f.local_198 * 2 + 0x18), _f.local_1a4 - 0xa, _f.local_198 + 0xa, 4);
            LoadStringA(DAT_006f7348, 0x3e80, (int)DAT_006dace0, 0xff);
            _f.local_1b8 = (int)DAT_006dace0;
            sprintf((int)_f.local_fc, _f.local_1b8);
            GetTextExtentPoint32A(_f.local_144, (int)_f.local_fc, strlen((int)_f.local_fc), (int)&_f.local_1b0);
            _f.local_160 = _f.local_1b0 + 0x14;
            SetWindowPos(DAT_00542390, 0, _f.local_1a4 - (_f.local_160 + 0xf), _f.local_1a8 - (_f.local_198 + 0xa), _f.local_160 + 0xa, _f.local_198 + 5, 4);
            ReleaseDC(param_1, _f.local_144);
            return 0;
        }
        break;
    case 0x44:
        break;
    case 0x111:
        if ((param_4 & 0xffff) == DAT_00542390) {
            FUN_00506540();
        }
        break;
    case 0x24:
        _f.local_148 = param_4;
        *(int *)(_f.local_148 + 0x18) = 0xaa;
        *(int *)(_f.local_148 + 0x1c) = 0xc8;
        break;
    case 6:
        break;
    case 2:
        DAT_0057b2d2 = 0;
        return 0;
    case 0x10:
        DestroyWindow(param_1);
        return 0;
    }
    return DefWindowProcA(param_1, param_2, param_3, param_4);
}
