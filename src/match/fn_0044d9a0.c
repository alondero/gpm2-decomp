// MATCH: exact
// Oracle function at virtual address 0x0044d9a0.

extern int main_window;
extern int open_message_box;
extern int message_box_state;
extern int message_box_is_active;
__declspec(dllimport) int __stdcall DefDlgProcA(int, int, int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int __stdcall message_box_message(int handle, int param_2, int param_3, int param_4)
{
    int rect_3;
    int local_8;
    int local_3;
    int local_5;
    int local_12;
    int local_4;
    int local_1;
    char unused_4[8];
    int rect_2;
    int local_2;

    message_box_is_active = 1;
    switch (param_2 & 0xffff) {
    case 0x84:
        local_12 = DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
        if (local_12 == 0x12) {
            return 0;
        }
        return 1;
    case 0x18:
        GetWindowRect(main_window, (int)&rect_3);
        GetWindowRect(handle, (int)&rect_2);
        local_4 = local_1 - rect_2;
        local_5 = local_8 - local_2;
        SetWindowPos(handle, 0, (0x280 - local_4 >> 1) + rect_3, (0x1e0 - local_5 >> 1) + local_3, 0, 0, 5);
        return 0;
    case 2:
        message_box_state = 2;
        open_message_box = 0;
        return 1;
    default:
        return DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
    }
}
