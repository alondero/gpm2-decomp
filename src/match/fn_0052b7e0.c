// MATCH: exact
// Oracle function at virtual address 0x0052b7e0.

#include "car.h"

extern int page_choice_2;
extern int panel_y;
extern char DAT_006e574c[];
extern int panel_x;
extern int panel_control;
extern int draw_panel_text();
extern int close_panel();
extern int driver_name();
extern int show_area();
extern int FUN_0052b4d0();

void select_car_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (panel_control) {
    case 0:
        close_panel(4);
        FUN_0052b4d0(*(int *)(DAT_006e574c + (page_choice_2 << 6)));
        return;
    case 1:
        close_panel(0);
        return;
    default:
        if (panel_control != page_choice_2) {
            _f.local_4 = page_choice_2 - 2;
            if (_f.local_4 >= 0) {
                if (_f.local_4 >= 0xd) {
                    _f.local_8 = _f.local_4 - 0xd << 4;
                }
                else {
                    _f.local_8 = _f.local_4 << 4;
                }
                draw_panel_text(driver_name(cars[*(int *)(DAT_006e574c + (page_choice_2 << 6))].driver), (_f.local_4 < 0xd ? 0x23 : 0xf0) - 0xa, _f.local_8 + 0x24, 0, 0xb);
                if (_f.local_4 >= 0xd) {
                    _f.local_c = _f.local_4 - 0xd << 4;
                }
                else {
                    _f.local_c = _f.local_4 << 4;
                }
                show_area((_f.local_4 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)_f.local_c + 0x24) + panel_y, 0x96, 0x10);
            }
            page_choice_2 = panel_control;
            _f.local_4 = page_choice_2 - 2;
            if (_f.local_4 >= 0xd) {
                _f.local_10 = _f.local_4 - 0xd << 4;
            }
            else {
                _f.local_10 = _f.local_4 << 4;
            }
            draw_panel_text(driver_name(cars[*(int *)(DAT_006e574c + (page_choice_2 << 6))].driver), (_f.local_4 < 0xd ? 0x23 : 0xf0) - 0xa, _f.local_10 + 0x24, 0, 0x64);
            if (_f.local_4 >= 0xd) {
                _f.local_14 = _f.local_4 - 0xd << 4;
            }
            else {
                _f.local_14 = _f.local_4 << 4;
            }
            show_area((_f.local_4 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)_f.local_14 + 0x24) + panel_y, 0x96, 0x10);
        }
        return;
    }
}
