// MATCH: exact
// Oracle function at virtual address 0x0044d9a0.

extern int main_window;
extern int DAT_00715000;
extern int DAT_0071755c;
extern int DAT_00717564;
__declspec(dllimport) int __stdcall DefDlgProcA(int, int, int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int __stdcall FUN_0044d9a0(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int rect;
        int local_20;
        char pad_1[8];
        int rect_2;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    DAT_00717564 = 1;
    switch (param_2 & 0xffff) {
    case 0x84:
        _f.local_4 = DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
        if (_f.local_4 == 0x12) {
            return 0;
        }
        return 1;
    case 0x18:
        GetWindowRect(main_window, (int)&_f.rect);
        GetWindowRect(handle, (int)&_f.rect_2);
        _f.local_28 = _f.local_c - _f.rect_2;
        _f.local_2c = _f.local_8 - _f.local_10;
        SetWindowPos(handle, 0, (0x280 - _f.local_28 >> 1) + _f.rect, (0x1e0 - _f.local_2c >> 1) + _f.local_20, 0, 0, 5);
        return 0;
    case 2:
        DAT_0071755c = 2;
        DAT_00715000 = 0;
        return 1;
    default:
        return DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
    }
}
