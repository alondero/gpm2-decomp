// MATCH: exact
// Oracle function at virtual address 0x004f6020.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int window_handle;
int FUN_004f5e30(int handle);
int FUN_004f60b0(int window, int x, int y, int width, int height, unsigned char flags);
int push_window(int window);
int pop_window(void);

void FUN_004f6020(int handle)
{
    int iVar1;
    RECT rect;
    int window_2;

    window_2 = FUN_004f5e30(handle);
    iVar1 = 1;
    if (window_2 != -1) {
        GetClientRect(window_handle, &rect);
        if (push_window(0) == -1) {
            iVar1 = 0;
        }
        FUN_004f60b0(window_2, rect.left, rect.top, rect.right - rect.left,
            rect.bottom - rect.top, 2);
        if (iVar1 != 0) {
            pop_window();
        }
    }
}
