// MATCH: exact
// Oracle function at virtual address 0x004f8cd0.

extern int DAT_0058aa20;
extern int DAT_0058aa24;
extern int DAT_0058aa30;
extern int DAT_0058aa38;
extern int DAT_006e932c;
extern char DAT_0071b488[];
extern int FUN_004f8f10();
extern int FUN_004f8f80();
extern int FUN_004f9020();
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetClassInfoA(int, int, int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int FUN_004f8cd0(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        char local_50[8];
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        char local_30[40];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (param_3 == 0) {
        param_1 = 0x64;
        param_2 = -1;
        param_3 = 6;
        param_3 = 0xa;
    }
    if ((param_3 & 0x40) != 0) {
        _f.local_8 = 0;
    }
    else {
        DAT_0058aa30 = param_3;
        _f.local_4 = GetWindowLongA(DAT_006e932c, -6);
        if (GetClassInfoA(_f.local_4, "DebugWin", (int)_f.local_30) == 0) {
            _f.local_8 = FUN_004f8f80(0);
        }
        _f.local_8 = 1;
        if (_f.local_8 != 0) {
            GetWindowRect(GetDesktopWindow(), (int)_f.local_50);
            _f.local_38 = 0x96;
            _f.local_34 = 0x190;
            if ((param_3 & 2) != 0) {
                _f.local_40 = _f.local_48 - _f.local_38;
            }
            else {
                _f.local_40 = 0;
            }
            if ((param_3 & 8) != 0) {
                _f.local_3c = _f.local_44 - _f.local_34;
            }
            else {
                _f.local_3c = 0;
            }
            DAT_0058aa38 = CreateWindowExA(0, "DebugWin", "Grand Prix Manager 2", 0xf0000, _f.local_40, _f.local_3c, _f.local_38, _f.local_34, 0, 0, _f.local_4, 0);
            if (DAT_0058aa38 != 0) {
                _f.local_8 = 1;
                if ((param_3 & 0x10) != 0) {
                    ShowWindow(DAT_0058aa38, 6);
                }
                else {
                    ShowWindow(DAT_0058aa38, 5);
                }
                DAT_0058aa20 = param_2;
                DAT_0058aa24 = -1;
                if (param_1 > 1) {
                    param_1 = 1;
                }
                FUN_004f8f10();
                if (FUN_004f9020() == 0) {
                    MessageBoxA(DAT_006e932c, "Message Hook failed to open", (int)DAT_0071b488, 0);
                }
            }
        }
    }
    return _f.local_8;
}
