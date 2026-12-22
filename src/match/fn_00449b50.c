// MATCH: exact
// Oracle function at virtual address 0x00449b50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned int DAT_006e57a4;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00449b50(int param_1, int param_2)
{
    int iVar1;

    int local_8;

    local_8 = 0xb;
    if ((&page_choice_1)[0] == param_1) {
        local_8 = 0xdc;
    }
    LoadStringA(app_instance, param_1 + 0x1cbb, &title_buffer, 0xff);
    iVar1 = (int)&title_buffer;
    draw_panel_text(iVar1, 0x16, param_1 * 0x11 + 0x1e, 0, local_8);
    draw_line(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x2d, panel_controls[2].right,
        param_1 * 0x11 + panel_y + 0x2d, 0xe);
    if (param_2 != 0) {
        show_area(panel_controls[2].left, param_1 * 0x11 + panel_y + 0x1e, panel_controls[2].right - DAT_006e57a4, 0x10)
            ;
    }
}
