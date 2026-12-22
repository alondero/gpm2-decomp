// MATCH: exact
// Oracle function at virtual address 0x005053e0.

extern char DAT_0053e878[];
extern int DAT_0053e87c;
extern int DAT_0053e880;
extern int DAT_0053e884;
extern int DAT_0053ecb8;
extern int DAT_0053ecc0;
extern int DAT_0053ecc4;
extern int DAT_0053ecc8;
extern int DAT_0053eccc;
extern int DAT_00541e80;
extern int DAT_00541e98;
extern int DAT_00541e9c;
extern char DAT_005422b0[];
extern int DAT_00542304;
extern int DAT_00542308;
extern int DAT_005423a8;
extern char DAT_005423b0[];
extern char DAT_005423e8[];
extern int DAT_005423ec;
extern int DAT_005423f0;
extern int DAT_005423f4;
extern char DAT_005423f8[];
extern int DAT_005423fc;
extern int DAT_00542400;
extern int DAT_00542404;
extern char DAT_0057b3d0[];
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_0071b9dc;
extern int DAT_0071b9fc;
extern char DAT_0071ba48[];
extern int FUN_00503930();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateFontA(int, int, int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDialogBaseUnits(void);
__declspec(dllimport) int __stdcall GetTextExtentPoint32A(int, int, int, int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
__declspec(dllimport) int __stdcall SetBkMode(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();
extern int strlen();

int __stdcall FUN_005053e0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        char local_34[52];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_2) {
    case 0x100:
        switch (param_3) {
        case 0xd:
        case 0x1b:
        case 0x20:
            SetFocus(DAT_00541e80);
            DestroyWindow(DAT_00541e80);
            DestroyWindow(param_1);
            return 0;
        default:
            break;
        }
        break;
    case 0x84:
        _f.local_38 = DefWindowProcA(param_1, param_2, param_3, param_4);
        switch (_f.local_38) {
        case 0xa:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
            return 0;
        }
        break;
    case 0xf:
        DAT_0053ecc4 = GetDialogBaseUnits();
        DAT_00541e9c = BeginPaint(param_1, (int)DAT_005422b0);
        DAT_005423a8 = CreateFontA(DAT_0071b9dc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, DAT_0071b9fc);
        DAT_0053eccc = SelectObject(DAT_00541e9c, DAT_005423a8);
        GetTextExtentPoint32A(DAT_00541e9c, (int)DAT_0071ba48, 1, (int)&_f.local_40);
        DAT_0053ecb8 = _f.local_40;
        DAT_00542308 = _f.local_3c;
        *(int *)DAT_005423e8 = 0;
        DAT_005423ec = 0;
        DAT_005423f0 = 0x190;
        DAT_005423f4 = 0xc8;
        memcpy((int)DAT_0053e878, (int)DAT_005423e8, 0x10);
        DAT_00542304 = DrawTextA(DAT_00541e9c, (int)(DAT_0057b3d0 + 4), strlen((int)(DAT_0057b3d0 + 4)), (int)DAT_005423e8, 0x410);
        DAT_0053e884 = 0;
        DAT_0053e884 += DAT_00542308 * 3;
        DAT_0053e884 += DAT_00542304 / DAT_00542308 * DAT_00542308;
        DAT_0053e884 += DAT_00542308 * 3;
        DAT_0053e884 += DAT_00542404 - DAT_005423fc;
        if (DAT_00542308 == DAT_00542304) {
            GetTextExtentPoint32A(DAT_00541e9c, (int)(DAT_0057b3d0 + 4), strlen((int)(DAT_0057b3d0 + 4)), (int)&_f.local_40);
            DAT_0053ecc0 = _f.local_40;
            *(int *)DAT_0053e878 = 0;
            DAT_0053e87c = 0;
            DAT_0053e880 = (DAT_0053ecb8 << 3) + DAT_0053ecc0 < 0x190 ? (DAT_0053ecb8 << 3) + DAT_0053ecc0 : 0x190;
            DAT_0053e880 = ((&DAT_0053e880)[0] + 0) > DAT_00541e98 * 3 ? ((&DAT_0053e880)[0] + 0) : DAT_00541e98 * 3;
            SetWindowPos(param_1, 0, 0, 0, DAT_0053e880 + 0x14, DAT_0053e884, 6);
            FUN_00503930(param_1, DAT_006e932c);
        }
        DAT_0053ecc8 = SetBkMode(DAT_00541e9c, 1);
        if (DAT_00542308 == DAT_00542304) {
            DAT_0053e87c += 0xa;
            DrawTextA(DAT_00541e9c, (int)(DAT_0057b3d0 + 4), strlen((int)(DAT_0057b3d0 + 4)), (int)DAT_0053e878, 0x101);
        }
        else {
            SetWindowPos(param_1, 0, 0, 0, DAT_0053e880 + 0x14, DAT_0053e884, 6);
            FUN_00503930(param_1, DAT_006e932c);
            DAT_0053e87c += 0xa;
            *(int *)DAT_0053e878 += 0xa;
            DrawTextA(DAT_00541e9c, (int)(DAT_0057b3d0 + 4), strlen((int)(DAT_0057b3d0 + 4)), (int)DAT_0053e878, 0x110);
        }
        SetBkMode(DAT_00541e9c, DAT_0053ecc8);
        DeleteObject(SelectObject(DAT_00541e9c, DAT_0053eccc));
        ShowWindow(DAT_00541e80, 5);
        SetFocus(param_1);
        EndPaint(param_1, (int)DAT_005422b0);
        return 0;
    case 0x111:
        DestroyWindow(param_1);
        return 0;
    case 2:
        *(int *)DAT_0057b3d0 = 0;
        break;
    case 1:
        FUN_00503930(param_1, DAT_006e932c);
        LoadStringA(DAT_006f7348, 0x12f0, (int)DAT_006dace0, 0xff);
        _f.local_54 = (int)DAT_006dace0;
        strcpy((int)_f.local_34, _f.local_54);
        DAT_00541e80 = CreateWindowExA(0, "button", (int)_f.local_34, 0x40000001, 0, 0, 0x4b, 0x14, param_1, 0, GetWindowLongA(DAT_006e932c, -6), 0);
        GetWindowRect(DAT_00541e80, (int)DAT_005423f8);
        DAT_00541e98 = DAT_00542400 - *(int *)DAT_005423f8;
        return 0;
    case 5:
        if (param_3 == 0 || param_3 == 2) {
            _f.local_44 = GetDC(param_1);
            GetTextMetricsA(_f.local_44, (int)DAT_005423b0);
            _f.local_48 = param_4 & 0xffff;
            _f.local_4c = (unsigned int)param_4 >> 0x10 & 0xffff;
            LoadStringA(DAT_006f7348, 0x12f0, (int)DAT_006dace0, 0xff);
            _f.local_58 = (int)DAT_006dace0;
            sprintf((int)_f.local_34, _f.local_58);
            GetTextExtentPoint32A(_f.local_44, (int)_f.local_34, strlen((int)_f.local_34), (int)&_f.local_40);
            _f.local_50 = _f.local_40 * 2 + 0x14;
            SetWindowPos(DAT_00541e80, 0, (_f.local_48 - DAT_00541e98) / 2, _f.local_4c - (*(int *)DAT_005423b0 + 0xf), _f.local_50 + 0xa, *(int *)DAT_005423b0 + 0xa, 4);
            ReleaseDC(param_1, _f.local_44);
            return 0;
        }
        break;
    }
    return DefWindowProcA(param_1, param_2, param_3, param_4);
}
