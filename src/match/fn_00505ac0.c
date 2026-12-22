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
extern char text_buffer[];
extern int app_instance;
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

int __stdcall FUN_00505ac0(int handle, int message, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int format;
        int format_2;
        int local_1b0;
        char pad_1[4];
        int local_1a8;
        int local_1a4;
        int local_1a0;
        char pad_2[4];
        int metrics;
        char pad_3[52];
        int local_160;
        int local_15c;
        char rect[16];
        int lparam;
        int dc;
        char local_140;
        char pad_4[3];
        char paint[64];
        char text[252];
    } _f;
#pragma pack(pop)

    _f.local_140 = 0x41;
    switch ((unsigned int)message) {
    case 0x112:
        switch (wparam) {
        case 1:
            _f.local_15c = (int)DAT_00505fb0;
            DialogBoxParamA(app_instance, 0x89, DAT_0057b2d2, _f.local_15c, 0);
            break;
        }
        break;
    case 0xf:
        _f.dc = BeginPaint(handle, (int)_f.paint);
        EndPaint(handle, (int)_f.paint);
        break;
    case 1:
        _f.dc = GetDC(handle);
        GetTextMetricsA(_f.dc, (int)&_f.metrics);
        GetClientRect(handle, (int)_f.rect);
        DAT_005423ac = CreateWindowExA(0, (int)DAT_0071ba58, 0, 0x50600000, 0, 0, 0, 0, handle, 0, GetWindowLongA(handle, -6), 0);
        DAT_0057b2d6 = DAT_005423ac;
        DAT_0053e888 = FUN_0050a790(handle);
        DAT_0057b2da = DAT_0053e888;
        LoadStringA(app_instance, 0x3e80, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text, _f.format_2);
        GetTextExtentPoint32A(_f.dc, (int)_f.text, strlen((int)_f.text), (int)&_f.local_1a0);
        _f.local_160 = _f.local_1a0;
        DAT_00542390 = CreateWindowExA(0, (int)DAT_0071ba60, (int)_f.text, 0x50000001, 0, 0, 0, 0, handle, 0, GetWindowLongA(handle, -6), 0);
        DAT_0057b2de = DAT_00542390;
        ReleaseDC(handle, _f.dc);
        SetFocus(DAT_0053e888);
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            _f.dc = GetDC(handle);
            GetTextMetricsA(_f.dc, (int)&_f.metrics);
            _f.local_1a4 = lparam & 0xffff;
            _f.local_1a8 = (unsigned int)lparam >> 0x10 & 0xffff;
            SetWindowPos(DAT_005423ac, 0, 5, 5, _f.local_1a4 - 0xa, _f.local_1a8 - (_f.metrics * 2 + 0x18) - _f.metrics, 4);
            SetWindowPos(DAT_0053e888, 0, 5, _f.local_1a8 - (_f.metrics * 2 + 0x18), _f.local_1a4 - 0xa, _f.metrics + 0xa, 4);
            LoadStringA(app_instance, 0x3e80, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf((int)_f.text, _f.format);
            GetTextExtentPoint32A(_f.dc, (int)_f.text, strlen((int)_f.text), (int)&_f.local_1b0);
            _f.local_160 = _f.local_1b0 + 0x14;
            SetWindowPos(DAT_00542390, 0, _f.local_1a4 - (_f.local_160 + 0xf), _f.local_1a8 - (_f.metrics + 0xa), _f.local_160 + 0xa, _f.metrics + 5, 4);
            ReleaseDC(handle, _f.dc);
            return 0;
        }
        break;
    case 0x44:
        break;
    case 0x111:
        if ((lparam & 0xffff) == DAT_00542390) {
            FUN_00506540();
        }
        break;
    case 0x24:
        _f.lparam = lparam;
        *(int *)(_f.lparam + 0x18) = 0xaa;
        *(int *)(_f.lparam + 0x1c) = 0xc8;
        break;
    case 6:
        break;
    case 2:
        DAT_0057b2d2 = 0;
        return 0;
    case 0x10:
        DestroyWindow(handle);
        return 0;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
