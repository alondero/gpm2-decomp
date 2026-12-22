// MATCH: exact
// Oracle function at virtual address 0x0044ad40.

#include "control.h"

extern char ui_mode;
int draw_box(int x, int y, int width, int height, int style);

void frame_controls(int first, int last, unsigned int flags)
{
    struct {
        int y;
        int x;
        int height;
        int width;
    } f;

    if (ui_mode == '\n') {
        f.x = panel_controls[first].left - 2;
        f.y = panel_controls[first].top - 2;
        f.width = panel_controls[last].right - (panel_controls[first].left - 2);
        f.height = panel_controls[last].bottom - (panel_controls[first].top - 2);
    }
    else {
        f.x = page_controls[first].left - 2;
        f.y = page_controls[first].top - 2;
        f.width = page_controls[last].right -
            (page_controls[first].left - 2);
        f.height = page_controls[last].bottom -
            (page_controls[first].top - 2);
    }
    if ((flags & 2) != 0) {
        flags = flags & 0xfffffffd;
        if (ui_mode == '\n') {
            f.width = panel_controls[last].right <= panel_controls[first].right ?
                panel_controls[first].right : panel_controls[last].right;
            f.height = panel_controls[last].bottom <= panel_controls[first].bottom ?
                panel_controls[first].bottom : panel_controls[last].bottom;
        }
        else {
            f.width = page_controls[last].right <= page_controls[first].right ?
                page_controls[first].right : page_controls[last].right;
            f.height = page_controls[last].bottom <= page_controls[first].bottom ?
                page_controls[first].bottom : page_controls[last].bottom;
        }
        f.width = f.width - f.x;
        f.height = f.height - f.y;
    }
    draw_box(f.x, f.y, f.width, f.height, flags);
}
