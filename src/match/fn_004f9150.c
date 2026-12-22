// MATCH: exact
// Oracle function at virtual address 0x004f9150.

extern int DAT_0053e868;
extern int DAT_0058aa20;
extern int DAT_0058aa34;
extern int DAT_0058aa38;
extern int FUN_004f9090();
extern int FUN_004f93c0();
extern int FUN_004f94a0();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);

int __stdcall FUN_004f9150(int handle, int param_2, int wparam, int lparam)
{
#pragma pack(push, 1)
    struct {
        int local_9c;
        int local_98;
        int metrics;
        char pad_1[52];
        int local_5c;
        int rect;
        char pad_2[4];
        int local_50;
        int local_4c;
        int dc;
        char local_44;
        char pad_3[3];
        char paint[64];
    } _f;
#pragma pack(pop)

    _f.local_44 = 0x41;
    switch (param_2 & 0xffff) {
    case 0xf:
        _f.dc = BeginPaint(handle, (int)_f.paint);
        FUN_004f93c0(_f.dc);
        EndPaint(handle, (int)_f.paint);
        break;
    case 1:
        _f.dc = GetDC(handle);
        GetTextMetricsA(_f.dc, (int)&_f.metrics);
        ReleaseDC(handle, _f.dc);
        GetClientRect(handle, (int)&_f.rect);
        _f.local_5c = _f.metrics + 2;
        if ((DAT_0058aa20 & 0x20) != 0) {
            _f.local_4c -= _f.local_5c;
        }
        _f.local_4c = _f.local_4c / 2;
        _f.local_4c = 5;
        DAT_0053e868 = CreateWindowExA(0, "listbox", 0, 0x50a00003, 0, 0, _f.local_50 - _f.rect, _f.local_4c, handle, 0, GetWindowLongA(handle, -6), 0);
        DAT_0058aa34 = DAT_0053e868;
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            _f.local_98 = lparam & 0xffff;
            _f.local_9c = (unsigned int)lparam >> 0x10 & 0xffff;
            MoveWindow(DAT_0053e868, 0, 0, _f.local_98, _f.local_9c, 1);
        }
        break;
    case 2:
        FUN_004f9090();
        DAT_0058aa38 = 0;
        return 0;
    case 0x111:
        if (wparam == 0x9c57) {
            FUN_004f94a0();
            break;
        }
        else {
            if (wparam != 0x9c56) {
                break;
            }
        }
    case 0x10:
        if (MessageBoxA(handle, "This will close DebugWin! Continue?.", "Debug Win", 0x31) == 1) {
            DestroyWindow(handle);
        }
        return 0;
    }
    return DefWindowProcA(handle, param_2 & 0xffff, wparam, lparam);
}
