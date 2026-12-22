// MATCH: exact
// Oracle function at virtual address 0x004f5ec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern char DAT_0058ab10;
extern char DAT_0058abd4;
extern int window_handle;
extern int current_window;
int show_page(unsigned int flags);
int FUN_004f60b0(int window, int x, int y, int width, int height, unsigned char flags);

void FUN_004f5ec0(void)
{
    RECT rect;

    GetClientRect(window_handle, &rect);
    if (((&DAT_0058abd4)[current_window * 0x555a] & 4) == 4) {
        show_page(0);
    }
    else {
        if (((&DAT_0058abd4)[current_window * 0x555a] & 1) == 1) {
            if (*(int *)(&DAT_0058ab10 + current_window * 4) != 0) {
                (**(code **)(&DAT_0058ab10 + current_window * 4))();
            }
            if (((&DAT_0058abd4)[current_window * 0x555a] & 8) == 8) {
                FUN_004f60b0(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                    0);
            }
        }
        else {
            FUN_004f60b0(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top, 0)
                ;
        }
    }
}
