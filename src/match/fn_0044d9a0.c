// MATCH: exact
// Oracle function at virtual address 0x0044d9a0.

#include "rect.h"

extern int main_window;
extern int open_message_box;
extern int message_box_state;
extern int message_box_is_active;
__declspec(dllimport) int __stdcall DefDlgProcA(int, int, int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

int __stdcall message_box_message(int handle, int param_2, int param_3, int param_4)
{
    struct rect area_k;
    struct rect area_p;
    int height_k;
    int local_12;
    int width;

    message_box_is_active = 1;
    switch (param_2 & 0xffff) {
    case 0x84:
        local_12 = DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
        if (local_12 == 0x12) {
            return 0;
        }
        return 1;
    case 0x18:
        GetWindowRect(main_window, (int)&area_k);
        GetWindowRect(handle, (int)&area_p);
        width = area_p.right - area_p.left;
        height_k = area_p.bottom - area_p.top;
        SetWindowPos(handle, 0, (0x280 - width >> 1) + area_k.left, (0x1e0 - height_k >> 1) + area_k.top, 0, 0, 5);
        return 0;
    case 2:
        message_box_state = 2;
        open_message_box = 0;
        return 1;
    default:
        return DefDlgProcA(handle, param_2 & 0xffff, param_3, param_4);
    }
}
