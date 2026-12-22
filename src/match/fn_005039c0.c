// MATCH: exact
// Oracle function at virtual address 0x005039c0.

extern int DAT_0053e874;
extern char DAT_0054e6c0[];
extern int DAT_0054e6c4;
extern int DAT_0054e6c8;
extern int DAT_0054e6cc;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int centre_window();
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

int __stdcall FUN_005039c0(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int text;
        int i;
        int dc;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(handle, main_window);
        DAT_0053e874 = param_4;
        switch (param_4) {
        case 0x63:
            SetWindowTextA(GetDlgItem(handle, 0x3e8), (int)(DAT_0054e6c0 + 0x20));
            break;
        case 1:
            LoadStringA(app_instance, 0x3aa4, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            SetWindowTextA(handle, _f.text);
            ShowWindow(GetDlgItem(handle, -1), 0);
            ShowWindow(GetDlgItem(handle, 0x3e8), 0);
            break;
        }
        CheckRadioButton(handle, 0x3eb, 0x3ee, DAT_0054e6c4 + 0x3eb);
        CheckRadioButton(handle, 0x3ef, 0x3f3, DAT_0054e6cc + 0x3ef);
        return 1;
    case 0xf:
        _f.dc = GetDC(handle);
        ReleaseDC(handle, _f.dc);
        return 0;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
            CheckRadioButton(handle, 0x3eb, 0x3ee, param_3);
            break;
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f3:
            CheckRadioButton(handle, 0x3ef, 0x3f3, param_3);
            break;
        case 5:
            if (DAT_0053e874 == 0x63) {
                GetWindowTextA(GetDlgItem(handle, 0x3e8), (int)(DAT_0054e6c0 + 0x20), 0x14);
            }
            for (_f.i = 0; _f.i < 4; _f.i++) {
                if (IsDlgButtonChecked(handle, _f.i + 0x3eb) != 0) {
                    DAT_0054e6c4 = _f.i;
                }
            }
            for (_f.i = 0; _f.i < 4; _f.i++) {
                if (IsDlgButtonChecked(handle, _f.i + 0x3ef) != 0) {
                    DAT_0054e6cc = _f.i;
                    switch (_f.i) {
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
            EndDialog(handle, 1);
            return 1;
        }
    }
    return 0;
}
