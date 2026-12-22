// MATCH: exact
// Oracle function at virtual address 0x00467de0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int DAT_00589fdc;
extern short page_context;
extern unsigned char DAT_00681190;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(int a1);
int load_internals_page(void);
int show_internals_page(void);
int load_externals_page(void);
int show_externals_page(void);
int load_driver_aids_page(void);
int show_car_report_page(int param_1);
int load_car_setup_page(void);
int show_car_setup_page(void);
int FUN_004f9d10(void);
int FUN_004f9db0(int param_1);
int FUN_004fccf0();

void car_report_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        char * text;
        char * caption;
        int local_8;
    } _f;
#pragma pack(pop)

    if (active_control == 0) {
        advance_game(0);
    }
    else if (page_context == 7) {
        if (ui_mode == '\n') {
            _f.local_8 = panel_controls[panel_control].value;
        }
        else {
            _f.local_8 = page_controls[active_control].value;
        }
        DAT_00681190 = _f.local_8 == 4;
        switch(active_control) {
        case 1:
            LoadStringA(app_instance, 0x2733, &title_buffer, 0xff);
            _f.caption = &title_buffer;
            LoadStringA(app_instance, 0x3b72, &text_buffer, 0xff);
            _f.text = &text_buffer;
            if (show_message(main_window, _f.text, _f.caption, 1) == 1) {
                FUN_004fccf0();
            }
            break;
        case 2:
            FUN_004f9d10();
            break;
        case 3:
            if (ui_mode == '\n') {
                _f.local_14 = panel_controls[panel_control].value;
            }
            else {
                _f.local_14 = page_controls[active_control].value;
            }
            if (_f.local_14 == 4) {
                show_car_report_page(3);
            }
            else {
                show_car_report_page(4);
            }
            break;
        case 4:
            DAT_00589fdc = 0;
            page_choice_1 = (int)player_team;
            load_car_setup_page();
            break;
        case 5:
            page_choice_1 = (int)player_team;
            load_driver_aids_page();
            break;
        case 6:
            page_choice_1 = (int)player_team;
            load_externals_page();
            break;
        case 7:
            page_choice_1 = (int)player_team;
            load_internals_page();
            break;
        case 8:
            page_choice_2 = FUN_004f9db0(page_choice_2);
            show_page(0);
            break;
        }
    }
    else {
        if (ui_mode == '\n') {
            _f.local_18 = panel_controls[panel_control].value;
        }
        else {
            _f.local_18 = page_controls[active_control].value;
        }
        switch(_f.local_18) {
        case 3:
            show_internals_page();
            break;
        case 2:
            show_externals_page();
            break;
        case 4:
            show_car_setup_page();
            break;
        }
    }
}
