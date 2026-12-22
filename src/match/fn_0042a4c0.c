// MATCH: exact
// Oracle function at virtual address 0x0042a4c0.

#include "control.h"
#include "driver.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern char DAT_006adb20[];
extern int marked_driver_row;
extern char text_colour;
extern int draw_text();
extern int driver_name_from_byte();
extern int shade_area();
extern int show_area();
extern int memcpy();

void draw_formula_one_driver(int control, int redraw)
{
    int the_buffer;
    int the_driver;
    int x;

    if (redraw != 0) {
        shade_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x6c, 0x10, 0x700);
    }
    the_driver = panel_controls[control].value;
    the_buffer = (int)(&drivers[the_driver]);
    if (marked_driver_row == control) {
        text_colour = 0xdc;
        memcpy((int)(DAT_006adb20 + 0x3504), the_buffer, 0xae);
    }
    else {
        text_colour = 0xb;
    }
    x = draw_text(driver_name_from_byte(*(char *)(the_buffer)), (control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0);
    if (*(unsigned char *)(the_buffer + 0x30) != 0) {
        draw_text("  *", x, (control - 2) / 4 * 0x11 + 0x46, 0);
    }
    if (redraw != 0) {
        show_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x90, 0x10);
    }
}
