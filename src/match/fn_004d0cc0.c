// MATCH: exact
// Oracle function at virtual address 0x004d0cc0.

#include "control.h"
#include "engine.h"
#include "chassis.h"
#include "team.h"

extern int network_player;
extern int network_mode;
extern short page_context;
extern unsigned char season_number;
extern char text_buffer[];
extern short player_team;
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
        int text;
        int title;
        int title_2;
        int format;
        int text_2;
        int title_3;
        int text_3;
        int title_4;
        int title_5;
        int format_2;
        int text_4;
        int title_6;
        int control_value;
        int text_5;
        int title_7;
        int control_value_2;
        int season;
        int i;
        int amount;
        int season_2;
        int local_cc;
        char text_6[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = current_year;
    _f.season_2 = season_number;
    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        _f.control_value_2 = 0;
        for (_f.i = 0; _f.i < 3; _f.i++) {
            if (((short (*)[72])(&chassis[player_team][0].season_built))[_f.i][0] < _f.season_2) {
                _f.control_value_2++;
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && _f.control_value_2 == 0 && teams[player_team].chassis_year < _f.local_cc) {
            teams[player_team].chassis_percent = 0;
            teams[player_team].chassis_work = 0;
            teams[player_team].chassis_year = _f.local_cc;
            FUN_004d15d0(player_team);
            LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
            _f.title_7 = (int)title_buffer;
            LoadStringA(app_instance, 0x26f8, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            show_message(main_window, _f.text_5, _f.title_7, 0);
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
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (_f.control_value < 0x64) {
            if (ui_mode == 0xa) {
                _f.control_value_2 = panel_controls[panel_control].value;
            }
            else {
                _f.control_value_2 = page_controls[active_control].value;
            }
            if ((active_control & 1) != 0) {
                if (((unsigned char (*)[144])(&chassis[player_team][0].engine_fitted))[_f.control_value_2][0] != 0) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title_6 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26ee, (int)text_buffer, 0xff);
                    _f.text_4 = (int)text_buffer;
                    if (show_message(main_window, _f.text_4, _f.title_6, 1) == 2) {
                        return;
                    }
                }
                _f.amount = engines[teams[player_team].engine].price;
                if ((unsigned int)teams[player_team].cash > _f.amount) {
                    LoadStringA(app_instance, 0x26f3, (int)text_buffer, 0xff);
                    _f.format_2 = (int)text_buffer;
                    sprintf((int)_f.text_6, _f.format_2, prefixed_money_text((int)DAT_00719a08, _f.amount));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title_5 = (int)title_buffer;
                    if (show_message(main_window, (int)_f.text_6, _f.title_5, 1) == 1) {
                        ((char (*)[144])(&chassis[player_team][0].engine_fitted))[_f.control_value_2][0] = 1;
                        book_payment(player_team, 0x10, _f.amount);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title_4 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    _f.text_3 = (int)text_buffer;
                    show_message(main_window, _f.text_3, _f.title_4, 0);
                }
            }
            else {
                if (((short (*)[72])(&chassis[player_team][0].season_built))[_f.control_value_2][0] == _f.season_2) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title_3 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f0, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    if (show_message(main_window, _f.text_2, _f.title_3, 1) == 2) {
                        return;
                    }
                }
                if (teams[player_team].chassis_percent >= 0x64) {
                    _f.season = _f.season_2;
                }
                else {
                    _f.season = teams[player_team].chassis_year - 0x7cc;
                }
                _f.amount = FUN_004d0030(player_team, 1);
                if ((unsigned int)teams[player_team].cash > _f.amount) {
                    LoadStringA(app_instance, 0x26f2, (int)text_buffer, 0xff);
                    _f.format = (int)text_buffer;
                    sprintf((int)_f.text_6, _f.format, _f.season + 0x7cc, prefixed_money_text((int)DAT_00719a0c, _f.amount));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title_2 = (int)title_buffer;
                    if (show_message(main_window, (int)_f.text_6, _f.title_2, 1) == 1) {
                        FUN_004d0200(player_team, _f.control_value_2, _f.season);
                        book_payment(player_team, 0xf, _f.amount);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    _f.title = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    show_message(main_window, _f.text, _f.title, 0);
                }
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
