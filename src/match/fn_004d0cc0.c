// MATCH: exact
// Oracle function at virtual address 0x004d0cc0.

#include "chassis.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern short page_context;
extern char DAT_00692f9c[];
extern char DAT_0069def6[];
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern char DAT_00715080;
extern int panel_control;
extern short current_year;
extern int active_control;
extern char DAT_00719a08[];
extern char DAT_00719a0c[];
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int show_seat_and_car_page();
extern int book_payment();
extern int prefixed_money_text();
extern int next_event();
extern int FUN_004d0030();
extern int FUN_004d0200();
extern int FUN_004d15d0();
extern int FUN_004d1de0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void buy_parts_page_action(void)
{
#pragma pack(push, 1)
    struct {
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
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = current_year;
    _f.local_d0 = season_number;
    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        _f.local_e0 = 0;
        for (_f.local_d8 = 0; _f.local_d8 < 3; _f.local_d8++) {
            if (((short (*)[72])(&chassis[player_team][0].season_built))[_f.local_d8][0] < _f.local_d0) {
                _f.local_e0++;
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && _f.local_e0 == 0 && teams[player_team].chassis_year < _f.local_cc) {
            teams[player_team].chassis_percent = 0;
            teams[player_team].chassis_work = 0;
            teams[player_team].chassis_year = _f.local_cc;
            FUN_004d15d0(player_team);
            LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
            _f.local_e4 = (int)title_buffer;
            LoadStringA(app_instance, 0x26f8, (int)text_buffer, 0xff);
            _f.local_e8 = (int)text_buffer;
            show_message(main_window, _f.local_e8, _f.local_e4, 0);
        }
        if (page_context == 0xa) {
            if (network_mode != 0 && network_player != 0) {
                FUN_004d1de0(0xfe, player_team);
            }
            next_event();
        }
        else {
            DAT_00715080 = 0xff;
            show_seat_and_car_page();
        }
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_ec = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_ec = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_ec < 0x64) {
            if (ui_mode == 0xa) {
                _f.local_e0 = *(int *)(DAT_006e574c + (panel_control << 6));
            }
            else {
                _f.local_e0 = *(int *)(DAT_00692f9c + (active_control << 6));
            }
            if ((active_control & 1) != 0) {
                if (((unsigned char (*)[144])(&chassis[player_team][0].engine_fitted))[_f.local_e0][0] != 0) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_f0 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26ee, (int)text_buffer, 0xff);
                    _f.local_f4 = (int)text_buffer;
                    if (show_message(main_window, _f.local_f4, _f.local_f0, 1) == 2) {
                        return;
                    }
                }
                _f.local_d4 = *(int *)(DAT_0069def6 + (teams[player_team].engine << 5));
                if ((unsigned int)teams[player_team].cash > _f.local_d4) {
                    LoadStringA(app_instance, 0x26f3, (int)text_buffer, 0xff);
                    _f.local_f8 = (int)text_buffer;
                    sprintf((int)_f.local_c8, _f.local_f8, prefixed_money_text((int)DAT_00719a08, _f.local_d4));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_fc = (int)title_buffer;
                    if (show_message(main_window, (int)_f.local_c8, _f.local_fc, 1) == 1) {
                        ((char (*)[144])(&chassis[player_team][0].engine_fitted))[_f.local_e0][0] = 1;
                        book_payment(player_team, 0x10, _f.local_d4);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_100 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    _f.local_104 = (int)text_buffer;
                    show_message(main_window, _f.local_104, _f.local_100, 0);
                }
            }
            else {
                if (((short (*)[72])(&chassis[player_team][0].season_built))[_f.local_e0][0] == _f.local_d0) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_108 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f0, (int)text_buffer, 0xff);
                    _f.local_10c = (int)text_buffer;
                    if (show_message(main_window, _f.local_10c, _f.local_108, 1) == 2) {
                        return;
                    }
                }
                if (teams[player_team].chassis_percent >= 0x64) {
                    _f.local_dc = _f.local_d0;
                }
                else {
                    _f.local_dc = teams[player_team].chassis_year - 0x7cc;
                }
                _f.local_d4 = FUN_004d0030(player_team, 1);
                if ((unsigned int)teams[player_team].cash > _f.local_d4) {
                    LoadStringA(app_instance, 0x26f2, (int)text_buffer, 0xff);
                    _f.local_110 = (int)text_buffer;
                    sprintf((int)_f.local_c8, _f.local_110, _f.local_dc + 0x7cc, prefixed_money_text((int)DAT_00719a0c, _f.local_d4));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_114 = (int)title_buffer;
                    if (show_message(main_window, (int)_f.local_c8, _f.local_114, 1) == 1) {
                        FUN_004d0200(player_team, _f.local_e0, _f.local_dc);
                        book_payment(player_team, 0xf, _f.local_d4);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.local_118 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    _f.local_11c = (int)text_buffer;
                    show_message(main_window, _f.local_11c, _f.local_118, 0);
                }
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
