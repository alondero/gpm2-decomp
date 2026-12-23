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
int chat_edit_proc();
LRESULT message_window_proc();
int empty_window_proc();
LRESULT chat_window_message();

unsigned int register_chat_classes(HINSTANCE instance)
{
    struct frame {
        HWND hWnd;
        WNDCLASSA window_class;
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
    s.window_class.lpfnWndProc = (void *)chat_edit_proc;
    s.window_class.hInstance = class_instance;
    s.window_class.lpszMenuName = (LPCSTR)0x0;
    s.window_class.lpszClassName = "myedit";
    s.window_class.style = GetClassLongA(s.hWnd, -0x1a);
    s.window_class.cbClsExtra = GetClassLongA(s.hWnd, -0x14);
    s.window_class.cbWndExtra = GetClassLongA(s.hWnd, -0x12);
    s.window_class.hIcon = (HICON)GetClassLongA(s.hWnd, -0xe);
    s.window_class.hCursor = (HCURSOR)GetClassLongA(s.hWnd, -0xc);
    s.window_class.hbrBackground = (HBRUSH)GetClassLongA(s.hWnd, -10);
    DestroyWindow(s.hWnd);
    s.atom = RegisterClassA(&s.window_class);
    s.window_class.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.window_class.lpszMenuName = (LPCSTR)0x0;
    s.window_class.lpszClassName = message_class_name;
    s.window_class.hbrBackground = GetStockObject(1);
    s.window_class.hInstance = instance;
    s.window_class.style = 0x1003;
    s.window_class.lpfnWndProc = (void *)message_window_proc;
    s.window_class.cbWndExtra = 0;
    s.window_class.cbClsExtra = 0;
    RegisterClassA(&s.window_class);
    message_window = 0;
    s.window_class.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_WAIT);
    s.window_class.lpszMenuName = (LPCSTR)0x0;
    s.window_class.lpszClassName = "NullClass";
    s.window_class.hbrBackground = (HBRUSH)0x6;
    s.window_class.hInstance = instance;
    s.window_class.style = 0x1003;
    s.window_class.lpfnWndProc = (void *)empty_window_proc;
    s.window_class.cbWndExtra = 0;
    s.window_class.cbClsExtra = 0;
    RegisterClassA(&s.window_class);
    s.window_class.hCursor = LoadCursorA((HINSTANCE)0x0, IDC_ARROW);
    s.window_class.hIcon = (HICON)GetClassLongA(link_window, -0xe);
    s.window_class.lpszMenuName = (LPCSTR)0x0;
    s.window_class.lpszClassName = chat_class_name;
    s.window_class.hbrBackground = GetStockObject(1);
    s.window_class.hInstance = instance;
    s.window_class.style = 0x1003;
    s.window_class.lpfnWndProc = (void *)chat_window_message;
    s.window_class.cbWndExtra = 0;
    s.window_class.cbClsExtra = 0;
    return RegisterClassA(&s.window_class);
}
