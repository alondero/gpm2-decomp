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
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int load_internals_page(void);
int show_internals_page(void);
int load_externals_page(void);
int show_externals_page(void);
int load_driver_aids_page(void);
int show_car_report_page(int value);
int load_car_setup_page(void);
int show_car_setup_page(void);
int FUN_004f9d10(void);
int FUN_004f9db0(int param_1);
int FUN_004fccf0();

void car_report_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int control_value;
        int control_value_2;
        char * text;
        char * caption;
        int control_value_3;
    } _f;
#pragma pack(pop)

    if (active_control == 0) {
        advance_game(0);
    }
    else if (page_context == 7) {
        if (ui_mode == '\n') {
            _f.control_value_3 = panel_controls[panel_control].value;
        }
        else {
            _f.control_value_3 = page_controls[active_control].value;
        }
        DAT_00681190 = _f.control_value_3 == 4;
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
                _f.control_value_2 = panel_controls[panel_control].value;
            }
            else {
                _f.control_value_2 = page_controls[active_control].value;
            }
            if (_f.control_value_2 == 4) {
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
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        switch(_f.control_value) {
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
