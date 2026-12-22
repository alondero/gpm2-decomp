// MATCH: exact
// Oracle function at virtual address 0x005039c0.

extern int serial_dialog_kind;
extern char link_choice[];
extern int serial_port_choice;
extern int serial_speed;
extern int serial_speed_choice;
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

int __stdcall serial_settings_dialog(int handle, int param_2, int param_3, int param_4)
{
    int text_3;
    int j;
    int dc_2;

    switch (param_2) {
    case 0x110:
        centre_window(handle, main_window);
        serial_dialog_kind = param_4;
        switch (param_4) {
        case 0x63:
            SetWindowTextA(GetDlgItem(handle, 0x3e8), (int)(link_choice + 0x20));
            break;
        case 1:
            LoadStringA(app_instance, 0x3aa4, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            SetWindowTextA(handle, text_3);
            ShowWindow(GetDlgItem(handle, -1), 0);
            ShowWindow(GetDlgItem(handle, 0x3e8), 0);
            break;
        }
        CheckRadioButton(handle, 0x3eb, 0x3ee, serial_port_choice + 0x3eb);
        CheckRadioButton(handle, 0x3ef, 0x3f3, serial_speed_choice + 0x3ef);
        return 1;
    case 0xf:
        dc_2 = GetDC(handle);
        ReleaseDC(handle, dc_2);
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
            if (serial_dialog_kind == 0x63) {
                GetWindowTextA(GetDlgItem(handle, 0x3e8), (int)(link_choice + 0x20), 0x14);
            }
            for (j = 0; j < 4; j++) {
                if (IsDlgButtonChecked(handle, j + 0x3eb) != 0) {
                    serial_port_choice = j;
                }
            }
            for (j = 0; j < 4; j++) {
                if (IsDlgButtonChecked(handle, j + 0x3ef) != 0) {
                    serial_speed_choice = j;
                    switch (j) {
                    case 0:
                        serial_speed = 0x2580;
                        break;
                    case 1:
                        serial_speed = 0x3840;
                        break;
                    case 2:
                        serial_speed = 0x4b00;
                        break;
                    case 3:
                        serial_speed = 0x7080;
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
