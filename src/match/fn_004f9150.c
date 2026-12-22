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

int __stdcall FUN_004f9150(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_9c;
        int local_98;
        int local_94;
        char pad_1[52];
        int local_5c;
        int local_58;
        char pad_2[4];
        int local_50;
        int local_4c;
        int local_48;
        char local_44;
        char pad_3[3];
        char local_40[64];
    } _f;
#pragma pack(pop)

    _f.local_44 = 0x41;
    switch (param_2 & 0xffff) {
    case 0xf:
        _f.local_48 = BeginPaint(param_1, (int)_f.local_40);
        FUN_004f93c0(_f.local_48);
        EndPaint(param_1, (int)_f.local_40);
        break;
    case 1:
        _f.local_48 = GetDC(param_1);
        GetTextMetricsA(_f.local_48, (int)&_f.local_94);
        ReleaseDC(param_1, _f.local_48);
        GetClientRect(param_1, (int)&_f.local_58);
        _f.local_5c = _f.local_94 + 2;
        if ((DAT_0058aa20 & 0x20) != 0) {
            _f.local_4c -= _f.local_5c;
        }
        _f.local_4c = _f.local_4c / 2;
        _f.local_4c = 5;
        DAT_0053e868 = CreateWindowExA(0, "listbox", 0, 0x50a00003, 0, 0, _f.local_50 - _f.local_58, _f.local_4c, param_1, 0, GetWindowLongA(param_1, -6), 0);
        DAT_0058aa34 = DAT_0053e868;
        return 0;
    case 5:
        if (param_3 == 0 || param_3 == 2) {
            _f.local_98 = param_4 & 0xffff;
            _f.local_9c = (unsigned int)param_4 >> 0x10 & 0xffff;
            MoveWindow(DAT_0053e868, 0, 0, _f.local_98, _f.local_9c, 1);
        }
        break;
    case 2:
        FUN_004f9090();
        DAT_0058aa38 = 0;
        return 0;
    case 0x111:
        if (param_3 == 0x9c57) {
            FUN_004f94a0();
            break;
        }
        else {
            if (param_3 != 0x9c56) {
                break;
            }
        }
    case 0x10:
        if (MessageBoxA(param_1, "This will close DebugWin! Continue?.", "Debug Win", 0x31) == 1) {
            DestroyWindow(param_1);
        }
        return 0;
    }
    return DefWindowProcA(param_1, param_2 & 0xffff, param_3, param_4);
}
