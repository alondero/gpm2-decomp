// MATCH: exact
// Oracle function at virtual address 0x0042a4c0.

#include "control.h"
#include "driver.h"

extern char DAT_006adb20[];
extern int DAT_006b7580;
extern char text_colour;
extern int draw_text();
extern int driver_name_from_byte();
extern int shade_area();
extern int show_area();
extern int memcpy();

void FUN_0042a4c0(int control, int redraw)
{
#pragma pack(push, 1)
    struct {
        int driver;
        int x;
        int buffer;
    } _f;
#pragma pack(pop)

    if (redraw != 0) {
        shade_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x6c, 0x10, 0x700);
    }
    _f.driver = panel_controls[control].value;
    _f.buffer = (int)(&drivers[_f.driver]);
    if ((DAT_006b7580 + 0) == control) {
        text_colour = 0xdc;
        memcpy((int)(DAT_006adb20 + 0x3504), _f.buffer, 0xae);
    }
    else {
        text_colour = 0xb;
    }
    _f.x = draw_text(driver_name_from_byte(*(char *)(_f.buffer)), (control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0);
    if (*(unsigned char *)(_f.buffer + 0x30) != 0) {
        draw_text("  *", _f.x, (control - 2) / 4 * 0x11 + 0x46, 0);
    }
    if (redraw != 0) {
        show_area((control - 2) % 4 * 0x96 + 0x2d, (control - 2) / 4 * 0x11 + 0x46, 0x90, 0x10);
    }
}
