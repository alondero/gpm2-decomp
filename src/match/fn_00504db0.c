// MATCH: exact
// Oracle function at virtual address 0x00504db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int link_window;
extern unsigned int old_edit_proc;
extern unsigned int message_window;
extern unsigned int class_instance;
extern unsigned int main_window;
extern char message_class_name[];
extern char chat_class_name[];
extern char s_NullClass_0071b9c0[];
extern char s_myedit_0071ba14[];
int chat_edit_proc();
LRESULT message_window_proc();
int empty_window_proc();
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
    s.hWnd = CreateWindowExA(0, "EDIT", " ", 0x40000000, 0, 0, 0, 0, main_window, (HMENU)0x0,
        class_instance, (LPVOID)0x0);
    s.temp = GetWindowLongA(s.hWnd, -4);
    old_edit_proc = s.temp;
    s.local_34.lpfnWndProc = (void *)chat_edit_proc;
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
    s.local_34.lpszClassName = message_class_name;
    s.local_34.hbrBackground = GetStockObject(1);
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)message_window_proc;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    RegisterClassA(&s.local_34);
    message_window = 0;
    s.local_34.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_WAIT);
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = s_NullClass_0071b9c0;
    s.local_34.hbrBackground = (HBRUSH)0x6;
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)empty_window_proc;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    RegisterClassA(&s.local_34);
    s.local_34.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.local_34.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.local_34.lpszMenuName = (LPCSTR)0x0;
    s.local_34.lpszClassName = chat_class_name;
    s.local_34.hbrBackground = GetStockObject(1);
    s.local_34.hInstance = instance;
    s.local_34.style = 0x1003;
    s.local_34.lpfnWndProc = (void *)chat_window_message;
    s.local_34.cbWndExtra = 0;
    s.local_34.cbClsExtra = 0;
    return RegisterClassA(&s.local_34);
}
