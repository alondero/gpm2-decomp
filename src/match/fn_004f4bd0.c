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
    int window_x;
    int window_place_9;
    int the_place_height;
    int windows_version_7;
    int window_y;
    int default_width;
    int place_top_3;
    int the_height;
    int the_window_place;
    int style;
    int default_place;

    window_place_9 = 0xf0;
    the_height = 0xf0;
    window_x = -0x80000000;
    window_y = -0x80000000;
    default_place = -0x80000000;
    place_top_3 = -0x80000000;
    default_width = 0xf0;
    the_place_height = 0xf0;
    if (windows[window].handle == 0) {
        window_place_9 = find_window_place(kind);
        if (window_place_9 != -1) {
            the_window_place = (int)(window_places + window_place_9 * 0x14 + 4);
            windows_version_7 = GetVersion();
            if ((unsigned char)windows_version_7 >= 4 || (unsigned char)(((unsigned short)windows_version_7 >> 8) & 0xff) == 0x5f) {
                *(int *)(the_window_place + 8) += GetSystemMetrics(7) * 2;
                *(int *)(the_window_place + 0xc) += GetSystemMetrics(8) * 2;
            }
            else {
                *(int *)(the_window_place + 8) -= GetSystemMetrics(7);
                *(int *)(the_window_place + 0xc) -= GetSystemMetrics(8);
            }
            windows_version_7 = (unsigned int)(windows_version_7 & 0xffff) >> 8 & 0xff;
        }
        else {
            the_window_place = (int)&default_place;
            if (place != 0) {
                *(int *)(the_window_place) = *(int *)(place);
                *(int *)(the_window_place + 4) = *(int *)(place + 4);
                *(int *)(the_window_place + 8) = *(int *)(place + 8);
                *(int *)(the_window_place + 0xc) = *(int *)(place + 0xc);
            }
            if (windows_has_new_shell() == 0) {
                *(int *)(the_window_place + 8) -= 4;
                *(int *)(the_window_place + 0xc) -= 2;
            }
        }
        window_x = *(int *)(the_window_place);
        window_y = *(int *)(the_window_place + 4);
        window_place_9 = *(int *)(the_window_place + 8);
        the_height = *(int *)(the_window_place + 0xc);
        main_window_x = window_x;
        main_window_y = window_y;
        main_window_width = window_place_9;
        main_window_height = the_height;
        if ((flags & 0x10) != 0) {
            window_place_9 += GetSystemMetrics(5) * 2;
            the_height += GetSystemMetrics(6);
        }
        else {
            window_place_9 += GetSystemMetrics(7) * 2;
            the_height += GetSystemMetrics(8) * 2;
            the_height -= GetSystemMetrics(6);
        }
        the_height += GetSystemMetrics(4);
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
        style = 0xcf0000;
        if ((flags & 0x10) != 0) {
            style &= -0x50001;
        }
        if ((flags & 0x40) != 0) {
            style &= -0x80001;
        }
        if ((flags & 0x80) != 0) {
            style &= -0x20001;
        }
        windows[window].handle = CreateWindowExA(0, child_class_name, title, style, window_x, window_y, window_place_9, the_height, main_window, 0, class_instance, 0);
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
