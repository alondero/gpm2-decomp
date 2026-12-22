// MATCH: exact
// Oracle function at virtual address 0x004f8f80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int main_window;
extern char s_DebugWin_0071b398[];
LRESULT debug_window_message();

unsigned int register_debug_window_class(HINSTANCE instance)
{
    struct {
        WNDCLASSA local_2c;
    } s;

    if (instance == (HINSTANCE)0x0) {
        instance = (HINSTANCE)GetWindowLongA(main_window, -6);
    }
    s.local_2c.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.local_2c.hIcon = (HICON)GetClassLongA(main_window, -0xe);
    s.local_2c.lpszMenuName = MAKEINTRESOURCE(0x6d);
    s.local_2c.lpszClassName = s_DebugWin_0071b398;
    s.local_2c.hbrBackground = (HBRUSH)0x6;
    s.local_2c.hInstance = instance;
    s.local_2c.style = 0x1003;
    s.local_2c.lpfnWndProc = (void *)debug_window_message;
    s.local_2c.cbWndExtra = 0;
    s.local_2c.cbClsExtra = 0;
    return RegisterClassA(&s.local_2c);
}
