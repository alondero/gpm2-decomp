// MATCH: exact
// Oracle function at virtual address 0x004f4a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int window_place_count;
extern unsigned int class_instance;
extern unsigned int last_window_place;
extern char child_class_name[];
LRESULT child_window_message();

void register_window_class(void)
{
    WNDCLASSA local_2c;

    local_2c.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    local_2c.hIcon = LoadIconA(class_instance, "APPICON");
    local_2c.lpszMenuName = (LPCSTR)0x0;
    local_2c.lpszClassName = child_class_name;
    local_2c.hbrBackground = (HBRUSH)0x6;
    local_2c.hInstance = class_instance;
    local_2c.style = 0x1003;
    local_2c.lpfnWndProc = (void *)child_window_message;
    local_2c.cbWndExtra = 0;
    local_2c.cbClsExtra = 0;
    RegisterClassA(&local_2c);
    last_window_place = 0;
    window_place_count = 0;
}
