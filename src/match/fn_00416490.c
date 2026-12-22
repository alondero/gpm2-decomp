// MATCH: exact
// Oracle function at virtual address 0x00416490.

#include "control.h"

extern int network_mode;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_006b7575;
extern unsigned char DAT_006b7588;
extern int mouse_x;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int page_subject;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int refresh_panel();
extern int draw_pick_driver_to_hire_panel();
extern int FUN_00416e90();
extern int FUN_00429720();
extern int FUN_0042a220();
extern int FUN_0042aa90();
extern int driver_has_next_contract();
extern int find_driver();
extern int show_message();
extern int show_page();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void pick_driver_to_hire_panel_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int text_2;
        int title_2;
        int text_3;
        int title_3;
        int local_14;
        int driver;
        int local_c;
        int seat;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = DAT_006b7588;
    switch (panel_control) {
    case 0:
        close_panel(0);
        page_subject = player_team;
        if (network_mode != 0) {
            show_page(0);
        }
        return;
    case 1:
        _f.driver = find_driver(page_subject, DAT_006b7575) - 1;
        if (DAT_006b7588 == 0xd) {
        }
        else {
            page_subject = DAT_006b7588;
            _f.driver = find_driver(page_subject, DAT_006b7575) - 1;
            _f.local_c = find_driver(player_team, page_choice_2) - 1;
            if (_f.local_c == -1 && _f.driver >= 0 && FUN_00429720(_f.driver) == 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                _f.title_3 = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                _f.text_3 = (int)text_buffer;
                show_message(main_window, _f.text_3, _f.title_3, 0);
            }
            else {
                if (_f.driver >= 0 && driver_has_next_contract(_f.driver) == 1) {
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    _f.title_2 = (int)title_buffer;
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    show_message(main_window, _f.text_2, _f.title_2, 0);
                }
                else {
                    if (_f.driver >= 0) {
                        close_panel(4);
                        page_choice_1 = _f.driver;
                        FUN_00416e90();
                    }
                }
            }
        }
        return;
    case 2:
        close_panel(4);
        FUN_0042a220();
        return;
    case 3:
        close_panel(4);
        FUN_0042aa90();
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_14 = panel_controls[panel_control].value;
        }
        else {
            _f.local_14 = page_controls[active_control].value;
        }
        if (mouse_x < 0x12c) {
            _f.seat = 0;
        }
        else {
            if (mouse_x < 0x1b8) {
                _f.seat = 1;
            }
            else {
                _f.seat = 2;
            }
        }
        _f.local_c = find_driver(player_team, page_choice_2) - 1;
        _f.driver = find_driver(_f.local_14, _f.seat);
        if (_f.driver != 0 || _f.local_14 == 0xd) {
            if (_f.driver > 0 && driver_has_next_contract(_f.driver - 1) != 0) {
                LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                _f.title = (int)title_buffer;
                LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                show_message(main_window, _f.text, _f.title, 0);
            }
            else {
                DAT_006b7588 = (char)_f.local_14;
                DAT_006b7575 = (char)_f.seat;
                draw_pick_driver_to_hire_panel();
                refresh_panel();
            }
        }
        return;
    }
}
