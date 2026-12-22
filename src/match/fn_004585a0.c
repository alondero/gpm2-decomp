// MATCH: exact
// Oracle function at virtual address 0x004585a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "chassis.h"

extern short page_context;
extern char DAT_006909d8;
extern char page_text;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_007178e8;
int advance_game(char param_1);
int FUN_0042cbf0();
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page_busy(int a1);
int FUN_00450770(void);
int icon_bar_action(void);
int FUN_00453950();
int FUN_00453a20(void);
unsigned int FUN_00459df0(int param_1);
int show_part_shelf_panel(void);
int show_wind_tunnel_page(void);
int show_other_car_designs_panel(void);
int show_copy_plans_panel(void);
int FUN_00462e60(char param_1);
int show_staff_time_panel(int param_1);
int FUN_004655a0(int param_1, int param_2);
int show_car_report_page(int param_1);
int FUN_00467da0();
int show_new_parts_panel(void);
int show_research_menu_page(void);
int start_session(int param_1);
int FUN_004c1760(int param_1, int param_2);
int FUN_005135d0(int a1, int a2, int a3);
int sprintf();

void externals_page_action(void)
{
#pragma pack(push, 1)
    struct {
        char * s8;
        char * s7;
        char * s6;
        char * s5;
        char * s4;
        char * s3;
        int sel;
        char * s2;
        char * s1;
        int valid;
        int result;
    } _f;
#pragma pack(pop)

    _f.result = 0;
    _f.valid = 1;
    switch(active_control) {
    case 0:
        if ((page_context != 5) && (page_context != 7)) {
            advance_game(0);
        }
        break;
    case 1:
        if (page_context == 6) {
            FUN_00462e60(2);
        }
        else {
            show_other_car_designs_panel();
        }
        return;
    case 2:
        if (page_context == 6) {
            FUN_00462e60(1);
        }
        else {
            if (player_team == page_choice_1) {
                if (FUN_004655a0(page_choice_1, page_choice_2) != 0) {
                    show_copy_plans_panel();
                }
                else {
                }
            }
            else {
                LoadStringA(app_instance, 0x1a1e, &title_buffer, 0xff);
                _f.s1 = &title_buffer;
                LoadStringA(app_instance, 0x1a1d, &text_buffer, 0xff);
                _f.s2 = &text_buffer;
                show_message(main_window, _f.s2, _f.s1, 0);
            }
        }
        return;
    case 3:
        FUN_0042cbf0();
        if (page_context == 0) {
            FUN_00453950();
        }
        else if (page_context == 5) {
            FUN_005135d0((int)player_team, page_choice_2, 0);
        }
        else if (page_context == 7) {
            FUN_00467da0();
        }
        else if (page_context == 6) {
            show_research_menu_page();
        }
        else {
            start_session((int)page_context);
        }
        return;
    case 4:
        _f.result = FUN_00459df0(page_choice_2);
        sprintf((char *)&page_text + 0x47e, &DAT_007178e8,
            (int)chassis[page_choice_1][page_choice_2].ballast);
        break;
    default:
        _f.sel = (ui_mode == '\n') ? panel_controls[panel_control].value
            : page_controls[active_control].value;
        if (_f.sel >= 100) {
            FUN_0042cbf0();
            icon_bar_action();
            return;
        }
    }
    if (((active_control != 0x14) && (_f.result == 0)) && (player_team == page_choice_1)) {
        _f.valid = FUN_004655a0(page_choice_1, page_choice_2);
    }
    if (((player_team == page_choice_1) || (active_control < 5)) && (_f.valid != 0)) {
        switch(active_control) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0xc:
            page_choice_3 = active_control + 6;
            show_part_shelf_panel();
            break;
        case 0xd:
            show_car_report_page(2);
            break;
        case 0xe:
            if (page_context == 5) {
                LoadStringA(app_instance, 0x1aff, &title_buffer, 0xff);
                _f.s3 = &title_buffer;
                LoadStringA(app_instance, 0x2395, &text_buffer, 0xff);
                _f.s4 = &text_buffer;
                show_message(main_window, _f.s4, _f.s3, 0);
            }
            else if (page_context == 7) {
                LoadStringA(app_instance, 0x1aff, &title_buffer, 0xff);
                _f.s5 = &title_buffer;
                LoadStringA(app_instance, 0x26ff, &text_buffer, 0xff);
                _f.s6 = &text_buffer;
                show_message(main_window, _f.s6, _f.s5, 0);
            }
            else {
                if (FUN_004c1760((int)player_team, 0x32) == 1) {
                    DAT_006909d8 = 0;
                    show_wind_tunnel_page();
                }
            }
            break;
        case 0xf:
            show_staff_time_panel(2);
            break;
        case 0x10:
            show_new_parts_panel();
            break;
        }
    }
    else if (player_team != page_choice_1) {
        LoadStringA(app_instance, 0x1a20, &title_buffer, 0xff);
        _f.s7 = &title_buffer;
        LoadStringA(app_instance, 0x1a1f, &text_buffer, 0xff);
        _f.s8 = &text_buffer;
        show_message(main_window, _f.s8, _f.s7, 0);
        active_control = 9999;
    }
    if (_f.valid == 0) {
        FUN_00450770();
    }
    if (_f.result == 1) {
        FUN_00453a20();
        show_page_busy(0);
    }
}
