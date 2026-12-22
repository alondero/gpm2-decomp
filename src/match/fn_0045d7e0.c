// MATCH: exact
// Oracle function at virtual address 0x0045d7e0.

#include "control.h"
#include "track.h"
#include "chassis.h"
#include "team.h"

extern char DAT_0045e370[];
extern int network_mode;
extern char DAT_00680600[];
extern char DAT_00680602[];
extern char DAT_00680f90[];
extern short DAT_00681192;
extern char DAT_006907de[];
extern char DAT_006907e0[];
extern unsigned char DAT_006909d8;
extern char DAT_006909d9;
extern int DAT_006909dc;
extern unsigned short DAT_006909e4;
extern unsigned char DAT_006909e6;
extern int page_event;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_006b47fc[];
extern char DAT_006b4802[];
extern int mouse_x;
extern int mouse_y;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern double DAT_00714078;
extern double DAT_007140a0;
extern double DAT_007140a8;
extern int panel_control;
extern int panel_event;
extern int active_control;
extern char DAT_007179e8[];
extern int start_page_timer();
extern int FUN_004078d0();
extern int stop_page_timer();
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int show_externals_page();
extern int FUN_00457ed0();
extern int FUN_0045c0a0();
extern int show_car_setup_page();
extern int FUN_0046f080();
extern int book_payment();
extern int FUN_004e2bd0();
extern int wing_reference_angle();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lcreat(int, int);
__declspec(dllimport) int __stdcall _lwrite(int, int, int);
extern double atan2();

void wind_tunnel_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int local_50;
        char local_4c[4];
        int local_48;
        char local_44[4];
        int local_40;
        char local_3c[4];
        int local_38;
        char local_34[4];
        int local_30;
        char local_2c[4];
        int local_28;
        char local_24[4];
        int local_20;
        int control_value;
        int file;
        int local_14;
        int local_10;
        char local_c;
        char pad_1[3];
        short front_wing;
        short rear_wing;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 0:
        advance_game(0);
        break;
    case 1:
        if (DAT_006909e6 != 0 && teams[player_team].facility_state[3] != 2) {
            book_payment(player_team, 0x15, 0xc350);
        }
        if (DAT_006909d8 == 0) {
            show_externals_page();
        }
        else {
            show_car_setup_page();
        }
        break;
    case 2:
        if (DAT_006909dc == 0) {
            DAT_006909e6 = 1;
            _f.local_c = current_track.wing_angle;
            current_track.wing_angle = 1;
            _f.local_4 = FUN_004e2bd0();
            _f.local_10 = wing_reference_angle();
            _f.front_wing = chassis[player_team][page_choice_2].front_wing;
            _f.rear_wing = chassis[player_team][page_choice_2].rear_wing;
            chassis[player_team][page_choice_2].front_wing = 0;
            chassis[player_team][page_choice_2].rear_wing = 0;
            FUN_0045c0a0(0);
            chassis[player_team][page_choice_2].front_wing = _f.front_wing;
            chassis[player_team][page_choice_2].rear_wing = _f.rear_wing;
            current_track.wing_angle = _f.local_c;
            _f.local_14 = (*(short *)(DAT_006b4802 + player_team * 0x1b0 + page_choice_2 * 0x90) / 0x64 + 0x32) * 0x64;
            if (_f.front_wing != _f.local_4) {
                if (_f.front_wing > _f.local_4) {
                    _f.front_wing = _f.front_wing - _f.local_4 >> 1;
                }
                else {
                    _f.front_wing = _f.local_4 - _f.front_wing >> 1;
                }
            }
            if (_f.rear_wing != _f.local_10) {
                if (_f.rear_wing > _f.local_10) {
                    _f.rear_wing = _f.rear_wing - _f.local_10 >> 1;
                }
                else {
                    _f.rear_wing = _f.local_10 - _f.rear_wing >> 1;
                }
                _f.front_wing = ((&_f.rear_wing)[0] + 0) + _f.front_wing;
            }
            if (_f.front_wing < 0xa) {
                _f.local_14 -= _f.front_wing * 0x50;
            }
            else {
                _f.local_14 -= _f.front_wing * 0x3c;
            }
            *(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) = _f.local_14 / 0x64;
            *(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) = ((0xb4 - chassis[player_team][page_choice_2].front_wing) + chassis[player_team][page_choice_2].rear_wing >> 1) + *(short *)(DAT_006b47fc + player_team * 0x1b0 + page_choice_2 * 0x90) / 0x64 + 0x28;
            if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - 0xa <= *(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc)) {
                *(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) = *(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - 0xa;
            }
            DAT_006909dc = 1;
            DAT_006909e4 = 0;
            DAT_00681192 = 0x18;
            DAT_006909d9 = 0;
            start_page_timer((int)DAT_0045e370, 0xa);
        }
        break;
    case 3:
        stop_page_timer();
        DAT_006909dc = 0;
        show_page(0);
        break;
    case 6:
        *(short *)(DAT_00680600 + DAT_006909e4 * 4) = mouse_x;
        *(short *)(DAT_00680602 + DAT_006909e4 * 4) = mouse_y;
        DAT_006909e4++;
        *(short *)DAT_006907de = (short)DAT_006909e4;
        break;
    case 7:
        _f.file = _lcreat((int)DAT_007179e8, 0);
        _lwrite(_f.file, (int)DAT_006907de, 2);
        _lwrite(_f.file, (int)DAT_00680600, 0x960);
        _lclose(_f.file);
        break;
    default:
        if (ui_mode == 0xa) {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (_f.control_value >= 0x64) {
            icon_bar_action();
            return;
        }
    }
    if (DAT_006909dc == 0) {
        switch (active_control) {
        case 4:
            if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * DAT_007140a0 >= DAT_007140a8) {
                *(int *)_f.local_2c = 0;
                _f.local_28 = 0x40568000;
            }
            else {
                *(double *)_f.local_2c = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * DAT_007140a0;
            }
            if (*(double *)_f.local_2c > DAT_00714078) {
                if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * DAT_007140a0 >= DAT_007140a8) {
                    *(int *)_f.local_34 = 0;
                    _f.local_30 = 0x40568000;
                }
                else {
                    *(double *)_f.local_34 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x1ea)) * DAT_007140a0;
                }
                _f.local_20 = _f.local_30;
                *(int *)_f.local_24 = *(int *)_f.local_34;
            }
            else {
                *(int *)_f.local_24 = 0;
                _f.local_20 = 0;
            }
            chassis[page_choice_1][page_choice_2].front_wing = (int)*(double *)_f.local_24;
            FUN_00457ed0(1, 1);
            break;
        case 5:
            if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * DAT_007140a0 >= DAT_007140a8) {
                *(int *)_f.local_44 = 0;
                _f.local_40 = 0x40568000;
            }
            else {
                *(double *)_f.local_44 = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * DAT_007140a0;
            }
            if (*(double *)_f.local_44 > DAT_00714078) {
                if (atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * DAT_007140a0 >= DAT_007140a8) {
                    *(int *)_f.local_4c = 0;
                    _f.local_48 = 0x40568000;
                }
                else {
                    *(double *)_f.local_4c = atan2((double)(mouse_y - 0x5c), (double)(mouse_x - 0x230)) * DAT_007140a0;
                }
                _f.local_38 = _f.local_48;
                *(int *)_f.local_3c = *(int *)_f.local_4c;
            }
            else {
                *(int *)_f.local_3c = 0;
                _f.local_38 = 0;
            }
            chassis[page_choice_1][page_choice_2].rear_wing = (int)*(double *)_f.local_3c;
            FUN_00457ed0(1, 1);
            break;
        }
        if ((active_control == 4 || active_control == 5) && (network_mode == 2 || (_f.local_50 = ui_mode == 0xa ? panel_event == 4 : page_event == 4) != 0)) {
            FUN_0046f080(page_choice_1, page_choice_2);
        }
    }
    else {
        if (active_control >= 4 && active_control <= 5) {
            LoadStringA(app_instance, 0x1a93, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x1a92, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0x10);
            active_control = 0x270f;
            FUN_004078d0();
        }
    }
}
