// MATCH: exact
// Oracle function at virtual address 0x0040ac00.

#include "popup.h"

extern int unused_0;
extern int unused_1;
extern int mouse_x;
extern int mouse_y;
extern char DAT_006dc708;
extern int DAT_006e89f0;
extern int DAT_006f7340;
extern char DAT_006f737c;
extern int mouse_is_inside();

int menu_line_at_mouse(void)
{
    int the_old_mouse_x;
    int the_old_mouse_y;
    int i;

    the_old_mouse_x = mouse_x;
    the_old_mouse_y = mouse_y;
    for (i = 0; i < 0xf; i++) {
        if (menu_lines[i].left == 0 && menu_lines[i].top == 0) {
            return 0x270f;
        }
        if ((char)mouse_is_inside(menu_lines[i].left, menu_lines[i].top, menu_lines[i].right, menu_lines[i].bottom) == 1) {
            DAT_006f737c = 0;
            if (DAT_006dc708 == 1 && DAT_006f7340 < i) {
                DAT_006f737c = 1;
                DAT_006e89f0 = menu_lines[i].field_10;
                return 7;
            }
            else {
                return i;
            }
        }
    }
    return 0x270f;
}
