// MATCH: exact
// Oracle function at virtual address 0x005039c0.

extern int DAT_0053e874;
extern char DAT_0054e6c0[];
extern int DAT_0054e6c4;
extern int DAT_0054e6c8;
extern int DAT_0054e6cc;
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00503930();
__declspec(dllimport) int __stdcall CheckRadioButton(int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall GetWindowTextA(int, int, int);
__declspec(dllimport) int __stdcall IsDlgButtonChecked(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int __stdcall FUN_005039c0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        FUN_00503930(param_1, DAT_006e932c);
        DAT_0053e874 = param_4;
        switch (param_4) {
        case 0x63:
            SetWindowTextA(GetDlgItem(param_1, 0x3e8), (int)(DAT_0054e6c0 + 0x20));
            break;
        case 1:
            LoadStringA(DAT_006f7348, 0x3aa4, (int)DAT_006dace0, 0xff);
            _f.local_c = (int)DAT_006dace0;
            SetWindowTextA(param_1, _f.local_c);
            ShowWindow(GetDlgItem(param_1, -1), 0);
            ShowWindow(GetDlgItem(param_1, 0x3e8), 0);
            break;
        }
        CheckRadioButton(param_1, 0x3eb, 0x3ee, DAT_0054e6c4 + 0x3eb);
        CheckRadioButton(param_1, 0x3ef, 0x3f3, DAT_0054e6cc + 0x3ef);
        return 1;
    case 0xf:
        _f.local_4 = GetDC(param_1);
        ReleaseDC(param_1, _f.local_4);
        return 0;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
            CheckRadioButton(param_1, 0x3eb, 0x3ee, param_3);
            break;
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f3:
            CheckRadioButton(param_1, 0x3ef, 0x3f3, param_3);
            break;
        case 5:
            if (DAT_0053e874 == 0x63) {
                GetWindowTextA(GetDlgItem(param_1, 0x3e8), (int)(DAT_0054e6c0 + 0x20), 0x14);
            }
            for (_f.local_8 = 0; _f.local_8 < 4; _f.local_8++) {
                if (IsDlgButtonChecked(param_1, _f.local_8 + 0x3eb) != 0) {
                    DAT_0054e6c4 = _f.local_8;
                }
            }
            for (_f.local_8 = 0; _f.local_8 < 4; _f.local_8++) {
                if (IsDlgButtonChecked(param_1, _f.local_8 + 0x3ef) != 0) {
                    DAT_0054e6cc = _f.local_8;
                    switch (_f.local_8) {
                    case 0:
                        DAT_0054e6c8 = 0x2580;
                        break;
                    case 1:
                        DAT_0054e6c8 = 0x3840;
                        break;
                    case 2:
                        DAT_0054e6c8 = 0x4b00;
                        break;
                    case 3:
                        DAT_0054e6c8 = 0x7080;
                        break;
                    }
                }
            }
        case 2:
            EndDialog(param_1, 1);
            return 1;
        }
    }
    return 0;
}
