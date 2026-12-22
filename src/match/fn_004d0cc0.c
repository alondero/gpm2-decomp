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
extern char page_background;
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
extern int chassis_order_cost();
extern int build_chassis();
extern int reset_chassis_test_laps();
extern int FUN_004d1de0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void buy_parts_page_action(void)
{
    int text_4;
    int title_9;
    int title_8;
    int format_l;
    int text_2;
    int title_7;
    int the_text;
    int title;
    int title_5;
    int this_format;
    int text;
    int the_title;
    int this_control_value;
    int this_text;
    int title_a;
    int control_value_4;
    int season_m;
    int c;
    int this_amount;
    int season_j;
    int local_8;
    char text_9[200];

    local_8 = current_year;
    season_j = season_number;
    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        control_value_4 = 0;
        for (c = 0; c < 3; c++) {
            if (((short (*)[72])(&chassis[player_team][0].season_built))[c][0] < season_j) {
                control_value_4++;
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && control_value_4 == 0 && teams[player_team].chassis_year < local_8) {
            teams[player_team].chassis_percent = 0;
            teams[player_team].chassis_work = 0;
            teams[player_team].chassis_year = local_8;
            reset_chassis_test_laps(player_team);
            LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
            title_a = (int)title_buffer;
            LoadStringA(app_instance, 0x26f8, (int)text_buffer, 0xff);
            this_text = (int)text_buffer;
            show_message(main_window, this_text, title_a, 0);
        }
        if (page_context == 0xa) {
            if (network_mode != 0 && network_player != 0) {
                FUN_004d1de0(0xfe, player_team);
            }
            next_event();
        }
        else {
            page_background = 0xff;
            show_seat_and_car_page();
        }
        return;
    default:
        if (ui_mode == 0xa) {
            this_control_value = panel_controls[panel_control].value;
        }
        else {
            this_control_value = page_controls[active_control].value;
        }
        if (this_control_value < 0x64) {
            if (ui_mode == 0xa) {
                control_value_4 = panel_controls[panel_control].value;
            }
            else {
                control_value_4 = page_controls[active_control].value;
            }
            if ((active_control & 1) != 0) {
                if (((unsigned char (*)[144])(&chassis[player_team][0].engine_fitted))[control_value_4][0] != 0) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    the_title = (int)title_buffer;
                    LoadStringA(app_instance, 0x26ee, (int)text_buffer, 0xff);
                    text = (int)text_buffer;
                    if (show_message(main_window, text, the_title, 1) == 2) {
                        return;
                    }
                }
                this_amount = engines[teams[player_team].engine].price;
                if ((unsigned int)teams[player_team].cash > this_amount) {
                    LoadStringA(app_instance, 0x26f3, (int)text_buffer, 0xff);
                    this_format = (int)text_buffer;
                    sprintf((int)text_9, this_format, prefixed_money_text((int)DAT_00719a08, this_amount));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    title_5 = (int)title_buffer;
                    if (show_message(main_window, (int)text_9, title_5, 1) == 1) {
                        ((char (*)[144])(&chassis[player_team][0].engine_fitted))[control_value_4][0] = 1;
                        book_payment(player_team, 0x10, this_amount);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    title = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    the_text = (int)text_buffer;
                    show_message(main_window, the_text, title, 0);
                }
            }
            else {
                if (((short (*)[72])(&chassis[player_team][0].season_built))[control_value_4][0] == season_j) {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    title_7 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f0, (int)text_buffer, 0xff);
                    text_2 = (int)text_buffer;
                    if (show_message(main_window, text_2, title_7, 1) == 2) {
                        return;
                    }
                }
                if (teams[player_team].chassis_percent >= 0x64) {
                    season_m = season_j;
                }
                else {
                    season_m = teams[player_team].chassis_year - 0x7cc;
                }
                this_amount = chassis_order_cost(player_team, 1);
                if ((unsigned int)teams[player_team].cash > this_amount) {
                    LoadStringA(app_instance, 0x26f2, (int)text_buffer, 0xff);
                    format_l = (int)text_buffer;
                    sprintf((int)text_9, format_l, season_m + 0x7cc, prefixed_money_text((int)DAT_00719a0c, this_amount));
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    title_8 = (int)title_buffer;
                    if (show_message(main_window, (int)text_9, title_8, 1) == 1) {
                        build_chassis(player_team, control_value_4, season_m);
                        book_payment(player_team, 0xf, this_amount);
                        show_page(0);
                    }
                }
                else {
                    LoadStringA(app_instance, 0x26ef, (int)title_buffer, 0xff);
                    title_9 = (int)title_buffer;
                    LoadStringA(app_instance, 0x26f1, (int)text_buffer, 0xff);
                    text_4 = (int)text_buffer;
                    show_message(main_window, text_4, title_9, 0);
                }
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
