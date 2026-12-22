// MATCH: exact
// Oracle function at virtual address 0x004189d0.

#include "control.h"
#include "driver.h"

extern char DAT_00418f70[];
extern char DAT_00419000[];
extern short page_context;
extern char page_text[];
extern int DAT_0069c920;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern int DAT_006b7414;
extern char DAT_006b7418;
extern int DAT_006b7420;
extern int DAT_006b7578;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_00715d60[];
extern int active_control;
extern int open_panel();
extern int add_panel_control();
extern int show_panel();
extern int driver_name();
extern int advance_game();
extern int load_team_drivers_page();
extern int contract_value();
extern int show_choose_seat_panel();
extern int FUN_00419450();
extern int FUN_00419950();
extern int show_illegal_car_letter_page();
extern int FUN_00426fe0();
extern int FUN_004281c0();
extern int show_message();
extern int draw_control();
extern int next_page_text_field();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();

void driver_offer_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int label;
        int label_2;
        int title;
        int text;
        int title_2;
        int control_value;
        int letter_number;
    } _f;
#pragma pack(pop)

    if (active_control >= 0) {
        _f.control_value = page_controls[active_control].value;
    }
    switch (active_control) {
    case -1:
        next_page_text_field(1, 4);
        break;
    case 0:
        if (page_context == 0xa) {
        }
        else {
            advance_game(0);
        }
        break;
    case 2:
        if (atoi((int)(page_text + 0x64)) <= 0) {
            LoadStringA(app_instance, 0x2201, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            LoadStringA(app_instance, 0x1ff3, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title_2, 0);
            sprintf((int)(page_text + 0x64), (int)DAT_00715d60, drivers[page_choice_1].contract_races);
            draw_control(2, 0);
        }
        break;
    case 5:
        show_choose_seat_panel();
        break;
    }
    if (active_control > 5) {
        switch (_f.control_value) {
        case 1:
            _f.letter_number = FUN_00419950(player_team, page_choice_1, atol((int)(page_text + 0x32)), atoi((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)), page_choice_3);
            if (_f.letter_number != 0) {
                FUN_00426fe0(_f.letter_number, atol((int)(page_text + 0x32)), atol((int)(page_text + 0x64)), atol((int)(page_text + 0x96)), atol((int)(page_text + 0xc8)));
                if (_f.letter_number == 0x47) {
                    DAT_006b7420 = 8;
                    DAT_006b7578 = page_choice_1;
                    show_illegal_car_letter_page(_f.letter_number);
                    FUN_00419450(player_team, page_choice_1, page_choice_3);
                }
                else {
                    if (_f.letter_number == 0x48 && drivers[page_choice_1].team != player_team) {
                        DAT_006b7420 = 8;
                        DAT_006b7578 = page_choice_1;
                        show_illegal_car_letter_page(_f.letter_number);
                    }
                }
            }
            else {
                DAT_006b7418 = 0;
                FUN_004281c0();
            }
            return;
        case 3:
            DAT_006b7418 = 1;
            FUN_004281c0();
            return;
        case 2:
            if (page_choice_2 == 1 && drivers[page_choice_1].contract_races_left == 0 && drivers[page_choice_1].team == player_team) {
                show_illegal_car_letter_page(0x47);
            }
            else {
                load_team_drivers_page();
            }
            return;
        case 4:
            DAT_006b7414 = contract_value(page_choice_1);
            DAT_0069c920 = driver_name(page_choice_1);
            LoadStringA(app_instance, 0x198d, (int)text_buffer, 0xff);
            _f.title = (int)text_buffer;
            open_panel(_f.title, 0x140, 0x100, 0, (int)DAT_00418f70, (int)DAT_00419000);
            LoadStringA(app_instance, 0x12f4, (int)text_buffer, 0xff);
            _f.label_2 = (int)text_buffer;
            add_panel_control(0, _f.label_2, 0, 0, 2, 0x79, 1, 0, 0x5000);
            LoadStringA(app_instance, 0x12f5, (int)text_buffer, 0xff);
            _f.label = (int)text_buffer;
            add_panel_control(0, _f.label, 0, 0, 2, 0x6e, 1, 0, 0x4100);
            show_panel(0);
            return;
        }
    }
}
