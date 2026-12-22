// MATCH: exact
// Oracle function at virtual address 0x004f4bd0.

#include "window.h"

extern char DAT_0058ab10[];
extern char DAT_0058ab30[];
extern int DAT_005b0210;
extern int DAT_005b0214;
extern int DAT_005b0218;
extern int DAT_005b021c;
extern int DAT_006be6fc;
extern int main_window;
extern int current_window;
extern int activate_window();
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
    if (windows[param_1].handle == 0) {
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
            windows[param_1].width = *(int *)(param_3 + 8);
            windows[param_1].height = *(int *)(param_3 + 0xc);
        }
        else {
            windows[param_1].width = 0x27e;
            windows[param_1].height = 0x1cc;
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
        windows[param_1].handle = CreateWindowExA(0, "ChildClass", param_5, _f.local_14, _f.local_8, _f.local_10, _f.local_4, _f.local_c, main_window, 0, DAT_006be6fc, 0);
        windows[param_1].previous = current_window;
        *(int *)(DAT_0058ab10 + param_1 * 4) = param_6;
    }
    if (windows[param_1].handle != 0) {
        windows[param_1].kind = param_2;
        ShowWindow(windows[param_1].handle, 1);
        activate_window(param_1);
    }
    return windows[param_1].handle;
}
