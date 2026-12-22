// MATCH: exact
// Oracle function at virtual address 0x004f5250.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned int page_draw;
extern unsigned int _DAT_0066d264;
int FUN_0044e090(HDC param_1);
int FUN_004810e0(void);
int draw_race_page(void);
int draw_race_buttons(unsigned int param_1, int param_2);
int activate_window(int param_1);
int close_window(int param_1);
int find_window(int param_1);
int send_race_action(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void destroy_window(int param_1)
{
    if (param_1 != 0) {
        FUN_0044e090(windows[param_1].memory_dc);
        GlobalFree(*(HGLOBAL *)(&windows[param_1].saved_screen_memory));
        windows[param_1].saved_screen_memory = 0;
        windows[param_1].saved_screen = 0;
        DestroyWindow(*(HWND *)((int)&windows[param_1].handle));
        windows[param_1].in_use = 0;
        windows[param_1].handle = 0;
        switch(windows[param_1].kind) {
        case 3:
            close_window(find_window(7));
            send_race_action(0, 0, 0xe, 1, 0);
            break;
        case 1:
            _DAT_0066d264 = 0;
            FUN_004810e0();
            send_race_action(0, 0, 0xe, 4, 0);
            break;
        case 6:
            send_race_action(0, 0, 0xe, 2, 0);
            break;
        case 5:
            send_race_action(0, 0, 0xe, 3, 0);
            break;
        case 7:
            close_window(find_window(3));
            send_race_action(0, 0, 0xe, 5, 0);
            break;
        case 2:
        case 4:
            break;
        }
        activate_window(0);
        if (((page_draw == draw_race_page) && (1 <= windows[param_1].kind)) &&
            (windows[param_1].kind <= 6)) {
            draw_race_buttons(0xff, 1);
        }
    }
}
