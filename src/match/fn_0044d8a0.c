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
int activate_window(int window);
int store_window(int window, unsigned int handle);
int FUN_004f8950(void);

int show_message_box(unsigned int handle, LPCSTR text, LPCSTR title, unsigned int flags)
{
    int this_second;
    int the_first;
    int the_result;

    the_first = current_window;
    this_second = window_handle;
    FUN_004078a0();
    store_window(current_window, window_handle);
    DAT_0071755c = 1;
    MessageBeep(flags & 0xffff);
    the_result = MessageBoxA((HWND)0x0, text, title, (unsigned int)(unsigned short)flags | 0x2000);
    activate_window(0);
    FUN_004f8950();
    DAT_0071755c = 0;
    if (race_page_open == 1) {
        FUN_004078d0();
    }
    return the_result;
}
