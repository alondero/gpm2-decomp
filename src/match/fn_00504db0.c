// MATCH: exact
// Oracle function at virtual address 0x00504db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int link_window;
extern unsigned int DAT_0057b2e2;
extern unsigned int DAT_0057b3d0;
extern unsigned int class_instance;
extern unsigned int main_window;
extern unsigned char DAT_0071ba08;
extern unsigned char DAT_0071ba0c;
extern char s_CMBClass_0071b9d0[];
extern char s_ChatClass_0071b9b0[];
extern char s_NullClass_0071b9c0[];
extern char s_myedit_0071ba14[];
int FUN_00505210();
LRESULT FUN_005053e0();
int FUN_00505a40();
LRESULT chat_window_message();

unsigned int register_chat_classes(HINSTANCE instance)
{
    struct frame {
        HWND hWnd;
        WNDCLASSA local_34;
        unsigned int atom;
        LONG temp;
    } s;

    if (instance == (HINSTANCE)0x0) {
        instance = (HINSTANCE)GetWindowLongA(link_window, -6);
    }
    s.hWnd = CreateWindowExA(0, &DAT_0071ba0c, &DAT_0071ba08, 0x40000000, 0, 0, 0, 0, main_window, (HMENU)0x0,
        class_instance, (LPVOID)0x0);
    s.temp = GetWindowLongA(s.hWnd, -4);
    DAT_0057b2e2 = s.temp;
    s.local_34.lpfnWndProc = (void *)FUN_00505210;
    s.local_34.hInstance = class_instance;
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = s_myedit_0071ba14;
    s.local_34.style = GetClassLongA(s.hWnd, -0x1a);
    s.local_34.cbClsExtra = GetClassLongA(s.hWnd, -0x14);
    s.local_34.cbWndExtra = GetClassLongA(s.hWnd, -0x12);
    s.local_34.hIcon = (HICON)GetClassLongA(s.hWnd, -0xe);
    s.local_34.hCursor = (HCURSOR)GetClassLongA(s.hWnd, -0xc);
    s.local_34.hbrBackground = (HBRUSH)GetClassLongA(s.hWnd, -10);
    DestroyWindow(s.hWnd);
    s.atom = RegisterClassA(&s.local_34);
    s.local_34.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = s_CMBClass_0071b9d0;
    s.local_34.hbrBackground = GetStockObject(1);
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)FUN_005053e0;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    RegisterClassA(&s.local_34);
    DAT_0057b3d0 = 0;
    s.local_34.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_WAIT);
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = s_NullClass_0071b9c0;
    s.local_34.hbrBackground = (HBRUSH)0x6;
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)FUN_00505a40;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    RegisterClassA(&s.local_34);
    s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.local_34.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = s_ChatClass_0071b9b0;
    s.local_34.hbrBackground = GetStockObject(1);
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)chat_window_message;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    return RegisterClassA(&s.local_34);
}
