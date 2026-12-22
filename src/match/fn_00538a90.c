// MATCH: exact
// Oracle function at virtual address 0x00538a90.

extern char DAT_00538da0[];
extern int DAT_005425c4;
extern int DAT_005425c8;
extern char DAT_005487a0[];
extern char DAT_0054e6c0[];
extern int DAT_0057b2c0;
extern char DAT_006dace0[];
extern int DAT_006f7348;
extern char DAT_0071eb08[];
extern int FUN_00503930();
extern int FUN_00538170();
extern int FUN_00538620();
__declspec(dllimport) int __stdcall EnableWindow(int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall IsWindowEnabled(int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int sprintf();
struct block_16 { char bytes[16]; };

int __stdcall FUN_00538a90(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_d8;
        int local_d4;
        char local_d0[200];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        FUN_00503930(param_1, DAT_0057b2c0);
        DAT_005425c8 = GetDlgItem(param_1, 0x3ee);
        _f.local_8 = FUN_00538170(0, (int)DAT_00538da0, DAT_005425c8, 0);
        if (_f.local_8 < 0) {
            EndDialog(param_1, 0);
            return 0;
        }
        _f.local_d4 = SendMessageA(DAT_005425c8, 0x18b, 0, 0);
        DAT_005425c4 = 0;
        if (_f.local_d4 != 0) {
            sprintf((int)_f.local_d0, (int)DAT_0071eb08, "GPM2 - ", (int)(DAT_0054e6c0 + 0xfc));
            DAT_005425c4 = SendMessageA(DAT_005425c8, 0x18c, -1, (int)_f.local_d0);
            if (DAT_005425c4 == -1) {
                DAT_005425c4 = 0;
                SendMessageA(DAT_005425c8, 0x186, 0, 0);
            }
            SetFocus(GetDlgItem(param_1, 1));
        }
        else {
            EnableWindow(GetDlgItem(param_1, 1), 0);
            SetFocus(GetDlgItem(param_1, 2));
        }
        LoadStringA(DAT_006f7348, 0x3e82, (int)DAT_006dace0, 0xff);
        _f.local_d8 = (int)DAT_006dace0;
        SetWindowTextA(param_1, _f.local_d8);
        break;
    case 0x111:
        if (((unsigned int)param_3 >> 0x10 & 0xffff) == 1) {
            DAT_005425c4 = SendMessageA(DAT_005425c8, 0x188, 0, 0);
            EnableWindow(GetDlgItem(param_1, 1), 1);
            return 1;
        }
        else {
            if (((unsigned int)param_3 >> 0x10 & 0xffff) == 2) {
                param_3 = 1;
            }
        }
        switch (param_3 & 0xffff) {
        case 1:
            if (IsWindowEnabled(GetDlgItem(param_1, 1)) == 0) {
                return 0;
            }
            _f.local_4 = SendMessageA(DAT_005425c8, 0x199, DAT_005425c4, 0);
            if (_f.local_4 != 0) {
                *(struct block_16 *)DAT_005487a0 = *(struct block_16 *)(_f.local_4);
            }
        case 2:
            FUN_00538620(DAT_005425c8);
            EndDialog(param_1, param_3 == 1 ? 1 : 0);
            break;
        }
        break;
    }
    return 0;
}
