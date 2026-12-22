// MATCH: exact
// Oracle function at virtual address 0x004f8f80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e932c;
extern char s_DebugWin_0071b398[];
LRESULT FUN_004f9150();

unsigned int FUN_004f8f80(HINSTANCE param_1)
{
    struct {
        WNDCLASSA local_2c;
    } s;

    if (param_1 == (HINSTANCE)0x0) {
        param_1 = (HINSTANCE)GetWindowLongA(DAT_006e932c, -6);
    }
    s.local_2c.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.local_2c.hIcon = (HICON)GetClassLongA(DAT_006e932c, -0xe);
    s.local_2c.lpszMenuName = MAKEINTRESOURCE(0x6d);
    s.local_2c.lpszClassName = s_DebugWin_0071b398;
    s.local_2c.hbrBackground = (HBRUSH)0x6;
    s.local_2c.hInstance = param_1;
    s.local_2c.style = 0x1003;
    s.local_2c.lpfnWndProc = (void *)FUN_004f9150;
    s.local_2c.cbWndExtra = 0;
    s.local_2c.cbClsExtra = 0;
    return RegisterClassA(&s.local_2c);
}
