// MATCH: exact
// Oracle function at virtual address 0x004f8f80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int main_window;
extern char debug_class_name[];
LRESULT debug_window_message();

unsigned int register_debug_window_class(HINSTANCE instance)
{
    WNDCLASSA local_2c;

    if (instance == (HINSTANCE)0x0) {
        instance = (HINSTANCE)GetWindowLongA(main_window, -6);
    }
    local_2c.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    local_2c.hIcon = (HICON)GetClassLongA(main_window, -0xe);
    local_2c.lpszMenuName = MAKEINTRESOURCE(0x6d);
    local_2c.lpszClassName = debug_class_name;
    local_2c.hbrBackground = (HBRUSH)0x6;
    local_2c.hInstance = instance;
    local_2c.style = 0x1003;
    local_2c.lpfnWndProc = (void *)debug_window_message;
    local_2c.cbWndExtra = 0;
    local_2c.cbClsExtra = 0;
    return RegisterClassA(&local_2c);
}
