// MATCH: exact
// Oracle function at virtual address 0x0041ab00.

#include "text.h"

extern char text_buffer[];
extern int app_instance;
extern int draw_panel_text();
extern int draw_page_background();
extern int draw_injured_driver_rows();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void draw_injured_drivers_page(void)
{
    int y;
    int local_1;

    y = 0x55;
    local_1 = 0x2207;
    draw_page_background(0x2c);
    draw_panel_text(load_text(local_1++), 0x23, 0x3c, 4, 0xb);
    draw_panel_text(load_text(local_1++), 0x23, y, 0, 0x64);
    draw_panel_text(load_text(local_1++), 0x9b, y, 0, 0x64);
    draw_panel_text(load_text(local_1++), 0xfa, y, 0, 0x64);
    draw_panel_text(load_text(local_1++), 0x154, y, 0, 0x64);
    draw_injured_driver_rows(0, 0);
}
