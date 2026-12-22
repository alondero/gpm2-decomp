// MATCH: exact
// Oracle function at virtual address 0x00445e60.

#include "driver.h"

extern int page_choice_1;
extern char page_choice_2[];
extern char page_choice_3[];
extern int mouse_y;
extern int scratch_buffer;
extern int panel_control;
extern int close_panel();
extern int show_customise_game_panel();
extern int find_driver();
extern int FUN_00445c10();
extern int FUN_00445cf0();
extern int shade_control();
extern int enable_control();

void swap_drivers_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        unsigned char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = mouse_y - 0x7f >> 4;
    _f.local_8 = scratch_buffer;
    _f.local_c = 0;
    _f.local_10 = _f.local_10 > 0 ? _f.local_10 : 0;
    switch (panel_control) {
    case 1:
        for (; _f.local_c < 0x4e; _f.local_c++) {
            drivers[_f.local_c].team = *(char *)(_f.local_8);
            _f.local_8++;
            drivers[_f.local_c].seat = *(char *)(_f.local_8);
            _f.local_8++;
        }
    case 0:
        page_choice_1 = 0;
        close_panel(4);
        show_customise_game_panel();
        return;
    case 2:
        page_choice_1 = 0;
        shade_control(2, 1);
        FUN_00445cf0(*(int *)page_choice_3, *(int *)page_choice_3, *(int *)page_choice_2, 0xb, 0, 1);
        FUN_00445c10(1);
        return;
    default:
        if (_f.local_10 < 0xd) {
            if (page_choice_1 == 0) {
                page_choice_1 = 1;
                *(int *)page_choice_2 = panel_control - 3;
                *(int *)page_choice_3 = _f.local_10;
                enable_control(2, 1);
                FUN_00445cf0(*(int *)page_choice_3, *(int *)page_choice_3, *(int *)page_choice_2, 0xdc, 0, 1);
                FUN_00445c10(1);
            }
            else {
                page_choice_1 = 0;
                _f.local_4 = find_driver(*(int *)page_choice_3, *(int *)page_choice_2);
                _f.local_14 = find_driver(_f.local_10, panel_control - 3);
                if (_f.local_4 != 0) {
                    drivers[_f.local_4 - 1].team = (char)_f.local_10;
                    drivers[_f.local_4 - 1].seat = panel_control - 3;
                }
                if (_f.local_14 != 0) {
                    drivers[_f.local_14 - 1].team = *(char *)page_choice_3;
                    drivers[_f.local_14 - 1].seat = *(char *)page_choice_2;
                }
                FUN_00445cf0(_f.local_10, _f.local_10, panel_control - 3, 0xb, 0, 1);
                FUN_00445cf0(*(int *)page_choice_3, *(int *)page_choice_3, *(int *)page_choice_2, 0xb, 0, 1);
                shade_control(2, 1);
                FUN_00445c10(1);
            }
        }
        return;
    }
}
