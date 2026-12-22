// MATCH: exact
// Oracle function at virtual address 0x00414cd0.

#include "driver.h"
#include "team.h"

extern int network_mode;
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int page_choice_2;
extern char unsaved_changes;
extern char text_buffer[];
extern char player_team[];
extern char DAT_006e574c[];
extern char title_buffer[];
extern int page_subject;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int close_panel();
extern int driver_name();
extern int draw_team_bar();
extern int FUN_00414700();
extern int FUN_00414a10();
extern int show_driver_new_role_panel();
extern int show_pick_driver_to_hire_panel();
extern int FUN_00416e90();
extern int contract_value();
extern int FUN_0042ae40();
extern int FUN_0042ae80();
extern int driver_has_next_contract();
extern int FUN_0042b140();
extern int FUN_0042b1d0();
extern int FUN_0042b270();
extern int FUN_0042b430();
extern int find_driver();
extern int show_message();
extern int show_page();
extern int book_payment();
extern int money_text();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memcpy();
extern int sprintf();

void FUN_00414cd0(void)
{
#pragma pack(push, 1)
    struct {
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        char local_e0;
        char local_df;
        char local_de[54];
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        char local_98[152];
    } _f;
#pragma pack(pop)

    _f.local_a4 = panel_control;
    switch (_f.local_a4) {
    case 0:
        close_panel(0);
        return;
    case 1:
        page_subject = *(short *)player_team;
        _f.local_a0 = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (_f.local_a0 == -1) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.local_e4 = (int)title_buffer;
            LoadStringA(app_instance, 0x2200, (int)text_buffer, 0xff);
            _f.local_e8 = (int)text_buffer;
            show_message(main_window, _f.local_e8, _f.local_e4, 0);
        }
        else {
            if (_f.local_a0 >= 0 && FUN_0042b140(*(short *)player_team, page_choice_2) == 0) {
                if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == _f.local_a0) {
                    LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                    _f.local_ec = (int)text_buffer;
                    sprintf((int)_f.local_98, _f.local_ec, driver_name(_f.local_a0));
                }
                else {
                    LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                    _f.local_f0 = (int)text_buffer;
                    sprintf((int)_f.local_98, _f.local_f0, driver_name(_f.local_a0));
                }
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                _f.local_f4 = (int)text_buffer;
                show_message(main_window, (int)_f.local_98, _f.local_f4, 0);
            }
            else {
                if (FUN_0042ae40(*(short *)player_team, page_choice_2) != 0) {
                    _f.local_9c = FUN_0042b1d0(*(short *)player_team, page_choice_2);
                    _f.local_a0 = FUN_0042ae80(*(short *)player_team, page_choice_2);
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    _f.local_f8 = (int)text_buffer;
                    sprintf((int)_f.local_98, _f.local_f8, driver_name(_f.local_a0), _f.local_9c);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_fc = (int)text_buffer;
                    if (show_message(main_window, (int)_f.local_98, _f.local_fc, 4) == 7) {
                        return;
                    }
                }
                if (driver_has_next_contract(_f.local_a0) != 0) {
                    LoadStringA(app_instance, 0x2204, (int)text_buffer, 0xff);
                    _f.local_100 = (int)text_buffer;
                    sprintf((int)_f.local_98, _f.local_100, driver_name(_f.local_a0));
                    LoadStringA(app_instance, 0x2205, (int)title_buffer, 0xff);
                    _f.local_104 = (int)title_buffer;
                    show_message(main_window, (int)_f.local_98, _f.local_104, 0);
                }
                else {
                    page_choice_1 = _f.local_a0;
                    close_panel(4);
                    FUN_00416e90();
                }
            }
        }
        return;
    case 2:
        _f.local_a0 = find_driver(*(short *)player_team, page_choice_2) - 1;
        if (_f.local_a0 >= 0 && FUN_0042b140(*(short *)player_team, page_choice_2) == 0) {
            if (teams[*(short *)player_team].contracts[page_choice_2 + 4].person == _f.local_a0) {
                LoadStringA(app_instance, 0x3b71, (int)text_buffer, 0xff);
                _f.local_108 = (int)text_buffer;
                sprintf((int)_f.local_98, _f.local_108, driver_name(_f.local_a0));
            }
            else {
                LoadStringA(app_instance, 0x2206, (int)text_buffer, 0xff);
                _f.local_10c = (int)text_buffer;
                sprintf((int)_f.local_98, _f.local_10c, driver_name(_f.local_a0));
            }
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            _f.local_110 = (int)text_buffer;
            show_message(main_window, (int)_f.local_98, _f.local_110, 0);
            return;
        }
        else {
            if (FUN_0042ae40(*(short *)player_team, page_choice_2) != 0) {
                _f.local_9c = FUN_0042b1d0(*(short *)player_team, page_choice_2);
                _f.local_a0 = FUN_0042ae80(*(short *)player_team, page_choice_2);
                if (_f.local_9c != 0) {
                    LoadStringA(app_instance, 0x3af4, (int)text_buffer, 0xff);
                    _f.local_114 = (int)text_buffer;
                    sprintf((int)_f.local_98, _f.local_114, driver_name(_f.local_a0), _f.local_9c);
                    LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                    _f.local_118 = (int)text_buffer;
                    if (show_message(main_window, (int)_f.local_98, _f.local_118, 4) == 7) {
                        return;
                    }
                }
            }
        }
        close_panel(4);
        show_pick_driver_to_hire_panel();
        return;
    case 3:
        if (page_choice_2 == 2 && find_driver(*(short *)player_team, 2) == 0) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.local_11c = (int)title_buffer;
            LoadStringA(app_instance, 0x23b0, (int)text_buffer, 0xff);
            _f.local_120 = (int)text_buffer;
            show_message(main_window, _f.local_120, _f.local_11c, 0);
        }
        else {
            close_panel(4);
            show_driver_new_role_panel();
        }
        return;
    case 4:
    case 5:
        if (ui_mode == 0xa) {
            _f.local_124 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_124 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_124 == 1) {
            _f.local_a8 = FUN_0042b270(*(short *)player_team, page_choice_2);
            LoadStringA(app_instance, 0x1fdf, (int)text_buffer, 0xff);
            _f.local_128 = (int)text_buffer;
            sprintf((int)_f.local_98, _f.local_128, money_text(_f.local_a8));
            LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
            _f.local_12c = (int)text_buffer;
            if (show_message(main_window, (int)_f.local_98, _f.local_12c, 1) == 1) {
                unsaved_changes = 1;
                book_payment(*(short *)player_team, 0xe, _f.local_a8);
                (teams[*(short *)player_team].dismissals)++;
                teams[*(short *)player_team].contracts[page_choice_2 + 4].is_signed = 0;
                if (network_mode != 0) {
                    memcpy((int)_f.local_de, (int)(&teams[*(short *)player_team].contracts[page_choice_2 + 4]), 0x34);
                    _f.local_e0 = *(char *)player_team;
                    _f.local_df = page_choice_2 + 4;
                    send_packet(0x4a, 0, 0xfe, 0, (int)&_f.local_e0, 0x36);
                }
                close_panel(4);
                draw_team_bar(1);
                FUN_00414700(*(short *)player_team, page_choice_2, 1);
                FUN_00414a10();
            }
        }
        else {
            if (ui_mode == 0xa) {
                _f.local_130 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_130 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            if (_f.local_130 == 2) {
                _f.local_a0 = find_driver(*(short *)player_team, 2) - 1;
                _f.local_a8 = contract_value(_f.local_a0);
                LoadStringA(app_instance, 0x1fde, (int)text_buffer, 0xff);
                _f.local_134 = (int)text_buffer;
                sprintf((int)_f.local_98, _f.local_134, driver_name(_f.local_a0), money_text(_f.local_a8));
                LoadStringA(app_instance, 0x2201, (int)text_buffer, 0xff);
                _f.local_138 = (int)text_buffer;
                if (show_message(main_window, (int)_f.local_98, _f.local_138, 1) == 1) {
                    unsaved_changes = 1;
                    book_payment(*(short *)player_team, 0xe, _f.local_a8);
                    (teams[*(short *)player_team].dismissals)++;
                    drivers[_f.local_a0].team = 0xe;
                    drivers[_f.local_a0].absence_cause = 0;
                    drivers[_f.local_a0].absence_races = 0;
                    FUN_0042b430();
                    close_panel(4);
                    show_page(0);
                    LoadStringA(app_instance, 0x12e, (int)title_buffer, 0xff);
                    _f.local_13c = (int)title_buffer;
                    LoadStringA(app_instance, 0x2768, (int)text_buffer, 0xff);
                    _f.local_140 = (int)text_buffer;
                    show_message(main_window, _f.local_140, _f.local_13c, 0);
                }
            }
        }
        return;
    }
}
