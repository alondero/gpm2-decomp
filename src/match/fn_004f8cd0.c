// MATCH: exact
// Oracle function at virtual address 0x004f8cd0.

#include "rect.h"

extern char app_title[];
extern char debug_class_name[];
extern int debug_kinds;
extern int debug_filter;
extern int debug_window_options;
extern int debug_window;
extern int main_window;
extern int clear_debug_lines();
extern int register_debug_window_class();
extern int hook_debug_mouse();
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetClassInfoA(int, int, int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int create_debug_window(int param_1, int param_2, int param_3)
{
    int this_result;
    struct rect this_area;
    int local_34;
    int local_1;
    int local_5;
    int local_4;
    int local_3;
    char local_2[40];

    this_result = 0;
    if (param_3 == 0) {
        param_1 = 0x64;
        param_2 = -1;
        param_3 = 6;
        param_3 = 0xa;
    }
    if ((param_3 & 0x40) != 0) {
        this_result = 0;
    }
    else {
        debug_window_options = param_3;
        local_1 = GetWindowLongA(main_window, -6);
        if (GetClassInfoA(local_1, debug_class_name, (int)local_2) == 0) {
            this_result = register_debug_window_class(0);
        }
        this_result = 1;
        if (this_result != 0) {
            GetWindowRect(GetDesktopWindow(), (int)&this_area);
            local_3 = 0x96;
            local_34 = 0x190;
            if ((param_3 & 2) != 0) {
                local_5 = this_area.right - local_3;
            }
            else {
                local_5 = 0;
            }
            if ((param_3 & 8) != 0) {
                local_4 = this_area.bottom - local_34;
            }
            else {
                local_4 = 0;
            }
            debug_window = CreateWindowExA(0, debug_class_name, app_title, 0xf0000, local_5, local_4, local_3, local_34, 0, 0, local_1, 0);
            if (debug_window != 0) {
                this_result = 1;
                if ((param_3 & 0x10) != 0) {
                    ShowWindow(debug_window, 6);
                }
                else {
                    ShowWindow(debug_window, 5);
                }
                debug_kinds = param_2;
                debug_filter = -1;
                if (param_1 > 1) {
                    param_1 = 1;
                }
                clear_debug_lines();
                if (hook_debug_mouse() == 0) {
                    MessageBoxA(main_window, "Message Hook failed to open", "DebugWin", 0);
                }
            }
        }
    }
    return this_result;
}
