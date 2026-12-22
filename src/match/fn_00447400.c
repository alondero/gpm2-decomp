// MATCH: exact
// Oracle function at virtual address 0x00447400.

#include "team.h"

extern short page_context;
extern char DAT_00692f9c[];
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_006e574c[];
extern char ui_mode;
extern int scratch_buffer;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int FUN_0043cc80();
extern int FUN_00443f30();
extern int FUN_00447270();
extern int FUN_00447300();
extern int shade_control();
extern int enable_control();
extern int FUN_00451620();

void car_colours_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    _f.local_4 = scratch_buffer;
    switch (panel_control) {
    case 1:
        for (; _f.local_c < 0xd; _f.local_c++) {
            teams[_f.local_c].livery = *(char *)(_f.local_4);
            _f.local_4 += 4;
        }
    case 0:
        close_panel(4);
        if (page_context == 1) {
            FUN_00443f30();
        }
        else {
            if (page_context == 2) {
                FUN_0043cc80();
            }
        }
        return;
    case 2:
        _f.local_8 = page_choice_2;
        page_choice_2 = -1;
        if (ui_mode == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        FUN_00447300(_f.local_10, 1);
        FUN_00447300(_f.local_8, 1);
        page_choice_3 = 0;
        FUN_00447270(1);
        shade_control(2, 0);
        FUN_00451620(2, 1);
        return;
    default:
        if (page_choice_3 == 0) {
            _f.local_8 = page_choice_2;
            if (ui_mode == 0xa) {
                page_choice_2 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                page_choice_2 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            FUN_00447300(_f.local_8, 1);
            FUN_00447300(page_choice_2, 1);
            page_choice_3 = 1;
            FUN_00447270(1);
            enable_control(2, 1);
        }
        else {
            _f.local_8 = teams[page_choice_2].livery;
            if (ui_mode == 0xa) {
                _f.local_14 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_14 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            teams[page_choice_2].livery = teams[_f.local_14].livery;
            if (ui_mode == 0xa) {
                _f.local_18 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_18 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            teams[_f.local_18].livery = (char)_f.local_8;
            _f.local_8 = page_choice_2;
            page_choice_2 = -1;
            if (ui_mode == 0xa) {
                _f.local_1c = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_1c = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            FUN_00447300(_f.local_1c, 1);
            FUN_00447300(_f.local_8, 1);
            page_choice_3 = 0;
            FUN_00447270(1);
            shade_control(2, 0);
            FUN_00451620(2, 1);
        }
        return;
    }
}
