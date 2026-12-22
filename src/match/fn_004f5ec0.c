// MATCH: exact
// Oracle function at virtual address 0x004f5ec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern char DAT_0058ab10;
extern char DAT_0058abd4;
extern int window_handle;
extern int current_window;
int show_page(unsigned int param_1);
int FUN_004f60b0(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned char param_6);

void FUN_004f5ec0(void)
{
    RECT local_14;

    GetClientRect(window_handle, &local_14);
    if (((&DAT_0058abd4)[current_window * 0x555a] & 4) == 4) {
        show_page(0);
    }
    else {
        if (((&DAT_0058abd4)[current_window * 0x555a] & 1) == 1) {
            if (*(int *)(&DAT_0058ab10 + current_window * 4) != 0) {
                (**(code **)(&DAT_0058ab10 + current_window * 4))();
            }
            if (((&DAT_0058abd4)[current_window * 0x555a] & 8) == 8) {
                FUN_004f60b0(current_window, 0, 0, local_14.right - local_14.left, local_14.bottom - local_14.top,
                    0);
            }
        }
        else {
            FUN_004f60b0(current_window, 0, 0, local_14.right - local_14.left, local_14.bottom - local_14.top, 0)
                ;
        }
    }
}
