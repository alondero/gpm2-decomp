// MATCH: exact
// Oracle function at virtual address 0x004f4a50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b0204;
extern unsigned int class_instance;
extern unsigned int _DAT_005b01fc;
extern char s_APPICON_0071b348[];
extern char s_ChildClass_0071b330[];
LRESULT child_window_message();

void register_window_class(void)
{
    WNDCLASSA local_2c;

    local_2c.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    local_2c.hIcon = LoadIconA(class_instance, s_APPICON_0071b348);
    local_2c.lpszMenuName = (LPCSTR)0x0;
    local_2c.lpszClassName = s_ChildClass_0071b330;
    local_2c.hbrBackground = (HBRUSH)0x6;
    local_2c.hInstance = class_instance;
    local_2c.style = 0x1003;
    local_2c.lpfnWndProc = (void *)child_window_message;
    local_2c.cbWndExtra = 0;
    local_2c.cbClsExtra = 0;
    RegisterClassA(&local_2c);
    _DAT_005b01fc = 0;
    DAT_005b0204 = 0;
}
