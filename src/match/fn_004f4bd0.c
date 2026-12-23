// MATCH: exact
// Oracle function at virtual address 0x004f4bd0.

#include "window.h"

extern char child_class_name[];
extern char window_draw_calls[];
extern char window_places[];
extern int main_window_x;
extern int main_window_y;
extern int main_window_width;
extern int main_window_height;
extern int class_instance;
extern int main_window;
extern int current_window;
extern int activate_window();
extern int find_window_place();
extern int windows_has_new_shell();
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetVersion(void);
__declspec(dllimport) int __stdcall ShowWindow(int, int);

int create_window(int window, int kind, int place, int flags, int title, int draw)
{
    int local_8;
    int window_place_9;
    int local_1;
    int windows_version_5;
    int local_9;
    int local_2;
    int local_3;
    int local_13;
    int local_18;
    int local_14;
    int local_4;

    window_place_9 = 0xf0;
    local_13 = 0xf0;
    local_8 = -0x80000000;
    local_9 = -0x80000000;
    local_4 = -0x80000000;
    local_3 = -0x80000000;
    local_2 = 0xf0;
    local_1 = 0xf0;
    if (windows[window].handle == 0) {
        window_place_9 = find_window_place(kind);
        if (window_place_9 != -1) {
            local_18 = (int)(window_places + window_place_9 * 0x14 + 4);
            windows_version_5 = GetVersion();
            if ((unsigned char)windows_version_5 >= 4 || (unsigned char)(((unsigned short)windows_version_5 >> 8) & 0xff) == 0x5f) {
                *(int *)(local_18 + 8) += GetSystemMetrics(7) * 2;
                *(int *)(local_18 + 0xc) += GetSystemMetrics(8) * 2;
            }
            else {
                *(int *)(local_18 + 8) -= GetSystemMetrics(7);
                *(int *)(local_18 + 0xc) -= GetSystemMetrics(8);
            }
            windows_version_5 = (unsigned int)(windows_version_5 & 0xffff) >> 8 & 0xff;
        }
        else {
            local_18 = (int)&local_4;
            if (place != 0) {
                *(int *)(local_18) = *(int *)(place);
                *(int *)(local_18 + 4) = *(int *)(place + 4);
                *(int *)(local_18 + 8) = *(int *)(place + 8);
                *(int *)(local_18 + 0xc) = *(int *)(place + 0xc);
            }
            if (windows_has_new_shell() == 0) {
                *(int *)(local_18 + 8) -= 4;
                *(int *)(local_18 + 0xc) -= 2;
            }
        }
        local_8 = *(int *)(local_18);
        local_9 = *(int *)(local_18 + 4);
        window_place_9 = *(int *)(local_18 + 8);
        local_13 = *(int *)(local_18 + 0xc);
        main_window_x = local_8;
        main_window_y = local_9;
        main_window_width = window_place_9;
        main_window_height = local_13;
        if ((flags & 0x10) != 0) {
            window_place_9 += GetSystemMetrics(5) * 2;
            local_13 += GetSystemMetrics(6);
        }
        else {
            window_place_9 += GetSystemMetrics(7) * 2;
            local_13 += GetSystemMetrics(8) * 2;
            local_13 -= GetSystemMetrics(6);
        }
        local_13 += GetSystemMetrics(4);
        if ((flags & 0x20) != 0 && place != 0) {
            if ((flags & 0x10) != 0) {
                *(int *)(place + 8) += GetSystemMetrics(5) * 2;
                *(int *)(place + 0xc) += GetSystemMetrics(6);
            }
            else {
                *(int *)(place + 8) += GetSystemMetrics(7) * 2;
                *(int *)(place + 0xc) += GetSystemMetrics(8) * 2;
                *(int *)(place + 0xc) -= GetSystemMetrics(6);
            }
            *(int *)(place + 0xc) += GetSystemMetrics(4);
            windows[window].width = *(int *)(place + 8);
            windows[window].height = *(int *)(place + 0xc);
        }
        else {
            windows[window].width = 0x27e;
            windows[window].height = 0x1cc;
        }
        local_14 = 0xcf0000;
        if ((flags & 0x10) != 0) {
            local_14 &= -0x50001;
        }
        if ((flags & 0x40) != 0) {
            local_14 &= -0x80001;
        }
        if ((flags & 0x80) != 0) {
            local_14 &= -0x20001;
        }
        windows[window].handle = CreateWindowExA(0, child_class_name, title, local_14, local_8, local_9, window_place_9, local_13, main_window, 0, class_instance, 0);
        windows[window].previous = current_window;
        *(int *)(window_draw_calls + window * 4) = draw;
    }
    if (windows[window].handle != 0) {
        windows[window].kind = kind;
        ShowWindow(windows[window].handle, 1);
        activate_window(window);
    }
    return windows[window].handle;
}
