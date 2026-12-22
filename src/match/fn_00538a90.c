// MATCH: exact
// Oracle function at virtual address 0x00538a90.

extern char window_title_prefix[];
extern char add_session_to_list[];
extern int chosen_session_row;
extern int session_list_box;
extern char chosen_session[];
extern char link_choice[];
extern int link_window;
extern char text_buffer[];
extern int app_instance;
extern int centre_window();
extern int list_direct_play_sessions();
extern int free_session_list();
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

int __stdcall sessions_dialog(int handle, int param_2, int param_3, int param_4)
{
    int local_1;
    char the_lparam[200];
    int text_8;
    int local_2;
    int local_d4;

    switch (param_2) {
    case 0x110:
        centre_window(handle, link_window);
        session_list_box = GetDlgItem(handle, 0x3ee);
        local_2 = list_direct_play_sessions(0, (int)add_session_to_list, session_list_box, 0);
        if (local_2 < 0) {
            EndDialog(handle, 0);
            return 0;
        }
        local_d4 = SendMessageA(session_list_box, 0x18b, 0, 0);
        chosen_session_row = 0;
        if (local_d4 != 0) {
            sprintf((int)the_lparam, "%s%s", window_title_prefix, (int)(link_choice + 0xfc));
            chosen_session_row = SendMessageA(session_list_box, 0x18c, -1, (int)the_lparam);
            if (chosen_session_row == -1) {
                chosen_session_row = 0;
                SendMessageA(session_list_box, 0x186, 0, 0);
            }
            SetFocus(GetDlgItem(handle, 1));
        }
        else {
            EnableWindow(GetDlgItem(handle, 1), 0);
            SetFocus(GetDlgItem(handle, 2));
        }
        LoadStringA(app_instance, 0x3e82, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        SetWindowTextA(handle, text_8);
        break;
    case 0x111:
        if (((unsigned int)param_3 >> 0x10 & 0xffff) == 1) {
            chosen_session_row = SendMessageA(session_list_box, 0x188, 0, 0);
            EnableWindow(GetDlgItem(handle, 1), 1);
            return 1;
        }
        else {
            if (((unsigned int)param_3 >> 0x10 & 0xffff) == 2) {
                param_3 = 1;
            }
        }
        switch (param_3 & 0xffff) {
        case 1:
            if (IsWindowEnabled(GetDlgItem(handle, 1)) == 0) {
                return 0;
            }
            local_1 = SendMessageA(session_list_box, 0x199, chosen_session_row, 0);
            if (local_1 != 0) {
                *(struct block_16 *)chosen_session = *(struct block_16 *)(local_1);
            }
        case 2:
            free_session_list(session_list_box);
            EndDialog(handle, param_3 == 1 ? 1 : 0);
            break;
        }
        break;
    }
    return 0;
}
