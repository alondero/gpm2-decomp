// MATCH: exact
// Oracle function at virtual address 0x004f5ec0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef int code();

extern char window_draw_calls;
extern char DAT_0058abd4;
extern int window_handle;
extern int current_window;
int show_page(unsigned int flags);
int paint_window(int window, int x, int y, int width, int height, unsigned char flags);

void redraw_current_window(void)
{
    RECT rect;

    GetClientRect(window_handle, &rect);
    if (((&DAT_0058abd4)[current_window * 0x555a] & 4) == 4) {
        show_page(0);
    }
    else {
        if (((&DAT_0058abd4)[current_window * 0x555a] & 1) == 1) {
            if (*(int *)(&window_draw_calls + current_window * 4) != 0) {
                (**(code **)(&window_draw_calls + current_window * 4))();
            }
            if (((&DAT_0058abd4)[current_window * 0x555a] & 8) == 8) {
                paint_window(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top,
                    0);
            }
        }
        else {
            paint_window(current_window, 0, 0, rect.right - rect.left, rect.bottom - rect.top, 0)
                ;
        }
    }
}
