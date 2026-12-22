// MATCH: exact
// Oracle function at virtual address 0x004f6020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int window_handle;
int window_with_handle(int handle);
int paint_window(int window, int x, int y, int width, int height, unsigned char flags);
int push_window(int window);
int pop_window(void);

void paint_window_with_handle(int handle)
{
    int iVar1;
    RECT rect;
    int window_2;

    window_2 = window_with_handle(handle);
    iVar1 = 1;
    if (window_2 != -1) {
        GetClientRect(window_handle, &rect);
        if (push_window(0) == -1) {
            iVar1 = 0;
        }
        paint_window(window_2, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, 2);
        if (iVar1 != 0) {
            pop_window();
        }
    }
}
