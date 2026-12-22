// MATCH: exact
// Oracle function at virtual address 0x0043dcb0.

#include "control.h"
#include "team.h"

extern char DAT_00697430[];
extern int page_choice_1;
extern int page_choice_2;
extern int mouse_x;
extern int panel_y;
extern int panel_x;
extern int graphics_buffer;
extern int panel_control;
extern int close_panel();
extern int refresh_panel();
extern int draw_picture();
extern int FUN_0043cc80();
extern int FUN_0043dc10();
extern int FUN_00443f30();
extern int show_quick_start_page();
extern int FUN_0044b000();

void team_logo_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = (mouse_x - panel_controls[2].left) / 0x26;
    _f.local_4 = *(int *)DAT_00697430;
    switch (panel_control) {
    case 0:
        teams[page_choice_1].logo = *(char *)DAT_00697430;
    case 1:
        close_panel(4);
        if (page_choice_2 == 0) {
            FUN_0043cc80();
        }
        else {
            if (page_choice_2 == 1) {
                FUN_00443f30();
            }
            else {
                if (page_choice_2 == 2) {
                    show_quick_start_page();
                }
            }
        }
        return;
    case 2:
        *(int *)DAT_00697430 = _f.local_8;
        break;
    case 3:
        *(int *)DAT_00697430 = _f.local_8 + 8;
        break;
    case 4:
        *(int *)DAT_00697430 = _f.local_8 + 0x10;
        break;
    case 5:
        *(int *)DAT_00697430 = _f.local_8 + 0x18;
        break;
    case 6:
        *(int *)DAT_00697430 = _f.local_8 + 0x20;
        break;
    case 7:
        if (*(int *)DAT_00697430 % 8 != 0) {
            (*(int *)DAT_00697430)--;
        }
        else {
            panel_control = 0;
        }
        break;
    case 8:
        if (*(int *)DAT_00697430 % 8 != 7) {
            (*(int *)DAT_00697430)++;
        }
        else {
            panel_control = 0;
        }
        break;
    case 9:
        if (*(int *)DAT_00697430 > 7) {
            *(int *)DAT_00697430 -= 8;
        }
        else {
            panel_control = 0;
        }
        break;
    case 0xa:
        if (*(int *)DAT_00697430 < 0x20) {
            *(int *)DAT_00697430 += 8;
        }
        else {
            panel_control = 0;
        }
        break;
    }
    if (panel_control != 0) {
        _f.local_10 = panel_x + 0x19;
        _f.local_c = panel_y + 0x37;
        _f.local_14 = _f.local_4 % 8 * 0x26 + _f.local_10;
        _f.local_18 = _f.local_4 / 8 * 0x26 + _f.local_c;
        FUN_0044b000(_f.local_14 - 2, _f.local_18 - 2, 0x24, 0x24, 0x700);
        draw_picture(_f.local_4, _f.local_14, _f.local_18, 0x20, 0x20, graphics_buffer);
        _f.local_14 = *(int *)DAT_00697430 % 8 * 0x26 + _f.local_10;
        _f.local_18 = *(int *)DAT_00697430 / 8 * 0x26 + _f.local_c;
        FUN_0043dc10(_f.local_14 - 2, _f.local_18 - 2, 0x24, 0x24, 0xb);
        refresh_panel();
    }
}
