// MATCH: exact
// Oracle function at virtual address 0x0044d8a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char race_page_open;
extern unsigned int window_handle;
extern unsigned int DAT_0071755c;
extern unsigned int current_window;
int FUN_004078a0(void);
int FUN_004078d0(void);
int activate_window(int param_1);
int store_window(int param_1, unsigned int param_2);
int FUN_004f8950(void);

int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4)
{
    struct {
        int result;
        int second;
        int first;
    } s;

    s.first = current_window;
    s.second = window_handle;
    FUN_004078a0();
    store_window(current_window, window_handle);
    DAT_0071755c = 1;
    MessageBeep(param_4 & 0xffff);
    s.result = MessageBoxA((HWND)0x0, param_2, param_3, (unsigned int)(unsigned short)param_4 | 0x2000);
    activate_window(0);
    FUN_004f8950();
    DAT_0071755c = 0;
    if (race_page_open == 1) {
        FUN_004078d0();
    }
    return s.result;
}
